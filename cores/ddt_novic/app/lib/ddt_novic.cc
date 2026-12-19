// SPDX-License-Identifier: GPL-3.0-or-later
// The code of the DDT Look Ma, No VIC core (the library `ddt_novic` of app/sdk.toml, the hooks desc.toml names): the core hooks init and release.
//   init, release   hold the machine and let it go (CTRL b0): the base's Reset and Restart Core hold and release with these two calls
// The core has no ROMs, no settings, no media and no operation of its own. The registers are named by the driver table the SDK generates from gateware.toml
// (DRV_<block>_<property>_ADDR), relative to the core window.
#include <stddef.h>
#include <stdint.h>
#include "libapi.h"
#include "libfmt.h"
#include "core_hooks.h"
#include "drvtab.h"

namespace {

const LibApi *g_api;

uint32_t reg(uint32_t addr) { return addr - DRV_ident_ADDR; }

// CTRL b0 holds the picture's raster and frame counter in reset (trx/ddt_novic_core.v); the other bits of CTRL (b1 Freeze) stay as they are.
int ctrl_hold(bool on)
{
    if (!g_api->io) {
        return 1;
    }
    const uint32_t r = reg(DRV_machine_ctrl_ADDR);
    const uint8_t v = g_api->io->rd(r);
    g_api->io->wr(r, on ? (uint8_t)(v | DRV_machine_ctrl_reset_hold_MASK) : (uint8_t)(v & ~DRV_machine_ctrl_reset_hold_MASK));
    return 0;
}
int hook_init(char *, int) { return ctrl_hold(true); }
int hook_release(char *, int) { return ctrl_hold(false); }

// The table ends before the member menu_closed: the base calls init and release and no member after them.
const CoreHooks hooks = { offsetof(CoreHooks, menu_closed), hook_init, hook_release, 0, 0, 0, 0, 0 };
const LibExportDecl exports[] = { { "corehooks", 1, &hooks, (uint32_t)offsetof(CoreHooks, menu_closed) } };

}  // namespace

extern "C" int ddt_novic_register(const LibApi *api, LibRecord *out)
{
    if (api->abi_major != U2A_ABI_MAJOR) {
        return 1;
    }
    g_api = api;
    out->export_list = exports;
    out->nexport_list = 1;
    return 0;
}
