#include "structs/mp_voice_rpc.h"
#include "structs/mp_net.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0019B788(void);
extern s32 func_0019B7A8(void);
extern s32 func_0019B710(void);
extern s32 func_0019B728(void);
extern s32 func_0019B7B8(void);
extern s32 func_0019BA28(void);
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
/* --- end of declarations from other files --- */

typedef struct {
    u8 active;
    u8 field01;
    u8 pad02[0x10];
    u8 field12;
    u8 field13;
    u8 field14;
    u8 field15;
    u8 field16;
    u8 pad17;
    s32 field18;
    s32 field1c;
    u8 field20;
    u8 field21;
    u8 pad22;
    u8 field23;
    char names[4][32];
    s32 fielda4;
    u8 fielda8;
    u8 pada9[0xbc - 0xa9];
    s32 fieldbc;
    u8 padc0[4];
    s32 fieldc4;
    u8 padc8[0x168 - 0xc8];
    u8 field168;
    u8 pad169[0x17a - 0x169];
    s16 minPlayers;
    s16 maxPlayers;
    s16 field17e;
    s16 field180;
    u8 pad182[6];
} DmeState;
extern DmeState D_001A6F78;
extern u8 D_002416B0[];
extern void *func_0011D534(void *dst, s32 fill, u32 size);
extern s32 func_0019B608(s16 minPlayers, s16 maxPlayers, s32 option);
extern u8 D_001A6F99[];
extern MpNetworkState D_001A5CD0;
extern s32 func_0014B118(void);
extern u8 D_001A6F98[];
extern s32 D_002416B8;
extern s32 func_0018E628(VoiceAlloc allocate, VoiceFree release);

extern s32 D_002416C4;
extern u8 D_00235B90[];
extern s32 func_0018F468(s32 handle);
extern s32 func_0018F2A8(s32 device, void *info);
extern s32 func_0018EAE0(s32 device, VoiceStreamConfig *config, s32 *handle);
extern s32 func_0018F858(s32 handle, u8 channel, u8 level);
extern s32 func_0018F950(s32 handle, u8 channel, u8 level);
extern s32 func_0018FA48(s32 target, s32 *status);
extern s32 func_0019B7E8(void);
extern s32 func_0018F238(s32 *state);
extern u8 D_001A5D78[];
extern s32 D_002416BC;
extern s32 func_0018F5F8(s32 handle);
extern s32 D_002416C0;
extern s32 func_0018F6C0(s32 handle);
extern void func_0019B990(void);
extern s32 func_0018F788(s32 handle);
extern s32 D_00240658;
extern s32 func_0018EC48(s32 handle, s32 channels, void *data, s32 *size);
extern s32 D_002416D8;
extern s32 func_0019B9D0(void);
extern s32 func_0018EDB8(s32 handle, s32 channels, void *data, s32 *size);
extern s32 D_00241708[2];
extern s32 D_0024170C[] __attribute__((section(".sdata")));
extern s32 func_0018EF30(s32 handle, s32 direction, void *data, s32 *size);
extern s32 func_0018F0A8(s32 handle, s32 direction, void *data, s32 *size);
extern s32 D_00241700;
extern s32 D_00241730;
extern s32 D_0024172C;

/* localdecomp:start func_0019B608 */
s32 func_0019B608(s16 minPlayers, s16 maxPlayers, s32 option) {
    DmeState *state = &D_001A6F78;

    func_0011D534(state, 0, sizeof(*state));
    state->field01 = D_002416B0[0];
    state->field12 = 0;
    state->field13 = 0;
    state->field14 = 0;
    state->field15 = 0;
    state->field16 = 0;
    state->field20 = 0;
    state->field21 = 0;
    state->field18 = 0;
    state->field1c = 0;
    state->field23 = option;
    state->names[0][0] = 0;
    state->names[1][0] = 0;
    state->names[2][0] = 0;
    state->names[3][0] = 0;
    state->fielda4 = -1;
    state->fielda8 = 0;
    state->fieldbc = -1;
    state->fieldc4 = 0;
    state->field168 = 0;
    state->minPlayers = minPlayers;
    state->maxPlayers = maxPlayers;
    state->field17e = 0;
    state->field180 = 0;
    return 1;
}
/* localdecomp:end func_0019B608 */

/* localdecomp:start func_0019B6D8 */
s32 func_0019B6D8(s32 option) {
    if (func_0019B608(1, 8, option) == 0) {
        D_001A6F78.active = 1;
    }
    return 0;
}
/* localdecomp:end func_0019B6D8 */

/* localdecomp:start func_0019B710 */
s32 func_0019B710(void) {
    return D_001A6F99[0];
}
/* localdecomp:end func_0019B710 */

/* localdecomp:start func_0019B720 */
s32 func_0019B720(void) {
    return 0;
}
/* localdecomp:end func_0019B720 */

/* localdecomp:start func_0019B728 */
s32 func_0019B728(void) {
    MpNetworkState *net = &D_001A5CD0;

    net->updateStatus = func_0014B118() ? -12 : 0;
    return net->updateStatus;
}
/* localdecomp:end func_0019B728 */

/* localdecomp:start func_0019B760 */
s32 func_0019B760(void) {
    D_001A6F99[0] = 1;
    return 0;
}
/* localdecomp:end func_0019B760 */

/* localdecomp:start func_0019B778 */
s32 func_0019B778(void) {
    D_001A6F99[0] = 0;
    return 0;
}
/* localdecomp:end func_0019B778 */

/* localdecomp:start func_0019B788 */
s32 func_0019B788(void) {
    return D_001A6F98[0];
}
/* localdecomp:end func_0019B788 */

/* localdecomp:start func_0019B798 */
void func_0019B798(u8 value) {
    D_001A6F98[0] = value;
}
/* localdecomp:end func_0019B798 */

/* localdecomp:start func_0019B7A8 */
s32 func_0019B7A8(void) {
    return D_001A6F99[0];
}
/* localdecomp:end func_0019B7A8 */

/* localdecomp:start func_0019B7B8 */
s32 func_0019B7B8(void) {
    D_002416B8 = -1;
    func_0018E628(0, 0);
    return 0;
}
/* localdecomp:end func_0019B7B8 */

/* localdecomp:start func_0019B7E8 */
s32 func_0019B7E8(void) {
    VoiceStreamConfig config;

    if (D_002416B8 != -1) {
        func_0018F468(D_002416B8);
        D_002416B8 = -1;
    }

    D_002416C4 = 2;
    if (func_0018F2A8(0, D_00235B90)) {
        return 1;
    }

    config.mode = 3;
    config.output.channels = 1;
    config.output.bits = 16;
    config.output.rate = 8000;
    config.output.bufferSize = 2000;
    config.input.channels = 1;
    config.input.bits = 16;
    config.input.rate = 8000;
    config.input.bufferSize = 2000;
    if (func_0018EAE0(0, &config, &D_002416B8)) {
        return 1;
    }
    func_0018F858(D_002416B8, 0, 94);
    func_0018F950(D_002416B8, 0, 21);
    return 0;
}
/* localdecomp:end func_0019B7E8 */

/* localdecomp:start func_0019B8B0 */
s32 func_0019B8B0(void) {
    s32 status = 0;

    if (func_0018FA48(1, &status) == 1) {
        return 0;
    }
    if (D_002416C4 == 1) {
        status = func_0019B7E8();
    }
    func_0018F238(&D_002416C4);
    return status;
}
/* localdecomp:end func_0019B8B0 */

/* localdecomp:start func_0019B910 */
s32 func_0019B910(void) {
    s32 active = D_002416B8 != -1;

    D_001A5D78[0] = active;
    return active;
}
/* localdecomp:end func_0019B910 */

extern s32 func_0018F530(s32 handle);

/* localdecomp:start func_0019B928 */
s32 func_0019B928(s32 *ready) {
    *ready = 0;
    if (D_002416B8 == -1) {
        return 1;
    }
    if (D_002416BC == 1) {
        /* FAKEMATCH: dead branch, both arms return 0; it loads D_002416B8 where retail does (permuter find) */
        if (D_002416B8 || ready) {
            return 0;
        } else {
            return 0;
        }
    }
    if (func_0018F530(D_002416B8) == 0) {
        D_002416BC = *ready = 1;
        return 0;
    }
    return 1;
}
/* localdecomp:end func_0019B928 */

/* localdecomp:start func_0019B990 */
void func_0019B990(void) {
    if (D_002416BC == 1 && D_002416B8 != -1) {
        func_0018F5F8(D_002416B8);
        D_002416BC = 0;
    }
}
/* localdecomp:end func_0019B990 */

/* localdecomp:start func_0019B9D0 */
s32 func_0019B9D0(void) {
    if (D_002416B8 == -1) {
        return 0x80000000;
    }
    if (D_002416C0 != 1) {
        if (func_0018F6C0(D_002416B8)) {
            return 0x80000000;
        }
        D_002416C0 = 1;
    }
    return 0;
}
/* localdecomp:end func_0019B9D0 */

/* localdecomp:start func_0019BA28 */
s32 func_0019BA28(void) {
    if (D_002416B8 != -1) {
        func_0019B990();
        if (D_002416C0 == 1) {
            func_0018F788(D_002416B8);
            D_002416C0 = 0;
        }
        func_0018F468(D_002416B8);
        D_002416B8 = -1;
    }
    return 0;
}
/* localdecomp:end func_0019BA28 */

LINKER_REMNANT("asm/mp_core/remnants", func_0019BA88);

/* localdecomp:start func_0019BA98 */
s32 func_0019BA98(void *data, s32 size) {
    if (D_002416BC == 1 && size > 0 && data != 0) {
        D_00240658 = size;
        if (func_0018EC48(D_002416B8, 1, data, &D_00240658)) {
            D_00240658 = 0;
        }
    }
    return D_00240658;
}
/* localdecomp:end func_0019BA98 */

/* localdecomp:start func_0019BAF0 */
s32 func_0019BAF0(void *data, s32 size) {
    s32 count = 0;

    if (D_002416C0 == 0) {
        func_0019B9D0();
    }
    if (D_002416C0 == 1) {
        D_002416D8 = size;
        func_0018EDB8(D_002416B8, 1, data, &D_002416D8);
        count = D_002416D8;
    }
    return count;
}
/* localdecomp:end func_0019BAF0 */

/* localdecomp:start func_0019BB68 */
s32 func_0019BB68(s32 direction, void *data, s32 size) {
    D_00241708[direction] = size;
    if (direction == 0) {
        if (func_0018EF30(D_002416B8, 0, data, &D_00241708[0]) < 0) {
            return 0;
        }
    } else if (direction == 1) {
        if (func_0018F0A8(D_002416B8, 1, data, D_0024170C) < 0) {
            return 0;
        }
    } else {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_0019BB68 */

/* localdecomp:start func_0019BBD8 */
s32 func_0019BBD8(void) {
    if (D_00241700 < 100000 && D_00241730 != D_0024172C) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_0019BBD8 */
