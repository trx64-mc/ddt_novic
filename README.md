# DDT Look Ma, No VIC

A core for TRX64U MultiCore on the C64 Ultimate and the Ultimate 64 Elite II (XC7A50T). The core is `cores/ddt_novic/`; its ID register
reads `DDTN`.

DDT's demo [look_ma_no_vic](https://github.com/0x444454/look_ma_no_vic) as a core: a zoomed XOR pattern with a hue ramp, a 44 x 25 text screen and a scroller,
made with no VIC and no C64 around it. The core draws a 352 x 200 picture into a frame buffer in the DDR2, which the host shows on HDMI and on the A/V port.
It is a large core: one flat bitstream with the host. State: experimental, not yet tested on the board as a large core.

- **ROMs:** none. The text uses the host's overlay font; no character ROM is read.
- **Media:** none. The core has no drive, no cartridge port and no sound.
- **Keys and settings:** none. The menu has the task `Reset`, and Freeze stops the picture.
- **Network and files:** the host's, through the base app.

Report problems in the [issues of TRX64U MultiCore](https://github.com/Jondalar/TRX64U-MultiCore/issues), not in this repository.

## Get it

The pipeline publishes `ddt_novic.cor` as the pre-release `ddt_novic-<sha8>` of every push to `main`
([releases](https://github.com/trx64-mc/ddt_novic/releases)). Copy it to `cores/` on the USB stick or the SD card and start it from the MultiCore
host menu. `manifest.json` and `SHA256SUMS` beside it give its SHA-256.

## Build

[BUILD.md](BUILD.md).

## Contribute

[CONTRIBUTING.md](CONTRIBUTING.md).

## Based on

Made from [trx64-mc/core-example](https://github.com/trx64-mc/core-example). Its guides are in [docs/upstream/](docs/upstream/); this repository takes its
updates by merging its release tags ([docs/upstream/updates.md](docs/upstream/updates.md)).

## Licence

GPL-3.0 ([LICENSE](LICENSE)). Files copied from elsewhere keep their own notices ([LICENSING.md](LICENSING.md),
[PROVENANCE.md](PROVENANCE.md)).
