#include "common.h"
#include "vu0.h"

typedef struct S_003BED98 {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x75];
    u16 countdown;
} S_003BED98;

/* localdecomp:start func_L17_003BEB98 */
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_L17_003BE8C8(u8 *, s32, s32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, u8);

/* When the moby has queued damage, destroys it with its effects: piece mask 0x7F, wreck class
   0x1EAD and all three effects. */
void func_L17_003BEB98(void *moby) {
    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_L17_003BE8C8(moby, 0x7F, 0x1EAD, -1.5f, 1.0f, 1, 1, 1, 0x50202020, 0x60CC20, 0xFF4020, 0x7F60A0FF, 0x280000FF, 1);
    }
}
/* localdecomp:end func_L17_003BEB98 */

/* localdecomp:start func_L17_003BEC30 */
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern void func_L01_00470668(void *, void *, s32, f32);

/* Sprays count glare particles from a point offset along the moby's up axis. They fly along that
   axis with a random sideways spread, at rise_speed plus up to rise_speed_range. */
void func_L17_003BEC30(S_003BED98 *moby, s32 count, f32 offset, f32 unused, f32 spread, f32 rise_speed, f32 rise_speed_range, f32 gravity) {
    u8 *moby_bytes = (u8 *)moby;
    vu0_v4 velocity, pos, up_offset;
    s32 i;

    for (i = 0; i < count; i++) {
        pos = *(vu0_v4 *)(moby_bytes + 0x10);
        up_offset = *(vu0_v4 *)(moby_bytes + 0xE0);
        func_0038CF68(&up_offset, &up_offset, *(f32 *)(moby_bytes + 0x2C) / *(f32 *)(*(u8 **)(moby_bytes + 0x24) + 0x24) * offset);
        vec_add_ab(&pos, &pos, &up_offset);
        velocity = *(vu0_v4 *)(moby_bytes + 0xE0);
        velocity.x += func_003824E0(-spread, spread);
        velocity.y += func_003824E0(-spread, spread);
        func_0038CE20(&velocity, &velocity, (rise_speed + func_003824E0(0.0f, rise_speed_range)) * 0.020000001f);
        func_L01_00470668(&pos, &velocity, 0x32, gravity * 0.00040000002f);
    }
}
/* localdecomp:end func_L17_003BEC30 */

/* localdecomp:start func_L17_003BED98 */
extern void func_L17_003BEC30(S_003BED98 *, s32, f32, f32, f32, f32, f32, f32);
extern s32 func_00382468(s32);
extern s32 func_00382498(s32, s32);
extern void func_L01_004450F0(u8 *, s32, s32);

/* In state 0, counts down and then sprays sparks; after each spray it usually waits a random 30
   to 250 frames for another, and one time in ten moves on to state 1. */
void func_L17_003BED98(S_003BED98 *moby) {
    s32 frames_left;

    if (moby->state == 0) {
        frames_left = moby->countdown;
        if (frames_left == 0) {
            func_L17_003BEC30(moby, 3, -1.5f, 0.15f, 0.25f, -6.0f, -5.0f, 10.0f);
            if (func_00382468(10) < 9) {
                moby->countdown = func_00382498(30, 250);
            } else {
                func_L01_004450F0((u8 *)moby, 1, -1);
            }
        } else {
            moby->countdown = frames_left - 1;
        }
    }
}
/* localdecomp:end func_L17_003BED98 */

/* localdecomp:start func_L17_003BEE50 */
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_L17_003BE8C8(u8 *, s32, s32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, u8);

/* When the moby has queued damage, destroys it with its effects: piece mask 0x3F, wreck class
   0x1EC1 and all three effects, with its own colors and a larger blast. */
void func_L17_003BEE50(void *moby) {
    if (func_L01_00447490(moby, -1, 0) != 0) {
        func_L17_003BE8C8(moby, 0x3F, 0x1EC1, 1.5f, 3.0f, 1, 1, 1, 0x802060C0, 0x2060CC, 0x20CC80, 0x80608080, 0x280000FF, 0);
    }
}
/* localdecomp:end func_L17_003BEE50 */

/* localdecomp:start func_L17_003BEEE8 */
typedef struct { u8 p0[0x30]; vu0_v4 pos; u8 p40[0x40]; } N_3BEEE8;
extern u8 D_001A4C60[];
extern u8 *D_L17_001DF180;
__asm__(".extern D_L17_001DF180, 16");
extern f32 func_0038CE68(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);

/* Writes to the hero's vector at +0x310 (probably his up direction) the unit vector from his
   position toward the line through the two cuboids named in the moby's pvars, with w set to 1.
   Does nothing if either cuboid index is negative. */
void func_L17_003BEEE8(u8 *moby) {
    s32 *cuboids = *(s32 **)(moby + 0x68);
    vu0_v4 line_start, axis, hero_offset, radial;
    vu0_q hero_position_q;
    f32 fraction;
    s32 first = cuboids[0];

    if (first < 0 || cuboids[1] < 0) return;
    __asm__("lqc2 %0, %1" : "=j"(hero_position_q) : "m"(*(vu0_v4 *)D_001A4C60));
    line_start = ((N_3BEEE8 *)D_L17_001DF180)[first].pos;
    vec_sub_ba(&axis, &((N_3BEEE8 *)D_L17_001DF180)[cuboids[1]].pos, &line_start);
    {
        vu0_q qa, qr;
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(line_start));
        __asm__("vsub.xyz %0, %1, %2" : "=j"(qr) : "j"(hero_position_q), "j"(qa));
        __asm__("sqc2 %1, %0" : "=m"(hero_offset) : "j"(qr));
    }
    fraction = func_0038CE68(&axis, &hero_offset);
    fraction = fraction / func_0038CE68(&axis, &axis);
    func_0038CE20(&radial, &axis, fraction);
    vec_sub_ab(&radial, &hero_offset, &radial);
    func_0038CF68(D_001A4C60 + 0x290, &radial, -1.0f);
    *(f32 *)(D_001A4C60 + 0x29C) = 1.0f;
}
/* localdecomp:end func_L17_003BEEE8 */

/* localdecomp:start func_L17_003BF000 */
typedef int u128_t __attribute__((mode(TI)));

typedef struct P_3BF000 {
    u8 pad0[0x8];
    f32 home_z;
    u8 pad1[0x4];
    f32 home_yaw;
    s16 timer;
} P_3BF000;

typedef struct S_3BF000 {
    u8 pad0[0x18];
    f32 z;
    u8 pad1[0x4];
    u8 state;
    u8 pad2[0x3];
    struct { u8 pad[0x24]; f32 f24; } *f24;
    u8 pad3[0x4];
    f32 scale;
    u8 pad4[0x1];
    u8 f31;
    u8 pad5[0x2];
    u16 mode_flags;
    u8 pad6[0xC];
    u8 sequence;
    u8 target_sequence;
    u8 pad7[0x1C];
    u8 anim_flags;
    u8 pad8[0x7];
    P_3BF000 *pvars;
    u8 pad9[0x84];
    f32 fF0;
    f32 fF4;
    f32 yaw;
} S_3BF000;

extern u8 D_001A4BE0[];
extern u8 D_001A4C60[];
extern u8 D_001CCFD0[];
extern u8 D_00142CC0[];
extern u8 D_00142D60[];
typedef struct T_3BF000 { s16 f0; s16 f2; s32 f4; } T_3BF000;
extern T_3BF000 D_L17_001DEDB4;
extern f32 D_L17_001DE66C;
extern f32 D_L17_001DE670;
extern f32 D_L17_001DE674;
extern s32 D_L17_001DE9DC;
__asm__(".extern D_L17_001DE66C, 4");
__asm__(".extern D_L17_001DE670, 4");
__asm__(".extern D_L17_001DE674, 4");
__asm__(".extern D_L17_001DE9DC, 4");
__asm__(".extern D_L17_001DEDB4, 16");

void func_L05_003DDB90(void *);
void func_L05_003DD790(void *);
void func_L04_003E3978(void *);
void func_003A1798(void);
void func_L01_004F50C8(void *, void *, s32, s32);
void func_L01_003EB5E0(s32, s32);
s32 func_0039EC28(s32, s32);
s32 func_0039EF28(void);
void func_L01_004450F0(u8 *, s32, s32);
void func_003C3A10(void *, s32, s32, s32);
void func_L01_00451F60(s32, s32, s32);
void func_003C2880(void *);
void func_L01_0050FB40(s32, s32, f32);
s32 func_L01_004561B8(void *);
s32 func_0038CB00(void *);
s32 func_L01_0041A5B0(s32, s32);
f32 func_0038DAB8(f32, f32);
f32 func_L01_0040E548(void *, void *);

/* Update of a one-time pickup, removed at once if already collected. Touching it starts a scene
   in which it follows the hero while the camera circles him; then it shows a message, records
   the item as owned, refreshes objectives, autosaves, puts the hero back and finally asks for a
   help message before deleting itself. */
void func_L17_003BF000(void *moby_ptr) {
    S_3BF000 *moby = moby_ptr;
    P_3BF000 *pvars;
    u8 *voice_state;
    u8 *hero;

    pvars = moby->pvars;
    if (moby->state == 0) {
        if (D_00142CC0[0] != 0) {
            func_003C2880(moby);
            return;
        } else {
            f32 height;
            *(u128_t *)pvars = *(u128_t *)((u8 *)moby + 0x10);
            pvars->home_yaw = moby->yaw;
            moby->scale = moby->f24->f24 * D_L17_001DE66C;
            height = pvars->home_z + D_L17_001DE670;
            moby->fF4 = 1.5707964f;
            moby->z = height;
            func_L01_004450F0((u8 *)moby, 1, -1);
        }
    }

    switch (moby->state) {
    case 1:
        func_L05_003DDB90(moby);
        moby->fF0 = func_0038DAB8(moby->fF0, D_L17_001DE674 * 0.017453292f * 0.020000001f);
        if (func_L01_0040E548((u8 *)moby + 0x10, D_001A4C60) < 9.0f) {
            func_L05_003DD790(moby);
        }
        break;
    case 2:
        voice_state = D_001CCFD0;
        if (*(s16 *)(voice_state + 0x76) == 0) {
            if (*(s16 *)(voice_state + 0x9E) == 3 && *(s16 *)(voice_state + 0x98) < 0x1B58) {
                if (func_L01_004561B8(moby)) {
                    func_003A1798();
                }
            }
        }
        hero = D_001A4BE0;
        *(s16 *)(hero + 0x1DC) = 3;
        D_L17_001DEDB4.f4 = 1;
        func_L04_003E3978(moby);
        *(u128_t *)((u8 *)moby + 0x10) = *(u128_t *)(hero + 0x80);
        *(u128_t *)((u8 *)moby + 0xF0) = *(u128_t *)(hero + 0x90);
        if (*(u32 *)(hero + 0xC08) & 2) {
            func_L01_0050FB40(0, 0, 25.0f);
        }
        if (moby->sequence == 1) {
            func_L05_003DDB90(moby);
            if (moby->anim_flags & 2) {
                if (moby->target_sequence != 0) {
                    func_003C3A10(moby, 0, 0, 0);
                }
                moby->f31 = 0;
                moby->mode_flags = moby->mode_flags | 1;
                func_L01_004450F0((u8 *)moby, 3, -1);
            }
        }
        break;
    case 3:
        if (func_0038CB00((u8 *)pvars + 0x14) != 0) {
            func_L01_00451F60(0xAF7, -1, 0);
            D_00142CC0[0] = 1;
            D_00142D60[0] = 1;
            func_0039EF28();
            moby->f31 = 0;
            moby->mode_flags = moby->mode_flags | 1;
            D_L17_001DE9DC = 0;
            func_L01_004F50C8(D_001A4C60, D_001A4C60 + 0x10, 0, 0);
            func_L01_003EB5E0(0, 0);
            func_0039EC28(0, -1);
            pvars->timer = 0x32;
            func_L01_004450F0((u8 *)moby, 4, -1);
        }
        break;
    case 4:
        if (func_L01_004561B8(moby)) {
            func_L01_00451F60(0xAF7, 0x64, 0);
        }
        if (func_0038CB00((u8 *)pvars + 0x14)) {
            if (func_L01_0041A5B0(0x1627, 0x138)) {
                func_003C2880(moby);
            }
        }
        break;
    }
}
/* localdecomp:end func_L17_003BF000 */
