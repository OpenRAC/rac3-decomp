#include "common.h"

/* localdecomp:start func_L31_00344A08 */
typedef struct {
    u8 pad0[0x180];
    s16 x180[12];
    s32 x198;
    s32 x19C;
    s32 x1A0;
    u8 x1A4;
    u8 x1A5;
    u8 x1A6;
    u8 x1A7;
    u8 x1A8;
    u8 x1A9;
    u8 pad1AA[2];
    s32 x1AC;
    s32 x1B0;
} V_344A08;

extern s32 D_L31_001DF340;
extern u8 *D_L31_001DF79C;
extern f32 D_001A4C60[];
extern void func_L31_00344F00(void *);
extern void func_L01_004450F0(void *, s32, s32);
extern s32 func_L01_004561B8(u8 *);
extern void func_L01_00456230(void *, s32);
extern void func_003C2880(void *);
extern s32 func_L01_00456500(void *, s32);
extern s32 func_L01_00456250(void *);
extern s32 func_L31_00347CB8(s32, s32, s32, void *);
extern void *func_L31_00344FC8(void *);
extern void func_L31_00344C30(void *, void *, void *);
extern void func_L31_00345398(void *, void *, void *);

/* Update of a vid-comic spawner: while the hero is inside its trigger shape, spawns entries on a
   repeating schedule with per-entry delays. A timed spawner removes itself when its time is up,
   triggering a linked moby. */
void func_L31_00344A08(u8 *moby) {
    V_344A08 *vars = *(V_344A08 **)(moby + 0x68);
    u8 spawn_pos[16];
    void *entry;
    s32 delay;
    s32 i;

    switch (moby[0x20]) {
    case 0:
        func_L31_00344F00(moby);
        func_L01_004450F0(moby, 2, -1);
        break;
    case 1:
        if (func_L01_004561B8(moby) != 0) {
            vars->x1AC = D_L31_001DF340;
        }
        if (vars->x1A8 != 0 && vars->x1AC + vars->x1A0 < D_L31_001DF340) {
            if (vars->x1B0 != -1) {
                func_L01_00456230(D_L31_001DF79C + (vars->x1B0 << 8), 1);
            }
            func_003C2880(moby);
            break;
        }
        if (func_L01_00456500(D_001A4C60, vars->x19C) != 0 || vars->x1A8 != 0) {
            delay = 0;
            for (i = 0; i < vars->x1A5; i++) {
                delay += vars->x180[i];
                if (func_L31_00347CB8(vars->x1A0, vars->x1AC + delay, 5, &vars->x198) != 0) {
                    entry = func_L31_00344FC8(moby);
                    func_L31_00344C30(moby, entry, spawn_pos);
                    func_L31_00345398(moby, entry, spawn_pos);
                    vars->x198 = D_L31_001DF340;
                }
            }
        } else if (vars->x1A9 != 0) {
            vars->x1AC = D_L31_001DF340;
        }
        break;
    case 2:
        if (vars->x1A7 != 0 && func_L01_00456250(moby) == 0) {
            break;
        }
        if (vars->x1A8 != 0 && func_L01_00456500(D_001A4C60, vars->x19C) == 0) {
            break;
        }
        func_L01_004450F0(moby, 1, -1);
        break;
    }
}
/* localdecomp:end func_L31_00344A08 */

/* localdecomp:start func_L31_00344C30 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_00344C30;
typedef int Q_00344C30 __attribute__((mode(TI)));
typedef struct {
    u8 pad_00[3];
    u8 kind;
    s32 idx;
    u8 pad_08[0x28];
} E_00344C30;
typedef struct { E_00344C30 e[8]; } S_00344C30;
__asm__(".extern D_L31_001DCFB4, 4");
extern f32 D_L31_001DCFB4;
extern u8 *D_L31_001DF880;
extern u8 D_001A4BE0[];
extern V_00344C30 D_001A4C60_00344C30;
extern void func_L30_0034CDC0(f32 *, f32 *, f32 *, f32 *, f32);
extern void func_L30_0034CCD0(u8 *, f32 *, f32 *, f32 *, f32 *);
extern f32 func_003C4088(f32, f32, f32);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern f32 func_003824E0(f32, f32);
/* Writes the world position where spawner entry idx appears, by its kind: the left or right edge
   of the view (0, 1), the top or bottom edge (2, 3), or a random point in its cuboid (4). */
void func_L31_00344C30(void *moby, void *index, void *out) {
    u8 *spawner = moby;
    s32 idx = (s32)index;
    V_00344C30 *result = out;
    V_00344C30 point;
    V_00344C30 view;
    V_00344C30 box;
    S_00344C30 *vars;
    E_00344C30 *entry;
    s32 placed;
    s32 k;
    u8 *hero;

    vars = *(S_00344C30 **)(spawner + 0x68);
    placed = 0;
    func_L30_0034CDC0(&view.x, &view.y, &view.z, &view.w, D_L31_001DCFB4);
    entry = &vars->e[idx];
    if (entry->kind < 2) {
        point = D_001A4C60_00344C30;
        if (entry->kind == 0) {
            point.x = view.x;
        } else {
            point.x = view.y;
        }
        if (vars->e[idx].idx >= 0) {
            point.z = *(f32 *)(D_L31_001DF880 + vars->e[idx].idx * 128 + 0x38);
            *result = point;
            return;
        }
        hero = D_001A4BE0;
        for (k = 0; k < 4 && !placed; k++) {
            point.z = func_003C4088(*(f32 *)(hero + 0x88), view.w, (f32)k / 3.0f);
            point.z = func_003C3D30(&point, 0, 0, 0.5f);
            if (view.z < point.z && point.z < view.w) {
                placed = 1;
                *result = point;
            }
        }
        if (!placed) {
            *result = D_001A4C60_00344C30;
        }
    } else if ((u8)(entry->kind - 2) < 2) {
        *result = D_001A4C60_00344C30;
        if (entry->kind == 2) {
            result->z = view.w;
        } else {
            result->z = view.z;
        }
        if (vars->e[idx].idx >= 0) {
            func_L30_0034CCD0(D_L31_001DF880 + vars->e[idx].idx * 128, &box.x, &box.y, &box.z, &box.w);
            result->x = func_003824E0(box.x, box.y);
        } else {
            f32 lo = view.x;
            f32 hi = view.y;
            result->x = func_003C4088(lo, hi, func_003824E0(0.15f, 0.85f));
        }
    } else if (entry->kind == 4) {
        *(Q_00344C30 *)result = *(Q_00344C30 *)(D_L31_001DF880 + vars->e[idx].idx * 128 + 0x30);
        func_L30_0034CCD0(D_L31_001DF880 + vars->e[idx].idx * 128, &box.x, &box.y, &box.z, &box.w);
        result->x = func_003824E0(box.x, box.y);
        result->z = func_003824E0(box.z, box.w);
    }
}
/* localdecomp:end func_L31_00344C30 */
