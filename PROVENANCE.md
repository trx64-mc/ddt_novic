# Provenance of DDT Look Ma, No VIC

Where the files of [trx64-mc/ddt_novic](https://github.com/trx64-mc/ddt_novic) come from.

| Path | Source |
|---|---|
| `cores/ddt_novic/` | this repository, started from `cores/example/` of [trx64-mc/core-example](https://github.com/trx64-mc/core-example) by `tools/new_core.py` |
| `host/`, `cores/common/`, `vendor/`, `contract/`, `tools/vivado_lib.tcl` | copies of gateware blocks of [trx64-mc/sdk-foundation](https://github.com/trx64-mc/sdk-foundation) (`trx64mc-cli adopt`, 2026-12-27), not edited; `trx64.sources.toml` names block, original path and SHA-256 of every file. `vendor/gideon/`: Gideon Zweijtzer's [1541ultimate](https://github.com/GideonZ/1541ultimate) (`vendor/gideon/VENDOR.md`); `vendor/icepi/`: `vendor/icepi/ORIGIN.md` |
| `ci/`, `tools/`, `tests/`, `vivado/`, `.github/`, `docs/upstream/` | [trx64-mc/sdk-foundation](https://github.com/trx64-mc/sdk-foundation) `platform/repo` with `trx64mc-cli` 0.3.0, before that core-example; `trx64.sources.toml` names the version of each file |
| `runners/`, `.claude/skills/`, `cores/example/` | [trx64-mc/core-example](https://github.com/trx64-mc/core-example) |
| the SDK | not in git: `sdk.pin` names the release of TRX64U MultiCore and its SHA-256 |
| the build, simulation and emulator images | not in git: `ci/images.env` names them by digest |

## Files of `cores/ddt_novic/` that came from elsewhere

Copied from TRX64U MultiCore at `integration` (the core's folder `cores/ddt_novic/` as a partial core, and, for the shared glue, `cores/ddt_mandel/trx/`). Copies, not links.

| Path | Source | Licence | Edits |
|---|---|---|---|
| `rtl/scroller.v`, `rtl/screen_matrix.v`, `rtl/video_pattern.v` | [0x444454/look_ma_no_vic](https://github.com/0x444454/look_ma_no_vic) (author DDT), commit `1002b7f070e9a9b89cc47e49413523e269a9d382`; hashes in `rtl/SHA256SUMS` | CC BY 4.0 (stated in their README; no LICENSE file) | none; `video_pattern.v` is not built |
| `trx/ddt_novic_video.v` | their `video_pattern.v` | CC BY 4.0 | the analogue back end replaced by an RGB colour; `rtl/video_pattern.v.diff` is the difference |
| `rtl/video_pattern.v.diff` | made from DDT's `rtl/video_pattern.v` and `trx/ddt_novic_video.v` (`diff -u`, TRX64U MultiCore) | CC BY 4.0 (the difference of his file) | none; `patch rtl/video_pattern.v < rtl/video_pattern.v.diff` gives `trx/ddt_novic_video.v` |
| `rtl/SHA256SUMS` | TRX64U MultiCore, `cores/ddt_novic/rtl/SHA256SUMS` | GPL-3.0 | none: the hashes of the upstream files copied into `rtl/` |
| `.gitignore` | `trx64-mc/core-example` | GPL-3.0 | none |
| `trx/ddt_novic_core.v`, `layer2_ddt_novic.v`, `sim/` | TRX64U MultiCore, `cores/ddt_novic/` | GPL-3.0 | `layer2_ddt_novic.v`: the port list is the flat contract's, the body is as in MultiCore; `sim/run.sh` and `sim/novic_model.py` read the paths of this repository |
| `rtl/ddt_regs.v`, `rtl/ddt_dots.v`, `rtl/ddt_pixw.v`, `rtl/ddt_clk_load.v`, `rtl/c64_font_rom.v` | TRX64U MultiCore, `cores/ddt_mandel/trx/` | GPL-3.0 | none |
| `sim/mk_l2ports.py`, `sim/ddr2e_model.v` | TRX64U MultiCore, `cores/ddt_mandel/sim/` | GPL-3.0 | none |
| `app/` (`desc.toml`, `gateware.toml`, `sdk.toml`, `ue2emu.toml`, `lib/ddt_novic.cc`) | TRX64U MultiCore, `cores/ddt_novic/app/` | GPL-3.0 | written for the SDK: the library holds the core hooks only; `app/tests/test_ddt_novic.cc` is new |
| `logo/icon.rgb565`, `logo/logo-32.png` | TRX64U MultiCore, `cores/ddt_novic/logo/` | GPL-3.0 | none |
| `NOTICE` | TRX64U MultiCore, `cores/ddt_novic/NOTICE` | | paths changed to this repository |

`rtl/c64_font_rom.v` keeps the module name of DDT's `c64_font_rom.sv` and reads the host's overlay font (`blocks/host/mem/ovl_font8.mem`). DDT's character ROM file
(`c64_chargen_ucg.hex`) is not here.

No ROM, disk image or firmware image is in this repository or in a `.cor` it publishes.

The app drops MultiCore's `mode_reset` calls and the empty memory window op, as the example does.
