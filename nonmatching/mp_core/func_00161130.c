/* Near miss of func_00161130 (src/mp_core/161130.c, the only function of that file).
   Committed flags of 161130.c (-O2 -G8 -fopt-stack -mno-check-zero-division): 204 diff
   (tools/check.py --target mp_core). The retail code is ee-gcc 2.96's (daddu moves, no $gp,
   the divide-by-zero `break 7` kept): with @ee296 @newas -O2 -G0 on the line this C gives
   27 diff. The flags line was not changed, as the function does not match either way.
   What differs (@ee296): timeout and the high half of D_001A2A68 swap $s3/$s4 (17 of the
   words); in the mode 0 block the seed's address, the 60535 constant and the port use other
   temporaries and the stores come in another order; the settings->flags test after the first
   func_001490E0 uses $v1 for retail's $v0; and the retry loop's `return 1` puts `li $v0, 1`
   in the `b`'s slot where retail fills the loop branch's slot with it.
   Callee notes: func_00149218 returns func_0014A070's result (it leaves $v0 alone) and the
   caller passes a fourth argument (timeout) in $a3; func_00149270's definition takes three
   arguments, the caller passes 500 as a fourth (as 1614A0.c declares it).
   Needs "structs/mp_dme_item.h". Tried: nested and && forms of the first check, a ternary
   and an if for timeout, store orders in mode 0, a while(1) retry loop, the
   `(D_001A2A68 = ...) % 60535` form. */
#include "structs/mp_dme_item.h"

typedef struct {
    s64 capacity;
    s32 mode;
    s32 port;
    AddressRecord address;
    s32 value;
    u8 pad24[0x24];
} DiscoveryParams_161130;

typedef struct {
    u8 pad00[0x20];
    u32 flags;
    u8 pad24[0x28];
} DiscoveryInfo_161130;

extern s32 D_001A2A58;
extern u32 D_001A2A68;
extern u8 D_001D3CC0[];
extern u8 D_001D3D00[];
extern void *func_0011D534(void *, s32, u32);
extern s32 func_00152768(void);
extern void func_00160F28(AddressRecord *, u32);
extern s32 func_001490E0(s32, s32, void **, void *);
extern s32 func_00149218(s32, s32, void *, s32);
extern s32 func_00149270(s32, s32, void *, u32);
extern s32 func_00149AB0(void *, void *, void *, s32, void *, s32);

s32 func_00161130(s32 *out, u32 address, u32 *flags, SocketOptions *settings, s32 *cached) {
    s32 timeout;
    DiscoveryParams_161130 params;
    DiscoveryInfo_161130 info;
    void *node;
    s32 one;
    s32 ret;
    s32 i;
    s32 port;
    s32 mode;
    s32 kind;

    *out = 0;
    node = 0;
    if (!D_001A2A58) {
        return 5;
    }
    kind = settings->flags;
    *cached = 0;
    if (kind == 0) {
        if (address == 0) {
            return 2;
        }
        if (*flags == 0) {
            return 2;
        }
    }
    func_0011D534(&params, 0, sizeof(params));
    if (settings->flags == 0) {
        D_001A2A68 = func_00152768();
        params.mode = 1;
        params.value = *flags;
        params.port = D_001A2A68 % 60535 + 5000;
        func_00160F28(&params.address, address);
        timeout = settings->field08 == 1 ? 0 : 10000;
    } else if (settings->flags == 1) {
        if (settings->capacity <= 0) {
            return 2;
        }
        if (*flags == 0) {
            params.port = -1;
        } else {
            params.port = *flags;
        }
        timeout = 10000;
        params.value = 0;
        params.capacity = settings->capacity;
        params.mode = 0;
    } else if (settings->flags == 3) {
        params.port = 1;
        timeout = 10000;
        params.mode = 3;
        params.value = 0;
        func_00160F28(&params.address, address);
    } else if (settings->flags == 2) {
        params.mode = 2;
        params.port = *flags;
        timeout = 0;
        params.value = 0;
        func_00160F28(&params.address, address);
    } else {
        return 3;
    }
    if (func_001490E0((s32)D_001D3CC0, (s32)D_001D3D00, &node, &params)) {
        if (settings->flags) {
            return 1;
        }
        i = 0;
        do {
            D_001A2A68 = func_00152768();
            i++;
            params.port = D_001A2A68 % 60535 + 5000;
            if (!func_001490E0((s32)D_001D3CC0, (s32)D_001D3D00, &node, &params)) {
                goto created;
            }
        } while (i < 5);
        return 1;
    }
created:
    ret = func_00149218((s32)D_001D3CC0, (s32)D_001D3D00, node, timeout);
    if (ret != 0 && (ret != -500 || settings->flags != 2)) {
        func_00149270((s32)D_001D3CC0, (s32)D_001D3D00, node, 500);
        return 1;
    }
    mode = settings->flags;
    if (mode == 0 || mode == 2) {
        one = 1;
        if (func_00149AB0(D_001D3CC0, D_001D3D00, node, 3, &one, 4)) {
            return 1;
        }
        mode = settings->flags;
    }
    if (mode == 1 && *flags == 0) {
        func_0011D534(&info, 0, sizeof(info));
        if (func_00149AB0(D_001D3CC0, D_001D3D00, node, 1, &info, sizeof(info))) {
            return 1;
        }
        mode = settings->flags;
        *flags = info.flags;
    }
    if (mode == 0 && settings->field08 == 1) {
        *cached = 0;
    } else {
        *cached = 1;
    }
    *out = (s32)node;
    return 0;
}
