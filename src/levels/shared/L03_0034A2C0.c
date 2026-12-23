#include "common.h"
#include "vu0.h"

typedef int q128 __attribute__((mode(TI)));

typedef struct {
    char pad0[0x150];
    q128 unk150;
    char pad160[0x190 - 0x160];
    q128 unk190;
    char pad1A0[0x300 - 0x1A0];
    q128 unk300;
    char pad310[0x940 - 0x310];
    q128 unk940;
} Vars;

typedef struct {
    char pad0[0x10];
    q128 pos;
    char pad20[0x34 - 0x20];
    u16 flags;
    char pad36[0x68 - 0x36];
    Vars *vars;
    char pad6C[0xA8 - 0x6C];
    u8 unkA8;
    char padA9[0xAA - 0xA9];
    s16 oClass;
} Moby;

/* localdecomp:start func_L03_0034A2C0 */
extern void func_L01_004450F0(Moby *, s32, s32);
extern s32 func_L01_00456250(void *);
extern s32 func_L01_004561B8(u8 *);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L03_0034A4B8(void *, s32);
extern void func_L01_004AA7E8(void *, s32);
extern f32 func_L03_0034B440(s32, s32, s32, f32, f32, f32);
extern f32 func_003C4088(f32, f32, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern void func_L01_0043B9E8(u8 *, s32, s32, s32);
extern s32 func_0038CAD0(void *);
extern void func_003C2880(void *);
extern u8 D_001A4C60[];
__asm__(".extern D_L03_001DF4C0, 4");
extern s32 D_L03_001DF4C0;
__asm__(".extern D_L03_001DD610, 4");
extern s32 D_L03_001DD610;

/* Updates a moby that waits to be triggered, bursts into sparkles and disappears, or, in state
   3, drifts by the velocity at pvars +0 while its size, color and opacity change over the timer
   at pvars +0x2C, then removes itself. */
void func_L03_0034A2C0(u8 *moby) {
    u8 *pvars;
    f32 progress;
    s32 colour;

    pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        *(s32 *)(pvars + 0x24) = 0;
        *(f32 *)(moby + 0x14) = *(f32 *)(D_001A4C60 + 4);
        func_L01_004450F0((Moby *)moby, 1, -1);
        break;
    case 1:
        if (func_L01_00456250(moby) != 0) {
            func_L01_004450F0((Moby *)moby, 2, -1);
        }
        break;
    case 2:
        if (func_L01_004561B8(moby) != 0) {
            if (D_L03_001DF4C0 >= 0x1F) {
                func_003A52A0(0, 0, moby);
            }
            func_L03_0034A4B8(moby + 0x10, 10);
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
            func_L01_004AA7E8(moby, 1);
        }
        break;
    case 3:
        *(s32 *)(moby + 0x48) = 0;
        progress = func_L03_0034B440(1, 0, 0, (f32)*(s32 *)(pvars + 0x2C), (f32)*(s32 *)(pvars + 0x28), 1.0f);
        moby[0x23] = (s32)((1.0f - progress) * 128.0f);
        if (D_L03_001DD610 != 0) {
            *(u16 *)(moby + 0x34) |= 8;
        } else {
            *(u16 *)(moby + 0x34) &= ~8;
        }
        *(f32 *)(moby + 0x2C) = func_003C4088(*(f32 *)(pvars + 0x1C), *(f32 *)(pvars + 0x20), progress);
        colour = func_0038DBD8(*(s32 *)(pvars + 0x18), *(s32 *)(pvars + 0x14), progress);
        vec_add_ab(moby + 0x10, moby + 0x10, pvars);
        func_L01_0043B9E8(moby, colour & 0xFF, (colour >> 8) & 0xFF, (colour >> 16) & 0xFF);
        if (func_0038CAD0(pvars + 0x2C) != 0) {
            func_003C2880(moby);
        }
        break;
    }
}
/* localdecomp:end func_L03_0034A2C0 */

/* localdecomp:start func_L03_0034A4B8 */
extern vu0_v4 D_L03_001E2440;
extern void func_0038CF68(void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern void func_0038D890(void *, void *, void *, f32);
extern f32 func_L01_00443A18(f32, f32);
extern u8 *func_L01_0046B458(void *position, s32 life, f32 size, f32 start_size, s32 colour, s32 roll_kind, s32 spin, void *velocity, f32 unk, s32 delay);

/* Throws count pairs of sparkle particles from a position, fanned out around the direction of
   the camera and tossed upward. */
void func_L03_0034A4B8(void *origin, s32 count) {
    f32 *position = origin;
    vu0_v4 velocity, spawn_at, to_camera, axis, offset;
    f32 size, angle, spread, dt;
    s32 spin, i;
    u8 *p;
    vec_sub_ab(&to_camera, &D_L03_001E2440, position);
    func_0038CF68(&offset, &to_camera, 0.3f);
    to_camera.z = 0.0f;
    axis.x = 0.0f;
    axis.y = 0.0f;
    axis.z = 1.0f;
    axis.w = 1.0f;
    i = 0;
    if (count > 0) {
        dt = 0.020000001f;
        spread = to_camera.z;
        while (i < count) {
            size = func_003824E0(0.5f, 2.0f);
            spin = func_00382468(2);
            if (spin == 0) spin--;
            angle = func_003824E0(-1.0471976f, 1.0471976f);
            func_0038D890(&velocity, &to_camera, &axis, angle);
            func_0038CF68(&velocity, &velocity, func_003824E0(0.05f, 3.0f) * dt);
            velocity.z = func_003824E0(1.0f, 5.0f) * dt;
            vec_add_ab(&spawn_at, position, &offset);
            position[0] += func_L01_00443A18(spread, 0.15f);
            position[1] += func_L01_00443A18(spread, 0.15f);
            position[2] += func_L01_00443A18(spread, 0.15f);
            p = func_L01_0046B458(&spawn_at, 50, size * 0.1f, size, 0xDD10FF10, 0, spin, &velocity, 0.0028800003f, 0);
            if (p) p[9] = 0x74;
            p = func_L01_0046B458(&spawn_at, 50, size * 0.07f, size * 0.7f, 0xDD10FF10, 1, -spin, &velocity, 0.0028800003f, 0);
            if (p) p[9] = 0x74;
            i++;
        }
    }
}
/* localdecomp:end func_L03_0034A4B8 */

/* localdecomp:start func_L03_0034A760 */
extern u8 *func_L01_00447490(u8 *, s32, s32);
/* Takes the moby's pending hit: if it came from a moby of class 208 or 2085, sets the byte at
   +0xBC. The hit slot is then cleared. */
void func_L03_0034A760(u8 *moby) {
    u8 *hit = func_L01_00447490(moby, 0x10000, 0);
    if (hit != 0) {
        u8 *attacker = *(u8 **)(hit + 32);
        if (attacker != 0) {
            s16 class_id = *(s16 *)(attacker + 170);
            if (class_id == 208 || class_id == 2085) {
                moby[188] = 1;
            }
        }
    }
    moby[168] = 255;
}
/* localdecomp:end func_L03_0034A760 */

LINKER_REMNANT("asm/levels", func_L03_0034A7C8);

/* localdecomp:start func_L03_0034A7D8 */
extern void func_003C6680(void *, void *, s32, s32, void *, s32, s32, s32, void *, void *, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern f32 func_L01_004395E0(void *);
extern void func_003A4F28(s32);
extern void func_003C6990(void *, void *, s32);
__asm__(".extern D_L03_001DD620, 4");
extern f32 D_L03_001DD620;
__asm__(".extern D_L03_001DD624, 4");
extern f32 D_L03_001DD624;
extern u8 D_001A30B0[];

/* Updates a part that waits raised for a hit from one of two weapons, lowers to its base height,
   stays down for a time set by pvars +0x150 and +0x154, then rises again. The height at pvars
   +0x78 eases toward its goal each frame. */
void func_L03_0034A7D8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 sound_slot;
    u8 *sound;

    func_L03_0034A760(moby);
    switch (moby[0x20]) {
    case 0:
        *(f32 *)(pvars + 0x158) = *(f32 *)(moby + 0x18);
        func_003C6680(moby, pvars + 0x70, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        *(q128 *)(pvars + 0x70) = *(q128 *)(moby + 0x10);
        *(f32 *)(pvars + 0x78) += D_L03_001DD620;
        if (moby[0x43] != 0) {
            func_003C3A10(moby, 0, 0, 10);
        }
        func_L01_004450F0((Moby *)moby, 4, -1);
        break;
    case 1:
        *(f32 *)(pvars + 0x78) += (*(f32 *)(pvars + 0x158) + D_L03_001DD620 - *(f32 *)(pvars + 0x78)) * (D_L03_001DD624 * 1.2f);
        if (moby[0xBC] != 0) {
            if (moby[0x43] != 1) {
                func_003C3A10(moby, 1, 0, 10);
            }
            func_L01_004450F0((Moby *)moby, 2, -1);
        }
        break;
    case 2:
        *(f32 *)(pvars + 0x78) += (*(f32 *)(pvars + 0x158) - *(f32 *)(pvars + 0x78)) * (D_L03_001DD624 * 1.2f);
        if (func_L01_004561B8(moby)) {
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
            *(s32 *)(pvars + 0x14C) = func_003A52A0(0, 4, moby);
        }
        if (moby[0x60] & 2) {
            if (moby[0x43] != 2) {
                func_003C3A10(moby, 2, 0, 10);
            }
            func_L01_004450F0((Moby *)moby, 3, -1);
        }
        break;
    case 3:
        *(f32 *)(pvars + 0x78) += (*(f32 *)(pvars + 0x158) - *(f32 *)(pvars + 0x78)) * (D_L03_001DD624 * 1.2f);
        if (func_L01_004561B8(moby)) {
            *(s32 *)(pvars + 0x148) = 200;
        }
        if ((f32)((*(u16 *)(moby + 0x96))++) > ((*(f32 *)(pvars + 0x150) + *(f32 *)(pvars + 0x154)) * 60.0f * 5.0f + 2.0f) / 6.0f) {
            if (moby[0x43] != 3) {
                func_003C3A10(moby, 3, 0, 10);
            }
            func_L01_004450F0((Moby *)moby, 4, -1);
        }
        break;
    case 4:
        *(f32 *)(pvars + 0x78) += (*(f32 *)(pvars + 0x158) + D_L03_001DD620 - *(f32 *)(pvars + 0x78)) * (D_L03_001DD624 * 1.2f);
        if (moby[0x42] == 3) {
            if (func_L01_004395E0(moby) > 5.0f) {
                *(s32 *)(moby + 0x98) = 0;
            }
        }
        if (moby[0x60] & 2) {
            if (moby[0x43] != 0) {
                func_003C3A10(moby, 0, 0, 10);
            }
            moby[0xBC] = 0;
            *(s32 *)(moby + 0x98) = 0;
            func_L01_004450F0((Moby *)moby, 1, -1);
            sound_slot = *(s32 *)(pvars + 0x14C);
            if (sound_slot != -1) {
                sound = D_001A30B0 + (sound_slot << 7);
                if (*(u8 **)(sound + 0xDC) == moby && sound[0xD0] != 0) {
                    func_003A4F28(sound_slot);
                }
            }
            *(s32 *)(pvars + 0x14C) = -1;
        }
        break;
    }
    func_003C6990(moby, pvars + 0x70, 0);
}
/* localdecomp:end func_L03_0034A7D8 */

/* localdecomp:start func_L03_0034AB60 */
extern void func_L01_004450F0(Moby *, s32, s32);
extern void func_L03_0034AF98(u8 *);
extern void func_L03_0034B008(u8 *);
extern void func_L03_0034AC40(u8 *);
extern u8 D_001426E0[];

/* State dispatcher: sets itself up, then waits for the byte at D_001426E0 +0xDB to pick state 2
   or 3, and runs that state's handler. */
void func_L03_0034AB60(u8 *moby) {
    switch (moby[0x20]) {
    case 0:
        func_L03_0034AF98(moby);
        break;
    case 1:
        if (D_001426E0[0xDB] == 1) {
            func_L01_004450F0((Moby *)moby, 2, -1);
        }
        if (D_001426E0[0xDB] == 2) {
            func_L01_004450F0((Moby *)moby, 3, -1);
        }
        break;
    case 2:
        func_L03_0034B008(moby);
        break;
    case 3:
        func_L03_0034AC40(moby);
        break;
    }
}
/* localdecomp:end func_L03_0034AB60 */

/* localdecomp:start func_L03_0034AC40 */
extern s32 func_L01_004561B8(u8 *);
extern void func_L01_005003D0(s32, s32);
extern void func_L01_003EB438(s32, void *, void *, s32, s32, s32);
extern void func_L01_003EB3C0(s32, void *);
extern void func_L01_003EB350(s32, void *);
extern s32 func_0039EC28(s32, s32);
extern void func_L01_00452560(s32, s32, s32, s32, s32, s32, s32);
extern void func_00392DF0(s32, s32);
extern s32 func_L03_0034AE68(u8 *, s32);
extern void func_L03_0034AED8(void *, Moby *);
extern u8 D_L03_001E24C0[];
extern u8 *D_L03_001DFA80;
extern s32 D_L03_001E1410[] __attribute__((section(".sdata")));
typedef struct {
    u8 pad0[0x558];
    u8 f558;
    u8 pad559[0x5C0 - 0x559];
} P_0034AC40;
extern P_0034AC40 D_001CD0C0[];
extern u8 *D_001D52FC;
extern u8 *D_L03_001DF9A8;
typedef struct {
    u8 pad[0x100];
} S_0034AC40;
extern S_0034AC40 *D_L03_001DF99C_0034AC40;
__asm__(".extern D_L03_001DD63C, 4");
extern s32 D_L03_001DD63C;

/* State 3 of the moby: on entry switches to a scripted camera and lists up to five of the eight
   records at D_001CD0C0 whose byte +0x558 is set. Afterwards Start requests a change to level 3,
   and the four mobys listed at pvars +0x10 are reset when fewer than two of them are left. */
void func_L03_0034AC40(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 count = 0;
    s32 i;
    s32 j;
    u8 *other;

    if (func_L01_004561B8(moby) != 0) {
        func_L01_005003D0(0x74, 1);
        func_L01_003EB438(0, D_L03_001E24C0, D_L03_001E24C0 + 0x10, 1, 100, 0);
        func_L01_003EB3C0(0, D_L03_001DFA80 + (*(s32 *)(pvars + 0xC) << 7) + 0x70);
        func_L01_003EB350(0, D_L03_001DFA80 + (*(s32 *)(pvars + 0xC) << 7) + 0x30);
        D_001426E0[0xDB] = 0;
        func_0039EC28(0, 3);
        D_L03_001DD63C = 0;
        for (j = 3; j >= 0; j--) {
            D_L03_001E1410[j] = -1;
        }
        for (j = 0; j < 8 && count < 5; j++) {
            if (D_001CD0C0[j].f558 != 0) {
                D_L03_001E1410[count] = j;
                count++;
            }
        }
        func_L01_00452560(0, 5, 0xE79, 1, 0, 0, 0);
    }
    if (*(s32 *)(D_001D52FC + 0x1A4) & 0x800) {
        func_00392DF0(3, 1);
    }
    /* With fewer than two left (states 2 and 3 not counted), every moby of class 0x1B9B has its
       byte +0xBC set. */
    if (func_L03_0034AE68(moby, 1) < 2) {
        D_L03_001DD63C = 1;
        for (other = D_L03_001DF9A8; other != 0; other = *(u8 **)(other + 0x28)) {
            if (*(s16 *)(other + 0xAA) == 0x1B9B) {
                other[0xBC] = 1;
            }
        }
    }
    if (func_L03_0034AE68(moby, 0) < 2) {
        for (i = 0; i < 4; i++) {
            func_L03_0034AED8(moby, (Moby *)&D_L03_001DF99C_0034AC40[((s32 *)(pvars + 0x10))[i]]);
        }
        D_L03_001DD63C = 0;
    }
}
/* localdecomp:end func_L03_0034AC40 */

/* localdecomp:start func_L03_0034AE68 */
typedef struct {
    u8 pad[32];
    u8 type;
    u8 pad2[223];
} E_0034A2A8;
extern E_0034A2A8 *D_L03_001DF99C;
/* Counts which of the four mobys listed at pvars +0x10 are not in state 3; with the flag set,
   those in state 2 are left out as well. */
s32 func_L03_0034AE68(u8 *moby, s32 skip_state_2) {
    s32 *indices = (s32 *)(*(u8 **)(moby + 104) + 16);
    s32 count = 0;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (indices[i] != -1) {
            u8 state = D_L03_001DF99C[indices[i]].type;
            if (state != 3 && (skip_state_2 == 0 || state != 2)) {
                count++;
            }
        }
    }
    return count;
}
/* localdecomp:end func_L03_0034AE68 */

/* localdecomp:start func_L03_0034AED8 */
extern void func_L01_004450F0(Moby *, s32, s32);

/* Puts a moby back at the start position saved in its pvars (the offset depends on its class),
   makes it visible again and returns it to state 0. Does nothing if either argument is 0. */
void func_L03_0034AED8(void *owner, Moby *moby) {
    if (owner == 0 || moby == 0) {
        return;
    }
    if (moby->oClass == 7003) {
        moby->pos = moby->vars->unk940;
    }
    if (moby->oClass == 7062) {
        moby->pos = moby->vars->unk150;
    }
    if (moby->oClass == 7063) {
        moby->pos = moby->vars->unk300;
    }
    if (moby->oClass == 7066) {
        moby->pos = moby->vars->unk190;
    }
    moby->unkA8 = 255;
    moby->flags &= ~2;
    func_L01_004450F0(moby, 0, -1);
}
/* localdecomp:end func_L03_0034AED8 */
