/* PAL mp_core near miss for src/mp_core/149DD8.c. 98 differing words with the file's flags
 * (`-O2 -G8 -fopt-stack -mno-check-zero-division`, the SN line); 94 with `@ee296 @newas -O2 -G0`,
 * the line of its neighbours 00149C78 and 00149F88 (the line is unchanged as it does not match).
 * Creates the two 0x2000-byte rings (control blocks D_001CCCC0 and D_001CCD00, cleared first),
 * puts their records in the exchange buffer, sends it with command 0x37 (the reply comes back in
 * the same 0x24 bytes) and stores the returned records in the rings. The 16-byte records are
 * copied with ldl/ldr and sdl/sdr, so their type is byte-aligned.
 * Retail keeps exchange in $s4 and computes exchange + 4 into $s1 before the first record read,
 * copying it to $s2 after the call (exchange + 0x14 likewise into $s1, then $s0): one register
 * more than this C, which computes both pointers at entry. Taking the fields' addresses where
 * they are used (plain, through pointers set before or after each read, byte offsets, a second
 * pointer to the buffer) gives 97. */
#include "common.h"

typedef struct {
    u8 bytes[16];
} Key_149DD8;

typedef struct {
    s32 field00;
    Key_149DD8 send;
    Key_149DD8 recv;
} Exchange_149DD8;

typedef struct {
    u32 length;
    void *control;
} RingConfig_149DD8;

extern u8 D_001CCCC0[];
extern u8 D_001CCD00[];
extern void *D_001A1B28;
extern void *D_001A1B2C;
extern void *func_0011D534(void *, s32, u32);
extern s32 func_00147E50(RingConfig_149DD8 *, void **);
extern s32 func_00147FA0(void *, Key_149DD8 *);
extern s32 func_00147FC8(void *, Key_149DD8 *);
extern s32 func_00148508(void *, s32, void *, s32, s32);

s32 func_00149DD8(void *handle, Exchange_149DD8 *exchange) {
    Key_149DD8 key;
    RingConfig_149DD8 config;
    Key_149DD8 *send;
    Key_149DD8 *recv;

    send = &exchange->send;
    recv = &exchange->recv;
    func_0011D534(D_001CCCC0, 0, 0x20);
    func_0011D534(D_001CCD00, 0, 0x20);
    config.length = 0x2000;
    config.control = D_001CCCC0;
    if (func_00147E50(&config, &D_001A1B28) != 0) {
        return -0x21F;
    }
    config.length = 0x2000;
    config.control = D_001CCD00;
    if (func_00147E50(&config, &D_001A1B2C) != 0) {
        return -0x21F;
    }
    if (func_00147FA0(D_001A1B28, &key) != 0) {
        return -0x21C;
    }
    *send = key;
    if (func_00147FA0(D_001A1B2C, &key) != 0) {
        return -0x21C;
    }
    *recv = key;
    if (func_00148508(handle, 0x37, exchange, 0x24, 0x24) < 0) {
        return -0x21E;
    }
    if (func_00147FC8(D_001A1B28, send) != 0) {
        return -0x21C;
    }
    if (func_00147FC8(D_001A1B2C, recv) != 0) {
        return -0x21C;
    }
    return 0;
}
