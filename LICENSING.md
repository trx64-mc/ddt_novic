# Licensing of DDT Look Ma, No VIC

This repository is licensed under the GNU General Public License version 3 ([LICENSE](LICENSE)), as TRX64U MultiCore and
[trx64-mc/core-example](https://github.com/trx64-mc/core-example) are.

Files copied from elsewhere keep their own notices:

| Files | Licence |
|---|---|
| staged at `vendor/gideon/` (the foundation's `gideon-*` blocks, `blocks.lock`) | Gideon Zweijtzer's 1541ultimate: GPL-3.0 |
| staged at `host/hdmi_enc/`, `vendor/icepi/` | hdl-util/hdmi: MIT or Apache-2.0 (the licence files beside them) |
| the other files staged from the foundation ([trx64-mc/sdk-foundation](https://github.com/trx64-mc/sdk-foundation) by `blocks.pin` and `cores/<id>/blocks.lock`), `ci/`, `tools/`, `tests/` | TRX64U MultiCore and [trx64-mc/core-example](https://github.com/trx64-mc/core-example): GPL-3.0 |
| `cores/ddt_novic/rtl/scroller.v`, `rtl/screen_matrix.v`, `rtl/video_pattern.v` | DDT's [look_ma_no_vic](https://github.com/0x444454/look_ma_no_vic): CC BY 4.0 (link and notice in `cores/ddt_novic/NOTICE`) |
| `cores/ddt_novic/trx/ddt_novic_video.v` | a changed version of DDT's `video_pattern.v`: CC BY 4.0, changes marked in `NOTICE` |
| the other files of `cores/ddt_novic/` | GPL-3.0 |

A `.cor` holds a bitstream made with AMD Vivado from these sources and an app linked from the SDK of TRX64U MultiCore.
