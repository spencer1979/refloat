# Spencer retrofit versioning

Commits from `a2b55d96` onward in this fork add engine sound and ASR-style control on top of upstream Refloat. Those changes must **not** use upstream-style patch bumps (`1.3.2`, `1.3.3`, …).

## Scheme

- **Base line**: `1.3.1` (upstream-aligned feature base for this retrofit).
- **Retrofit releases**: `1.3.1_R1`, `1.3.1_R2`, … (`R` = retrofit revision).
- **Git tag**: `v1.3.1_R1` (must match the `version` file exactly).
- **Package / UI version string**: same as the `version` file (e.g. `1.3.1_R1`).

The former tag `v1.3.5` corresponded to the first stable retrofit; it is renamed to **`v1.3.1_R1`**.

## Releases

Push only retrofit tags matching `v*_*_R*`. GitHub Actions `Create Release` runs on `v[0-9]+.[0-9]+.[0-9]+_R[0-9]+` and checks the tag against `version`.

Upstream tags (`v1.3.0-beta2`, etc.) remain for historical reference; Spencer engine-sound tags `v1.3.1`–`v1.3.5` should be removed from the fork after `v1.3.1_R1` is published.