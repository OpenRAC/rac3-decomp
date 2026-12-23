#include "common.h"

/* declared by functions of L39_00550638.c, which this file was cut from */
typedef int u128_t __attribute__((mode(TI)));
extern s32 *D_001D5A10_sda;
extern f32 func_L01_0040E548(void *, void *);

/* localdecomp:start func_L39_00550700 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad22[2];
    f32 f24;
    u8 pad28[0x80 - 0x28];
} E_00550700;

typedef struct {
    u8 pad0[0x1A14];
    u8 b1A14;
} G_00550700;

typedef struct {
    u128_t v0;
    u128_t v10;
    u128_t v20;
    s16 h30;
    s16 h32;
    f32 f34;
    u8 b38;
    u8 b39;
    u8 b3A;
    u8 pad3B;
    G_00550700 *g;
    s16 h40;
    s16 h42;
    f32 f44;
    u8 pad48[4];
    s32 w4C;
    f32 f50;
} P_00550700;

typedef struct {
    u8 pad0[0x10];
    u128_t pos;
    u8 b20;
    u8 pad21[0x30 - 0x21];
    u8 b30;
    u8 b31;
    s16 h32;
    u16 h34;
    u8 pad36[0x68 - 0x36];
    P_00550700 *p;
    u8 pad6C[0x90 - 0x6C];
    s32 w90;
    u8 pad94[4];
    s32 w98;
} O_00550700;

extern E_00550700 D_L39_0049C890[];
extern s32 D_L39_0024B150 __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B150, 4");
extern u8 *func_003C24B0(s32, s32);
extern f32 func_L01_0040E548(void *, void *);
extern s32 func_L39_00648AE0(u8 *, s32);
extern void func_L39_005F2FF8(void *, s32);
extern void func_L39_005BC330(void *, void *, s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_00347640(void *, void *);
extern void func_L39_00551F68(void *);
extern s32 func_L39_00550D48(void *, void *);
extern void func_0038CDF8(void *, void *, void *, f32);
extern void func_L39_005516B0(void *, void *);
extern void func_L39_005515E8(void *);

/* Spawns a shot (class 0x1097, probably the sniper rifle's) at a start point with a velocity,
   for a hero and an optional locked target, with an optional end point it may not pass. Takes
   one of ten trail slots, and for a remote hero or mode 1 also advances and collides the first
   step at once. Returns the moby or 0. */
O_00550700 *func_L39_00550700(u128_t *start, u128_t *velocity, G_00550700 *hero, s32 target, s32 mode, s32 deals_damage, u128_t *end_point) {
    O_00550700 *moby;
    P_00550700 *shot;
    E_00550700 *weapon;
    s32 steps;
    s32 lifetime;
    s32 i;
    u128_t *start_copy;
    vu0_v4 up;
    vu0_v4 previous_pos;
    vu0_v4 trail_point;

    moby = (O_00550700 *)func_003C24B0(0x1097, 0x60);
    if (moby != 0) {
        shot = moby->p;
        start_copy = &shot->v10;
        shot->g = hero;
        moby->b30 = 0xFF;
        moby->h32 = 0xFF;
        moby->b31 = 1;
        moby->pos = *start;
        moby->b20 = 0;
        shot->v0 = *velocity;
        *start_copy = *start;
        if (end_point != 0) {
            shot->h40 = 1;
            shot->v20 = *end_point;
            shot->f50 = func_L01_0040E548(start_copy, &shot->v20);
        }
        if (func_L39_00648AE0((u8 *)hero, 3)) {
            E_00550700 *tbl = D_L39_0049C890;
            weapon = &tbl[tbl[3].b21];
        } else {
            E_00550700 *tbl = D_L39_0049C890;
            weapon = &tbl[3];
        }
        /* Ticks needed to travel 190 units at the weapon's speed. */
        lifetime = 190.0f / (weapon->f24 * 0.0200000014156103134155273437f) + 0.5f;
        shot->h32 = 0x21;
        shot->f34 = 0.030303031f;
        shot->b39 = deals_damage;
        shot->w4C = target;
        shot->h30 = 0;
        shot->b38 = mode;
        shot->h42 = lifetime;
        shot->f44 = 1.0f / shot->h42;
        moby->w90 = *(s32 *)hero;
        moby->h34 = (moby->h34 | 0x41) & ~0x1000;
        moby->w98 = 0;
        func_L39_005F2FF8(moby, 1);
        func_L39_005BC330(&moby->pos, &up, 1);
        func_0038CE20(&up, &up, -1.0f);
        func_L01_00347640(moby, &up);
        if ((u32)D_L39_0024B150 >= 10)
            D_L39_0024B150 = 0;
        shot->b3A = D_L39_0024B150;
        steps = 10;
        D_L39_0024B150 = (D_L39_0024B150 + 1) % steps;
        func_L39_00551F68(moby);
        if (mode == 1 || (hero != 0 && hero->b1A14 == 0)) {
            previous_pos = *(vu0_v4 *)start;
            vec_add_ab(&moby->pos, start, velocity);
            if (func_L39_00550D48(moby, &previous_pos))
                moby->b20 = 2;
            if (shot->b38 != 1 && *D_001D5A10_sda == 1) {
                for (i = 0; i < 10; i++) {
                    func_0038CDF8(&trail_point, &previous_pos, &moby->pos, (f32)i / steps);
                    func_L39_005516B0(moby, &trail_point);
                }
            }
            func_L39_005515E8(moby);
        }
    }
    return moby;
}
/* localdecomp:end func_L39_00550700 */

/* localdecomp:start func_L39_00550A28 */
#include "vu0.h"

__asm__(".extern D_L39_00241120, 16");
extern s32 *D_L39_00241120;
extern void func_L39_005514A0(void *, s32);
extern void func_L39_005515E8(void *);
extern s32 func_L39_00550D48(void *, void *);
extern void func_0038CDF8(void *, void *, void *, f32);
extern void func_L39_005516B0(void *, void *);
extern s32 func_0038CB00(void *);

/* from rac2-decomp's func_L00_003F4EC8 */
/* Update of the shot: moves it by its velocity, collides the step, lays ten trail points along
   it and ends it on a hit, when its timer runs out or at the world's edges. Once ended (state 2)
   it reports a miss if a local hero's damaging shot has sent nothing, and keeps the trail going
   until it fades. */
void func_L39_00550A28(u8 *moby) {
    vu0_v4 previous_pos;
    vu0_v4 trail_point;
    u8 *shot;
    s32 i;

    shot = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 2) {
        u8 *hero = *(u8 **)(shot + 0x3C);
        if (hero != 0 && hero[0x1A14] != 0 && shot[0x39] != 0 && shot[0x3B] == 0) {
            func_L39_005514A0(moby, 0);
        }
        func_L39_005515E8(moby);
        return;
    }
    previous_pos = *(vu0_v4 *)(moby + 0x10);
    vec_add_ab(moby + 0x10, moby + 0x10, shot);
    if (*(f32 *)(moby + 0x10) < 2.0f || 1021.0f < *(f32 *)(moby + 0x10)
        || *(f32 *)(moby + 0x14) < 2.0f || 1021.0f < *(f32 *)(moby + 0x14)
        || *(f32 *)(moby + 0x18) < 2.0f || 1021.0f < *(f32 *)(moby + 0x18)) {
        if (*(f32 *)(moby + 0x10) < 5.0f) *(f32 *)(moby + 0x10) = 5.0f;
        if (*(f32 *)(moby + 0x14) < 5.0f) *(f32 *)(moby + 0x14) = 5.0f;
        if (*(f32 *)(moby + 0x18) < 5.0f) *(f32 *)(moby + 0x18) = 5.0f;
        {
            f32 max_coord = 1016.0f;
            if (*(f32 *)(moby + 0x10) > max_coord) *(f32 *)(moby + 0x10) = max_coord;
            if (*(f32 *)(moby + 0x14) > max_coord) *(f32 *)(moby + 0x14) = max_coord;
            if (*(f32 *)(moby + 0x18) > max_coord) *(f32 *)(moby + 0x18) = max_coord;
        }
        moby[0x20] = 2;
        return;
    }
    if (moby[0x20] == 0) {
        moby[0x20] = 1;
    }
    if (func_L39_00550D48(moby, &previous_pos) != 0) {
        moby[0x20] = 2;
    }
    if (shot[0x38] != 1 && *D_L39_00241120 == 1) {
        for (i = 0; i < 10; i++) {
            func_0038CDF8(&trail_point, &previous_pos, moby + 0x10, (f32)i / 10.0f);
            func_L39_005516B0(moby, &trail_point);
        }
    }
    func_L39_005515E8(moby);
    if (func_0038CB00(shot + 0x42) != 0) {
        moby[0x20] = 2;
    }
}
/* localdecomp:end func_L39_00550A28 */
