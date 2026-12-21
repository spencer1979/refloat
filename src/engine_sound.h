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

#pragma once

#include "conf/datatypes.h"
#include "filters/ema.h"
#include "motor_data.h"
#include "state.h"

typedef struct {
    const CfgEngineSound *cfg;
    float dt;
    float phase_am1;
    float phase_am2;
    EMA gain;
    EMA am_hz1;
    EMA am_hz2;
    bool in_range;
    bool is_playing;
} EngineSound;

void engine_sound_init(EngineSound *es);

void engine_sound_configure(EngineSound *es, const RefloatConfig *cfg, float frequency);

void engine_sound_update(
    EngineSound *es,
    const State *state,
    const MotorData *md,
    bool alert_active,
    float accel_confidence
);

void engine_sound_stop(EngineSound *es);
