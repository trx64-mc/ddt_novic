#!/bin/sh
# The bench of the DDT "Look Ma, No VIC" core under Verilator: layer2_ddt_novic with all its ports (tb_ddt_novic.v), DDT's scroller and text screen as he wrote
# them (rtl/), the core's glue (trx/, rtl/ddt_*.v: register block, raster, frame writer and font), a model of the host's DDR2 port (ddr2e_model.v) and the model
# of the picture (novic_model.py, written from his code) as the expectation. It reads the files of the core's folder and the font of blocks/host/mem.
#   sh cores/ddt_novic/sim/run.sh [mode ...]
# modes: pix       three pictures (after 2, 9 and 14 frames, the zoom envelope running in the later two): the buffer in the DDR2 equals the model pixel for pixel
set -e
here=$(cd "$(dirname "$0")" && pwd)
root=$(cd "$here/../../.." && pwd)
out=$here/build/${DDT_OUT:-$(printf '%s' "$*" | cksum | cut -d' ' -f1)}
mkdir -p "$out/mem"
modes=${*:-"pix"}
cp "$root/blocks/host/mem/ovl_font8.mem" "$out/mem/"
python3 "$here/mk_l2ports.py" "$root/cores/ddt_novic/layer2_ddt_novic.v" "$out/ports.vh"
n=$root/cores/ddt_novic
shared="$n/rtl/ddt_regs.v $n/rtl/ddt_dots.v $n/rtl/ddt_pixw.v $n/rtl/ddt_clk_load.v $n/rtl/c64_font_rom.v"
src="$n/rtl/scroller.v $n/rtl/screen_matrix.v $n/trx/*.v $shared $n/layer2_ddt_novic.v $here/ddr2e_model.v $here/tb_ddt_novic.v"
nice -n 15 python3 -I "$here/novic_model.py" "$out/exp.hex" 24 508

build() { # build <dir> [defines]
  d=$1; shift
  mkdir -p "$out/$d"
  # shellcheck disable=SC2086
  nice -n 15 verilator --binary --timing -Wno-fatal -Wno-lint -Wno-style -Wno-TIMESCALEMOD -j 2 --top-module tb_ddt_novic \
    -Mdir "$out/$d" --x-assign 0 --x-initial 0 -I"$out" "$@" $src > "$out/$d.build.log" 2>&1 || { tail -30 "$out/$d.build.log"; echo "FAIL build $d"; exit 1; }
}
runbench() { # runbench <dir> <log>
  (cd "$out" && nice -n 15 "$1/Vtb_ddt_novic" +MODE=pix) > "$2" 2>&1 || true
}
build obj
for md in $modes; do
  case $md in
    pix)
      echo "== pix"
      runbench obj "$out/pix.log"
      cat "$out/pix.log"
      grep -q "^PASS ddt_novic pix" "$out/pix.log" || { echo "FAIL pix"; exit 1; } ;;
    *) echo "unknown mode $md"; exit 2 ;;
  esac
done
echo "PASS ddt_novic: $modes"
