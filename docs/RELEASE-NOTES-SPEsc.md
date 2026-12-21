<!-- Edit this file before each SPEsc _R* release. It is appended to GitHub Release notes by CI. -->

**Target hardware:** SPEsc VESC only. Not tested on stock Trampa / other VESC boards.

### Engine sound

- Synthetic “engine” tone via FOC beep (dual-tone, RPM-linked), with enable, volume, tone frequencies, and ERPM range in **Refloat Cfg** under **Audible Feedback** and the **ENGINE** tab in the package UI.
- Defaults tuned for outdoor use (e.g. 420 Hz / 500 Hz tones; ERPM max ~15 km/h on typical wheel).
- Volume soft-limited when IMU trust is low (reduces harsh sound over rough pavement).

### ASR-style hardware / app control

- **ASR_HW** tab in the mobile UI: volume slider and control command (same family as legacy ASR hardware packages).
- Debounced volume commands; safe interaction with full config read (ASR state cleared only after GET_ALLDATA includes it).

### UI (ENGINE tab)

- ENGINE tab matches ASR-style layout: full-width volume slider, value label, and enable toggle (better on phone screens).
- Flushes pending slider volume when toggling enable so a refresh does not restore an old volume.

### Install notes

- Flash **SPEsc** VESC firmware that matches this package build.
- Back up **Refloat Cfg** before upgrading; confirm config after install.