# DDT Look Ma, No VIC

A core for TRX64U MultiCore on the C64 Ultimate and the Ultimate 64 Elite II (XC7A50T or XC7A100T). The core is `cores/ddt_novic/`; its ID register
reads `DDTN`.

DDT's demo [look_ma_no_vic](https://github.com/0x444454/look_ma_no_vic) as a core: a zoomed XOR pattern with a hue ramp, a 44 x 25 text screen and a scroller,
made with no VIC and no C64 around it. The core draws a 352 x 200 picture into a frame buffer in the DDR2, which the host shows on HDMI and on the A/V port.
It is a large core: one flat bitstream with the host. State: experimental, not yet tested on the board as a large core.

- **ROMs:** none. The text uses the host's overlay font; no character ROM is read.
- **Media:** none. The core has no drive, no cartridge port and no sound.
- **Keys and settings:** none. The menu has `Reset` and `Restart Core`, and Freeze stops the picture.
- **Network and files:** the host's, through the base app.

Report problems in the [issues of TRX64U MultiCore](https://github.com/Jondalar/TRX64U-MultiCore/issues), not in this repository.

## New in 0.4.0

- **For both FPGAs**: a release holds one file for a board with the XC7A50T (`ddt_novic.cor`) and one for a board with the XC7A100T (`ddt_novic_100T.cor`), with the same version. F8 System of host 0.4.0 shows the board's FPGA. On the card the name is always `ddt_novic.cor`.
- **`Reset` and `Restart Core`** are the first two rows of F1. `Reset` resets the demo. `Restart Core` starts the core completely new, as from the host's menu. This needs MultiCore 0.4.0; an older host resets the demo. The row `Restart core` in F8 is gone.
- **A web page for the running core**: open the board's address in a browser and enter the PIN of the host's page. The page shows the core's menu, media and settings. The PIN and the access key for scripts are the host's, one for all cores built with this change; host 0.4.0 sets them (F8, tab Network).
- **One MultiCore folder**: the core finds the library of the network drives in the MultiCore folder of host 0.4.0, no longer only in the flash.

## Get it

The pipeline publishes `ddt_novic.cor` as the pre-release `ddt_novic-<sha8>` of every push to `main`
([releases](https://github.com/trx64-mc/ddt_novic/releases)). Copy it to `cores/` on the USB stick or the SD card and start it from the MultiCore
host menu. `manifest.json` and `SHA256SUMS` beside it give its SHA-256.

## Build

[BUILD.md](BUILD.md).

## Contribute

[CONTRIBUTING.md](CONTRIBUTING.md).

## Based on

Made from [trx64-mc/core-example](https://github.com/trx64-mc/core-example). Its guides are in [docs/upstream/](docs/upstream/); nothing is merged from it
any more. `cores/<core>/stage.toml` lists every file a bitstream is built from, `trx64.sources.toml` names the source of each; newer blocks, scripts and SDKs come
with `trx64mc-cli` ([docs/upstream/both-parts.md](docs/upstream/both-parts.md)).

## Licence

GPL-3.0 ([LICENSE](LICENSE)). Files copied from elsewhere keep their own notices ([LICENSING.md](LICENSING.md),
[PROVENANCE.md](PROVENANCE.md)).
