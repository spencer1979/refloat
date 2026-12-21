<!-- Edit this file before each SPEsc _R* release. It is appended to GitHub Release notes by CI. -->

**Target hardware:** SPEsc VESC only. Not tested on stock Trampa / other VESC boards.

### Upstream base

- Built on **Refloat 1.3.2** (UI config read/write fixes, tune/BMS exclusions, RT_TUNE updates, and related fixes from [lukash/refloat](https://github.com/lukash/refloat)).

### Engine sound

- Dual-tone reverse-warning sound via FOC beep, with enable, volume, tone frequencies, and ERPM range in **Refloat Cfg** under **Audible Feedback** and the **ENGINE** tab in the package UI.
- Defaults match the reverse-warning clip: Tone 1 **313 Hz** pulsing at **4.1 Hz**, Tone 2 **1250 Hz** pulsing at **6.6 Hz**, Tone 2 quieter (scale 0.35).
- Both pulse rates speed up with ERPM (about 10.3 Hz / 16.5 Hz at the top of the engine-sound range).
- Boards still on the previous 420 Hz / 500 Hz defaults are migrated to the reverse-warning tones.
- Volume soft-limited when IMU trust is low (reduces harsh sound over rough pavement).

### ASR-style hardware / app control

- **ASR_HW** tab in the mobile UI: volume slider and control command (same family as legacy ASR hardware packages).
- Debounced volume commands; safe interaction with full config read (ASR state cleared only after GET_ALLDATA includes it).

### UI (ENGINE tab)

- ENGINE tab matches ASR-style layout: full-width volume slider, value label, and **Turn on / Turn off Engine Sound** action button (better on phone screens).
- Flushes pending slider volume when toggling enable so a refresh does not restore an old volume.
- First tap enables reliably after install (no stale `meta.is_default` refresh undoing the toggle).

### Install notes

- Flash **SPEsc** VESC firmware that matches this package build.
- Back up **Refloat Cfg** before upgrading; confirm config after install.