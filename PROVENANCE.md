# Provenance of DDT Look Ma, No VIC

Where the files of [trx64-mc/ddt_novic](https://github.com/trx64-mc/ddt_novic) come from.

| Path | Source |
|---|---|
| `cores/ddt_novic/` | this repository, started from `cores/example/` of [trx64-mc/core-example](https://github.com/trx64-mc/core-example) by `tools/new_core.py` |
| everything `ci/upstream.toml` gives to upstream | [trx64-mc/core-example](https://github.com/trx64-mc/core-example); each folder's `FROM` names its own source, commit and edits |
| the SDK | not in git: `sdk.pin` names the release of TRX64U MultiCore and its SHA-256 |
| the build, simulation and emulator images | not in git: `ci/images.env` names them by digest |

<!-- List here every file of cores/ddt_novic/ that came from elsewhere: source, commit or version, licence, edits. -->

No ROM, disk image or firmware image is in this repository or in a `.cor` it publishes.
