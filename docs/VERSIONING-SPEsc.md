# SPEsc VESC versioning

This fork targets **SPEsc VESC hardware**. Commits from `a2b55d96` onward add engine sound and ASR-style control on top of upstream Refloat. Those changes must **not** use upstream-style patch bumps (`1.3.2`, `1.3.3`, …).

## Scheme

- **Base line**: `1.3.1` (upstream-aligned feature base).
- **SPEsc releases**: `1.3.1_R1`, `1.3.1_R2`, … (`R` = SPEsc-specific release revision on that base).
- **Git tag**: `v1.3.1_R1` (must match the `version` file exactly).
- **Package / UI version string**: same as the `version` file (e.g. `1.3.1_R1`).

The first stable SPEsc engine-sound build was tagged upstream-style as `v1.3.5`; it is renamed to **`v1.3.1_R1`**.

## Releases

Push only SPEsc tags matching `v*_*_R*`. GitHub Actions `Create Release` runs on `v[0-9]+.[0-9]+.[0-9]+_R[0-9]+`, checks the tag against `version`, and titles the release **Refloat 1.3.1_R1 for SPEsc hardware** (version varies).

Historical engine-sound tags `v1.3.1`–`v1.3.5` on this fork are retired in favour of `v1.3.1_R1` and later `_R*` tags.