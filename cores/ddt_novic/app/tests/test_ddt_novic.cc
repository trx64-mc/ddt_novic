// SPDX-License-Identifier: GPL-3.0-or-later
// The host test of the DDT Look Ma, No VIC core's library (lib/ddt_novic.cc), built with the host's C++ compiler against the pinned SDK's include/ and the driver
// table of app/gateware.toml. `ci/lint.sh core:<id>` builds and runs every app/tests/test_*.cc of a core where a host C++ compiler is installed.
// A fake LibApi stands in for the base: the core's register window as an array.
//   L1  the library registers: no operation, no state, the export corehooks at major 1 with init and release
//   L2  init sets CTRL b0 (the hold) and release clears it, the other bits of CTRL stay: Reset and Restart Core hold and release the machine
//   L3  a base of another major is refused
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include "libapi.h"
#include "libfmt.h"
#include "libfmt.h"
#include "core_hooks.h"
#include "drvtab.h"

extern "C" int ddt_novic_register(const LibApi *api, LibRecord *out);

static int fails;
#define CHECK(c) do { const bool ok_ = (c); printf("%s line %d: %s\n", ok_ ? "ok  " : "FAIL", __LINE__, #c); fails += !ok_; } while (0)

static uint8_t regs[0x10000];                // the core's window, offsets from 0x101A0000
static uint8_t io_rd(uint32_t r) { return r < sizeof regs ? regs[r] : 0; }
static void io_wr(uint32_t r, uint8_t v) { if (r < sizeof regs) regs[r] = v; }

int main()
{
    SvcIo io;
    LibApi api;
    LibRecord rec;
    memset(&io, 0, sizeof io);
    memset(&api, 0, sizeof api);
    memset(&rec, 0, sizeof rec);
    io.size = sizeof io;
    io.rd = io_rd;
    io.wr = io_wr;
    api.struct_size = sizeof api;
    api.abi_major = U2A_ABI_MAJOR;
    api.abi_minor = U2A_BASE_MINOR;
    api.io = &io;

    // L1
    CHECK(ddt_novic_register(&api, &rec) == 0);
    CHECK(rec.nops == 0 && rec.nstates == 0);
    CHECK(rec.nexport_list == 1 && strcmp(rec.export_list[0].name, "corehooks") == 0 && rec.export_list[0].major == 1);
    const CoreHooks *h = (const CoreHooks *)rec.export_list[0].table;
    CHECK(h && h->size == rec.export_list[0].size && h->size == offsetof(CoreHooks, menu_closed));
    CHECK(h && h->init && h->release && !h->start && !h->warm_reset && !h->cold_start);
    if (!h || !h->init || !h->release) {
        printf("test_ddt_novic: FAILED\n");
        return 1;
    }

    // L2
    char msg[80] = "";
    const uint32_t ctrl = DRV_machine_ctrl_ADDR - DRV_ident_ADDR;
    regs[ctrl] = 0x02;
    CHECK(h->init(msg, sizeof msg) == 0 && regs[ctrl] == 0x03);
    CHECK(h->release(msg, sizeof msg) == 0 && regs[ctrl] == 0x02);

    // L3
    api.abi_major = U2A_ABI_MAJOR + 1;
    CHECK(ddt_novic_register(&api, &rec) != 0);

    printf(fails ? "test_ddt_novic: FAILED\n" : "test_ddt_novic: ok\n");
    return fails ? 1 : 0;
}
