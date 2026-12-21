// Copyright 2025 Lukas Hrazky
//
// This file is part of the Refloat VESC package.
//
// Refloat VESC package is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by the
// Free Software Foundation, either version 3 of the License, or (at your
// option) any later version.
//
// Refloat VESC package is distributed in the hope that it will be useful, but
// WITHOUT ANY WARRANTY; without even the implied warranty of MERCHANTABILITY
// or FITNESS FOR A PARTICULAR PURPOSE. See the GNU General Public License for
// more details.
//
// You should have received a copy of the GNU General Public License along with
// this program. If not, see <http://www.gnu.org/licenses/>.

#include "engine_sound.h"

#include "lib/utils.h"
#include "vesc_c_if.h"

#include <math.h>

#define GAIN_FADE_TIME_CONSTANT 0.2f
#define AM_HZ_SMOOTH_TIME_CONSTANT 0.2f
#define GAIN_OFF_THRESHOLD 0.001f
// Measured lag between the reverse-warning clip's two pulse envelopes.
#define TONE2_PHASE_OFFSET 2.10f

static const float two_pi = 2.0f * (float) M_PI;

static inline void foc_play_tone(int channel, float freq, float voltage) {
    if (!VESC_IF->foc_play_tone) {
        return;
    }

    VESC_IF->foc_play_tone(channel, freq, voltage);
}

static float pulse_envelope(float phase, float depth) {
    const float am = 0.5f + 0.5f * sinf(phase);
    return depth * am + (1.0f - depth);
}

static void engine_sound_calc_output(
    EngineSound *es,
    const State *state,
    const MotorData *md,
    bool alert_active,
    float accel_confidence,
    float *voltage1_out,
    float *voltage2_out,
    bool *should_play_out
) {
    float target_gain = 0.0f;

    if (es->cfg->enabled && state->state == STATE_RUNNING && !alert_active) {
        const float abs_erpm = md->abs_erpm;
        const int erpm_min = es->cfg->erpm_min;
        const int erpm_max = es->cfg->erpm_max;
        const int erpm_exit_low = erpm_min > 50 ? erpm_min - 50 : 0;
        const int erpm_exit_high = erpm_max + 100;

        if (!es->in_range) {
            if (abs_erpm >= (float) erpm_min && abs_erpm <= (float) erpm_max) {
                es->in_range = true;
            }
        } else if (abs_erpm < (float) erpm_exit_low || abs_erpm > (float) erpm_exit_high) {
            es->in_range = false;
        }

        if (es->in_range) {
            target_gain = 1.0f;
        }

        const float span = (float) (erpm_max - erpm_min);
        float t = 0.0f;
        if (span > 0.0f) {
            t = clampf((abs_erpm - (float) erpm_min) / span, 0.0f, 1.0f);
        }

        const float am1_target =
            es->cfg->am_hz_min + (es->cfg->am_hz_max - es->cfg->am_hz_min) * t;
        const float am2_target =
            es->cfg->am2_hz_min + (es->cfg->am2_hz_max - es->cfg->am2_hz_min) * t;
        ema_update(&es->am_hz1, am1_target);
        ema_update(&es->am_hz2, am2_target);

        es->phase_am1 += two_pi * es->am_hz1.value * es->dt;
        es->phase_am1 = fmodf(es->phase_am1, two_pi);
        es->phase_am2 += two_pi * es->am_hz2.value * es->dt;
        es->phase_am2 = fmodf(es->phase_am2, two_pi);

        ema_update(&es->gain, target_gain);

        float voltage_scale = es->cfg->volume * es->gain.value;
        if (es->cfg->vibration_limit) {
            const float floor_scale = es->cfg->vibration_min_scale;
            const float vibration_scale = clampf(accel_confidence, floor_scale, 1.0f);
            voltage_scale *= vibration_scale;
        }

        *voltage1_out = voltage_scale * pulse_envelope(es->phase_am1, es->cfg->am_depth);
        *voltage2_out = voltage_scale * es->cfg->tone2_scale *
            pulse_envelope(es->phase_am2, es->cfg->am2_depth);
        *should_play_out = es->gain.value > GAIN_OFF_THRESHOLD &&
            (*voltage1_out > 0.0f || *voltage2_out > 0.0f);
        return;
    }

    ema_update(&es->gain, 0.0f);
    *voltage1_out = 0.0f;
    *voltage2_out = 0.0f;
    *should_play_out = false;
}

static void engine_sound_output_tones(
    EngineSound *es, float voltage1, float voltage2, bool should_play
) {
    if (should_play) {
        foc_play_tone(1, (float) es->cfg->freq1, voltage1);
        foc_play_tone(2, (float) es->cfg->freq2, voltage2);
        es->is_playing = true;
        return;
    }

    if (es->is_playing) {
        foc_play_tone(1, 1.0f, 0.0f);
        foc_play_tone(2, 1.0f, 0.0f);
        es->is_playing = false;
    }
}

void engine_sound_init(EngineSound *es) {
    es->cfg = 0;
    es->dt = 0.0f;
    es->phase_am1 = 0.0f;
    es->phase_am2 = TONE2_PHASE_OFFSET;
    ema_init(&es->gain);
    ema_init(&es->am_hz1);
    ema_init(&es->am_hz2);
    es->in_range = false;
    es->is_playing = false;
}

void engine_sound_configure(EngineSound *es, const RefloatConfig *cfg, float frequency) {
    es->cfg = &cfg->engine_sound;
    es->dt = frequency > 0.0f ? 1.0f / frequency : 0.0f;
    es->gain.alpha = ema_calculate_alpha_time_constant(GAIN_FADE_TIME_CONSTANT, frequency);
    es->am_hz1.alpha = ema_calculate_alpha_time_constant(AM_HZ_SMOOTH_TIME_CONSTANT, frequency);
    es->am_hz2.alpha = ema_calculate_alpha_time_constant(AM_HZ_SMOOTH_TIME_CONSTANT, frequency);
}

void engine_sound_update(
    EngineSound *es,
    const State *state,
    const MotorData *md,
    bool alert_active,
    float accel_confidence
) {
    if (!VESC_IF->foc_play_tone || !es->cfg) {
        return;
    }

    float voltage1 = 0.0f;
    float voltage2 = 0.0f;
    bool should_play = false;
    engine_sound_calc_output(
        es, state, md, alert_active, accel_confidence, &voltage1, &voltage2, &should_play
    );
    engine_sound_output_tones(es, voltage1, voltage2, should_play);
}

void engine_sound_stop(EngineSound *es) {
    if (!es->cfg) {
        return;
    }

    ema_reset(&es->gain, 0.0f);
    es->phase_am1 = 0.0f;
    es->phase_am2 = TONE2_PHASE_OFFSET;
    es->in_range = false;

    if (!VESC_IF->foc_play_tone) {
        es->is_playing = false;
        return;
    }

    if (es->is_playing) {
        foc_play_tone(1, 1.0f, 0.0f);
        foc_play_tone(2, 1.0f, 0.0f);
        es->is_playing = false;
    }
}
