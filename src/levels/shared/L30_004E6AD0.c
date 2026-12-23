#include "common.h"

typedef struct S_004E56D0 {
    u8 pad0[0x1B04];
    s32 x1B04;
    u8 pad1[0x1B24 - 0x1B08];
    u8 *x1B24;
    u8 pad2[0x25C0 - 0x1B28];
    u8 *x25C0;
} S_004E56D0;

typedef struct {
    u8 pad0[0x25C0];
    u8 *p25C0;
    s32 w25C4;
} S_004E6988;

extern S_004E6988 D_001A4BE0;
extern u8 *func_003C24B0(s32, s32);
extern void func_L01_0050FB40(s32, s32, f32);
extern void func_L30_004CF4B0(s32, s32);

typedef struct {
    u8 pad0[0x43];
    u8 b43;
} P_004E6D08;
typedef struct {
    u8 pad0[0xC08];
    s32 w_C08;
    u8 pad1[0x1AC0 - 0xC0C];
    s32 w_1AC0;
    u8 pad2[0x25C0 - 0x1AC4];
    P_004E6D08 *p_25C0;
    s32 w_25C4;
    u8 pad3[0x25CC - 0x25C8];
    s32 w_25CC;
    u8 pad4[0x25E9 - 0x25D0];
    u8 b_25E9;
    u8 pad5[0x25EB - 0x25EA];
    u8 b_25EB;
} S_004E6D08;

/* declared by functions of L30_004E5158.c, which this file was cut from */
extern void func_L30_004E71F0(s32);
extern void func_003C2880(void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern s32 func_L01_004F4E70(s32, s32);
extern void func_L30_004E6AD0(s32);
typedef struct {
    u8 pad0[0x40];
    f32 f40;
    f32 f44;
} S2_004E5DD8;
extern S2_004E5DD8 D_L30_001E9000;

/* localdecomp:start func_L30_004E6AD0 */
typedef struct S_004E6AD0 {
    u8 pad0[0x1B04];
    s32 x1B04;
    u8 pad1[0x1B10 - 0x1B08];
    void *x1B10;
    u8 pad2[0x1B24 - 0x1B14];
    u8 *x1B24;
    u8 pad3[0x25C0 - 0x1B28];
    u8 *x25C0;
    s32 x25C4;
    u8 pad4[0x25E9 - 0x25C8];
    u8 x25E9;
    u8 pad5;
    u8 x25EB;
} S_004E6AD0;

typedef struct V_004E6AD0 {
    f32 v[4];
} V_004E6AD0;

extern f32 func_L30_004E6988(void);
extern void func_L30_004E6A48(V_004E6AD0 *, f32);
extern void func_L30_004B7BC8(s32, s32, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_003A52A0(s32, s32, void *);
extern void func_L01_004AAC98(s32, s32, u8 *, s32);
extern void func_L30_00350DB0(V_004E6AD0 *, f32);
extern void func_L30_0034F1A8(V_004E6AD0 *, f32);
extern void func_L30_00347348(V_004E6AD0 *, f32);
extern void *func_L30_00351CB0(void *);

/* Fires the vid-comic hero's weapon: marks him as firing, starts the firing animation for his
   state, animates the held moby and creates the shot for the current weapon type. */
void func_L30_004E6AD0(s32 held) {
    V_004E6AD0 muzzle;
    f32 aim_angle;
    u8 *weapon;

    ((S_004E6AD0 *)&D_001A4BE0)->x25E9 = 1;
    ((S_004E6AD0 *)&D_001A4BE0)->x25EB = held;
    aim_angle = func_L30_004E6988();
    func_L30_004E6A48(&muzzle, aim_angle);
    if (((S_004E6AD0 *)&D_001A4BE0)->x25C4 == 0x9A) {
        func_L01_0050FB40(((S_004E6AD0 *)&D_001A4BE0)->x1B04 == 4 ? 0x3F : 0xF, 0, 3.0f);
    } else if (((S_004E6AD0 *)&D_001A4BE0)->x25C4 == 0xA3) {
        s32 sequence;

        sequence = ((S_004E6AD0 *)&D_001A4BE0)->x1B04 == 4 ? 0x17 : 0x19;

        if (((S_004E6AD0 *)&D_001A4BE0)->x25C0[0x43] != 0x10) {
            s32 frame_offset = ((S_004E6AD0 *)&D_001A4BE0)->x1B04 == 4;
            if (((S_004E6AD0 *)&D_001A4BE0)->x25C0[0x43] % 3 == 2) {
                frame_offset = 2;
                if (((S_004E6AD0 *)&D_001A4BE0)->x1B04 == 4) {
                    frame_offset = 0;
                }
            }
            if (((S_004E6AD0 *)&D_001A4BE0)->x25C0[0x43] % 3 == 0) {
                frame_offset = 1;
                if (((S_004E6AD0 *)&D_001A4BE0)->x1B04 == 4) {
                    frame_offset = 2;
                }
            }
            sequence = ((S_004E6AD0 *)&D_001A4BE0)->x25C0[0x43] + frame_offset;
        }
        func_L01_0050FB40(sequence, 0, 3.0f);
    } else if (((S_004E6AD0 *)&D_001A4BE0)->x1B04 != 4) {
        func_L30_004B7BC8(1, 0x3E, 0, 0);
    }
    weapon = ((S_004E6AD0 *)&D_001A4BE0)->x1B24;
    if (weapon != 0 && !((*(u8 **)(weapon + 0x24))[0xC] < 2) && weapon[0x43] != 1) {
        func_003C3A10(weapon, 1, 0, 4);
    }
    switch (((S_004E6AD0 *)&D_001A4BE0)->x1B04) {
    case 0:
        break;
    case 2:
        func_003A52A0(0x1F, 0, ((S_004E6AD0 *)&D_001A4BE0)->x25C0);
        func_L30_00350DB0(&muzzle, aim_angle);
        break;
    case 3:
        func_L01_004AAC98(0, 0, ((S_004E6AD0 *)&D_001A4BE0)->x1B24, 0x1C7D);
        func_L30_0034F1A8(&muzzle, aim_angle);
        break;
    case 4:
        if (((S_004E6AD0 *)&D_001A4BE0)->x1B10 == 0) {
            ((S_004E6AD0 *)&D_001A4BE0)->x1B10 = func_L30_00351CB0(((S_004E6AD0 *)&D_001A4BE0)->x25C0);
        }
        break;
    case 1:
    case 5:
        func_003A52A0(0, 0, ((S_004E6AD0 *)&D_001A4BE0)->x25C0);
        func_L30_00347348(&muzzle, aim_angle);
        break;
    }
}
/* localdecomp:end func_L30_004E6AD0 */

LINKER_REMNANT("asm/levels", func_L30_004E6D00);

/* localdecomp:start func_L30_004E6D08 */
/* Ends the vid-comic hero's firing pose: once the animation ends (and the shot is not
   hold-to-fire) it steps a recoil sequence back to its aiming one and clears the firing flag,
   which is also cleared when no object is at hero +0x1AC0 and his state type is not idle. */
void func_L30_004E6D08(void) {
    if (((*(S_004E6D08 *)&D_001A4BE0).w_C08 & 2) != 0 && (*(S_004E6D08 *)&D_001A4BE0).b_25EB == 0) {
        s32 sequence = (*(S_004E6D08 *)&D_001A4BE0).p_25C0->b43;
        if (sequence == 19 || sequence == 22 || sequence == 25 || sequence == 28 || sequence == 31) {
            func_L01_0050FB40((*(S_004E6D08 *)&D_001A4BE0).p_25C0->b43 - 2, 0, 3.0f);
        }
        (*(S_004E6D08 *)&D_001A4BE0).b_25E9 = 0;
    }
    if ((*(S_004E6D08 *)&D_001A4BE0).w_25CC != 0) {
        if ((*(S_004E6D08 *)&D_001A4BE0).w_1AC0 == 0) {
            (*(S_004E6D08 *)&D_001A4BE0).b_25E9 = 0;
        }
    }
}
/* localdecomp:end func_L30_004E6D08 */

/* localdecomp:start func_L30_004E6DC8 */
/* Returns the armed version of a hero animation sequence when a weapon moby is held (0x2C to
   0x30, 7 to 0x2F, 1 to 0x31 or 0x3F), else the sequence unchanged. */
s32 func_L30_004E6DC8(s32 sequence) {
    u8 *base = (u8 *)&D_001A4BE0;
    s32 armed;
    if (*(u8 **)(base + 0x1B24) != 0) {
        armed = 1;
    } else {
        armed = 0;
    }
    switch (sequence) {
    case 0x2C:
        if (armed) {
            return 0x30;
        }
        break;
    case 7:
        if (armed) {
            return 0x2F;
        }
        break;
    case 1:
        if (armed) {
            return *(s32 *)(base + 0x1B10) == 0 ? 0x31 : 0x3F;
        }
        break;
    }
    return sequence;
}
/* localdecomp:end func_L30_004E6DC8 */

/* localdecomp:start func_L30_004E6E50 */
/* Starts the vid-comic hero's melee swing: plays sequence 0x3A (restarting partway through if
   already playing), flags the swing, sets attack row 0, changes to state 0x9C unless walking and
   sets the landing lockout. */
void func_L30_004E6E50(void) {
    u8 *base = (u8 *)&D_001A4BE0;
    u8 *body = *(u8 **)(base + 0x25C0);
    s32 start_key = 0xE;
    s32 blend_ticks = 2;
    s32 state_type;

    if (body[0x43] == 0x3A) {
        start_key = 0xB;
        blend_ticks = 4;
    }
    func_L01_0050FB40(0x3A, start_key, (f32)blend_ticks);
    state_type = *(s32 *)(base + 0x25CC);
    *(s16 *)(base + 0x1B3C) = 1;
    *(s16 *)(base + 0xBDC) = 0;
    if (state_type != 2) {
        func_L30_004CF4B0(0x9C, 0);
    }
    *(s16 *)(base + 0x1E0) = 0x11;
}
/* localdecomp:end func_L30_004E6E50 */

/* localdecomp:start func_L30_004E6ED8 */
typedef int Q_004E6ED8 __attribute__((mode(TI)));

typedef struct V_004E6ED8 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_004E6ED8;

typedef struct S_004E6ED8 {
    u8 pad0[0xC08];
    s32 xC08;
    s32 xC0C;
    u8 pad1[0xC18 - 0xC10];
    f32 xC18;
    u8 pad2[0x1AE4 - 0xC1C];
    f32 x1AE4;
    u8 pad3[0x1B3C - 0x1AE8];
    s16 x1B3C;
    u8 pad4[0x25C0 - 0x1B3E];
    u8 *x25C0;
    u8 pad5[0x25CC - 0x25C4];
    s32 x25CC;
} S_004E6ED8;

extern f32 D_L30_001DBFD4;
__asm__(".extern D_L30_001DBFD4, 4");
extern void func_0038CE20(void *, void *, f32);
extern s32 func_L01_004EE7F8(f32);
extern s32 func_L01_004F4E70(s32, s32);
extern void func_L30_0034CB68(void *, void *, s32, s32, s32, s32, f32, f32);
extern s32 func_L30_004E6DC8(s32);

/* Per-frame update of the melee swing begun with sequence 0x3A: plays its cue sound, damages
   between animation frames 11 and 19, chains into the follow-up sequences and clears the swing
   flag once the sequence has changed. */
void func_L30_004E6ED8(void) {
    V_004E6ED8 push_dir;

    if (((S_004E6ED8 *)&D_001A4BE0)->x1B3C == 0) {
        return;
    }
    *(Q_004E6ED8 *)&push_dir = 0;
    push_dir.x = 1.0f;
    push_dir.w = 1.0f;
    if (*(u16 *)(((S_004E6ED8 *)&D_001A4BE0)->x25C0 + 0x34) & 0x8000) {
        func_0038CE20(&push_dir, &push_dir, -1.0f);
    }
    if (func_L01_004EE7F8(D_L30_001DBFD4) != 0) {
        func_L01_004F4E70(7, 0);
    }
    if (((S_004E6ED8 *)&D_001A4BE0)->xC0C == 0 && 11.0f < ((S_004E6ED8 *)&D_001A4BE0)->xC18
        && ((S_004E6ED8 *)&D_001A4BE0)->xC18 < 19.0f) {
        func_L30_0034CB68(((S_004E6ED8 *)&D_001A4BE0)->x25C0, &push_dir, 0, 0, 0, 0, ((S_004E6ED8 *)&D_001A4BE0)->x1AE4, 0.75f);
    }
    if (((S_004E6ED8 *)&D_001A4BE0)->x25CC == 2 && ((S_004E6ED8 *)&D_001A4BE0)->x25C0[0x43] == 0x3A
        && 27.5f <= ((S_004E6ED8 *)&D_001A4BE0)->xC18 && ((S_004E6ED8 *)&D_001A4BE0)->xC0C == 0) {
        func_L01_0050FB40(0x2D, 0, 6.0f);
    }
    if (((S_004E6ED8 *)&D_001A4BE0)->x25CC == 0 && ((S_004E6ED8 *)&D_001A4BE0)->x25C0[0x43] == 0x3A
        && (((S_004E6ED8 *)&D_001A4BE0)->xC08 & 2)) {
        func_L01_0050FB40(func_L30_004E6DC8(1), 0, 4.0f);
    }
    if (((S_004E6ED8 *)&D_001A4BE0)->x25C0[0x43] != 0x3A) {
        ((S_004E6ED8 *)&D_001A4BE0)->x1B3C = 0;
    }
}
/* localdecomp:end func_L30_004E6ED8 */

/* localdecomp:start func_L30_004E70A8 */
typedef struct {
    u8 pad0[0x18];
    u8 *x18;
} S_004E70A8;
typedef struct {
    u8 pad0[0x1DC];
    s16 h1DC;
    u8 pad1[0x25C0 - 0x1DE];
    u8 *p25C0;
} H_004E70A8;

extern u8 *D_L30_001ED080[];
extern s32 func_L30_004E5370(void);
extern f32 func_0038CE68(void *, void *);
extern void func_L01_00446978(void *, void *);

/* Queues a damage record on each of n target mobys (the last ray-hit moby when n is below 2).
   For the hero's own moby, the hit is skipped while his melee window is active and the source is
   ahead of him, unless the record has flag 0x20000. Returns 1 if the hero was hit and his timer
   at +0x1DC is clear. */
s32 func_L30_004E70A8(u8 *source, u8 *damage, s32 unused, s32 count) {
    f32 to_source[4] __attribute__((aligned(16)));
    s32 hero_hit = 0;
    s32 i;
    u8 *target;

    for (i = 0; i < count; i++) {
        if (count >= 2) {
            target = D_L30_001ED080[i];
        } else {
            target = ((S_004E70A8 *)&D_L30_001E9000)->x18;
        }
        if (target == ((H_004E70A8 *)&D_001A4BE0)->p25C0) {
            __asm__ __volatile__(
                "lqc2 $vf2, 0x10(%1)\n"
                "lqc2 $vf1, 0x10(%2)\n"
                "vsub.xyz $vf1, $vf1, $vf2\n"
                "sqc2 $vf1, 0(%0)\n"
                : : "r"(to_source), "r"(target), "r"(source) : "memory");
            if (!func_L30_004E5370() || func_0038CE68(((H_004E70A8 *)&D_001A4BE0)->p25C0 + 0xC0, to_source) < 0.0f
                || (*(s32 *)(damage + 0x14) & 0x20000)) {
                func_L01_00446978(target, damage);
                if (((H_004E70A8 *)&D_001A4BE0)->h1DC == 0) {
                    hero_hit = 1;
                }
            }
        } else if (target != 0) {
            func_L01_00446978(target, damage);
        }
    }
    return hero_hit;
}
/* localdecomp:end func_L30_004E70A8 */

/* localdecomp:start func_L30_004E71F0 */
typedef int Q_004E71F0 __attribute__((mode(TI)));

typedef struct E_004E71F0 {
    s32 x0;
    u8 pad[0xC];
} E_004E71F0;

typedef struct S_004E71F0 {
    u8 pad0[0x80];
    Q_004E71F0 x80;
    Q_004E71F0 x90;
    u8 pad1[0x1AB0 - 0xA0];
    E_004E71F0 x1AB0[3];
    u8 pad2[0x1AFC - 0x1AE0];
    s32 x1AFC;
    u8 pad3[0x25C0 - 0x1B00];
    u8 *x25C0;
} S_004E71F0;

typedef struct G_004E71F0 {
    u8 pad[0x77];
    u8 x77;
} G_004E71F0;

extern G_004E71F0 D_00142660_004E71F0;
__asm__(".extern D_00142660_004E71F0, 16");
extern void func_003C2880(void *);
extern s32 func_L01_0044E7D8(void *);
extern void func_L01_0044E820(void *, s32);

/* Replaces the hero's body moby with one of class 0x1EF9 (when a0 is set) or 0x1363, keeping
   position, lighting and animation state, and sets or clears the matching save flag. */
void func_L30_004E71F0(s32 alternate) {
    u8 sequences[2];
    u8 frames[2];
    u8 *moby;
    s32 i;
    s32 class_id = alternate != 0 ? 0x1EF9 : 0x1363;

    sequences[0] = ((S_004E71F0 *)&D_001A4BE0)->x25C0[0x42];
    sequences[1] = ((S_004E71F0 *)&D_001A4BE0)->x25C0[0x43];
    frames[0] = ((S_004E71F0 *)&D_001A4BE0)->x25C0[0x40];
    frames[1] = ((S_004E71F0 *)&D_001A4BE0)->x25C0[0x41];
    if (alternate != 0) {
        D_00142660_004E71F0.x77 |= 0x80;
    } else {
        D_00142660_004E71F0.x77 &= 0x7F;
    }
    moby = func_003C24B0(class_id, 0x80);
    if (moby == 0) {
        return;
    }
    *(s16 *)(moby + 0x32) = 0xFF;
    *(Q_004E71F0 *)(moby + 0x10) = ((Q_004E71F0 *)((u8 *)&D_001A4BE0 + 0x80))[0];
    *(Q_004E71F0 *)(moby + 0xF0) = ((Q_004E71F0 *)((u8 *)&D_001A4BE0 + 0x80))[1];
    *(long *)(moby + 0x38) = *(long *)(((S_004E71F0 *)&D_001A4BE0)->x25C0 + 0x38);
    func_003C2880(((S_004E71F0 *)&D_001A4BE0)->x25C0);
    ((S_004E71F0 *)&D_001A4BE0)->x25C0 = moby;
    *(s32 *)(moby + 0x64) = 0;
    *(u16 *)(((S_004E71F0 *)&D_001A4BE0)->x25C0 + 0x34) |= 2;
    *(f32 *)(((S_004E71F0 *)&D_001A4BE0)->x25C0 + 0x2C) *= 0.83f;
    if (*(s16 *)(((S_004E71F0 *)&D_001A4BE0)->x25C0 + 0xAA) == 0x1EF9) {
        ((S_004E71F0 *)&D_001A4BE0)->x1AFC = func_L01_0044E7D8(((S_004E71F0 *)&D_001A4BE0)->x25C0);
        func_L01_0044E820(((S_004E71F0 *)&D_001A4BE0)->x25C0, 0x606060);
    } else {
        func_L01_0044E820(((S_004E71F0 *)&D_001A4BE0)->x25C0, ((S_004E71F0 *)&D_001A4BE0)->x1AFC);
    }
    ((S_004E71F0 *)&D_001A4BE0)->x25C0[0x42] = sequences[0];
    ((S_004E71F0 *)&D_001A4BE0)->x25C0[0x43] = sequences[1];
    ((S_004E71F0 *)&D_001A4BE0)->x25C0[0x40] = frames[0];
    ((S_004E71F0 *)&D_001A4BE0)->x25C0[0x41] = frames[1];
    for (i = 2; i >= 0; i--) {
        ((S_004E71F0 *)&D_001A4BE0)->x1AB0[i].x0 = 0;
    }
}
/* localdecomp:end func_L30_004E71F0 */
