#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003A4970 (src/levels/shared/L01_003A4970.c). */
#include "common.h"

typedef struct {
    void (*f0)(void *);
    void (*f4)(void *);
    u8 pad8[8];
    void (*f10)(u8 *);
} SaucerHandlerVtable;
typedef struct {
    u8 pad0[576];
    s32 f240;
    u8 pad244[284];
    s32 ids[10];
    u8 pad388[32];
    s32 f3A8;
} SaucerRemoveVars;
typedef struct {
    u8 pad0[104];
    SaucerRemoveVars *vars;
} TyhrranoidSaucerMoby;
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef int s128_3A7C18 __attribute__((mode(TI)));
typedef struct {
    u8 pad[0x30];
    u8 b30;
    u8 pad2[3];
    u16 h34;
    u8 pad3[0x98 - 0x36];
    int x98;
} S_3A9AC0m;
typedef struct {
    u8 pad[0xD0];
    u8 bD0;
    u8 pad2[0xDC - 0xD1];
    S_3A9AC0m *mDC;
} SaucerSoundSlot;

/* localdecomp:start func_L01_003A3228 */
#include "vu0.h"
typedef struct { u8 p[0x12]; s16 n; u8 p14[0xC]; s32 *list; u8 p24[0xC]; } SaucerCuboidGroup;
typedef struct { s32 count; u8 p4[0x1C]; SaucerCuboidGroup recs[1]; } SaucerCuboidGroupTable;
typedef struct { u8 b[0x30]; vu0_v4 pos; u8 b40[0x40]; } SaucerCuboid;
typedef union { u8 b[0x400]; s16 h[0x200]; u16 uh[0x200]; s32 i[0x100]; f32 f[0x100]; u8 *ptr[0x100]; } SaucerVarsView;
typedef struct { void (*f0)(u8 *, void *); } SaucerDropVtable;
extern u8 story_flags_us[];
extern u8 sound_slots_base_us[];
extern s32 level_current_us;
extern u8 zero_vector_us_l01[8];
extern SaucerCuboidGroupTable *shape_group_table_veldin_us;
extern u8 *moby_array_base_veldin_us;
extern u8 *level_cuboids_l01_us;
extern u8 *map_path_table_veldin_us[];
extern s32 tyhrranoid_saucer_height_ease_frames_us;
__asm__(".extern D_L01_001DE2F8, 4");
extern s32 tyhrranoid_saucer_common_update(u8 *);
extern void tyhrranoid_saucer_remove(TyhrranoidSaucerMoby *, s32);
extern void tyhrranoid_saucer_on_killed(void *);
extern void tyhrranoid_saucer_post_update(u8 *);
extern u8 *muzzle_flash_spawn(u8 *, Vec4 *, Vec4 *, f32);
extern u8 *tyhrranoid_saucer_shot_spawn(u8 *, s128_3A7C18 *, s128_3A7C18 *, int, f32);
extern s32 func_L01_0032FE90(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 func_00388398(s32 *);
extern s32 func_003883C8(s32 *);
extern f32 func_00388800(void *, void *);
extern void func_00388830(u8 *, Vec4 *, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389468(f32, f32);
extern void func_003BDA38(void *, s32, void *);
extern SaucerHandlerVtable *class_vtable_get_kind0(s32, s32);
extern f32 *func_0037E0B8(u8 *);
extern s32 func_0037E0F0(void *, s32, s32);
extern s32 func_0037E208(s32, s32);
extern f32 func_0037E250(f32, f32);
extern f32 func_0037E2A8(void);
extern void func_003BE4F0(void *, s32, s32, s32);
extern void moby_set_state(S_3A9AC0m *, int, int);
extern f32 func_003BE6A8(f32, f32, f32);
extern s32 moby_group_count(s32, s32, s32);
extern s32 moby_class_change(void *, s32, s32);
extern f32 func_003BE7F0(void *, s32, s32, f32);
extern void func_003BEC60(void *, void *, f32, f32, f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern s32 anim_frame_reached_us(void *, f32);
extern s32 enemy_knockback_update(void *, void *);
extern s32 moby_state_entered(void *);
extern s32 moby_substate_entered(u8 *);
extern s32 point_in_shape_group(void *, s32);
extern void walker_step_facing_point(void *, void *);
extern void walker_step(void *, void *, f32);
extern void walker_step_in_place_yaw(void *, f32);
extern s32 walker_turn_towards(void *, f32);
extern void walker_set_params(void *, f32, f32, f32, f32);
extern s32 walker_follow_path_by_index(void *, s32);
extern void walker_set_path(void *, void *, s32, s32);
extern void moby_sounds_stop(S_3A9AC0m *, int);
extern void func_0039FB08(s32);
extern s32 func_0039FE80(s32, s32, void *);

void tyhrranoid_saucer_update_us(u8 *m) {
    SaucerVarsView *pv = (SaucerVarsView *)(*(u8 * *)((u8 *)m + 0x68));
    s32 color;
    s32 st;
    s32 h;
    s32 flag;
    u8 *p;
    f32 *r;
    s32 *path;
    f32 d;
    f32 a;
    f32 rr;
    s32 id;
    s32 i;
    u8 *e;
    s32 k;
    vu0_v4 *dst;
    vu0_v4 *pos;
    SaucerDropVtable *t;
    SaucerSoundSlot *ee;
    s32 *ids;
    s32 j;
    u8 *o;

    if (tyhrranoid_saucer_common_update(m) != 0) {
        tyhrranoid_saucer_remove((TyhrranoidSaucerMoby *)m, 1);
        return;
    }
    if (story_flags_us[0x7C] != 0 && pv->i[0x3C4 / 4] == 0) {
        if (moby_class_change(m, 0x1F08, 0x18AD) != 0) {
            (*(s16 *)((u8 *)m + 0xAA)) = 0x18AD;
            pv->i[0x3C4 / 4] = 1;
        }
    } else if ((level_current_us == 0xD || level_current_us == 0x10 || level_current_us == 0x1D || level_current_us == 0xC || level_current_us == 0x45) && pv->i[0x3C4 / 4] == 0 && story_flags_us[0x7C] == 0) {
        pv->i[0x3C4 / 4] = 1;
        moby_class_change(m, 0x1EDA, 0x18AD);
        (*(s16 *)((u8 *)m + 0xAA)) = 0x18AD;
    }
    color = 1;
    if (pv->b[0x5F] != 0) color = 0x10001;
    if (pv->i[0x38C / 4] == -1 || (ee = (SaucerSoundSlot *)(sound_slots_base_us + pv->i[0x38C / 4] * 0x80), (u8 *)ee->mDC != m) || ee->bD0 == 0) {
        pv->i[0x38C / 4] = func_0039FE80(1, 4, m);
    }
    switch ((*(u8 *)((u8 *)m + 0x95))) {
    case 0:
        if (moby_substate_entered(m) != 0 && pv->h[0x2E6 / 2] == 0) {
            pv->h[0x2E6 / 2] = func_0037E208(0, 0x1E);
        }
        if (pv->i[0x344 / 4] != 0) {
            (*(s32 *)((u8 *)m + 0x98)) = 0;
            (*(u16 *)((u8 *)m + 0x34)) = ((*(u16 *)((u8 *)m + 0x34)) | 0x41) & 0xEFFF;
            moby_sounds_stop((S_3A9AC0m *)m, 1);
        }
        flag = 0;
        h = pv->i[0x39C / 4];
        if (h == -1) {
            flag = 1;
        } else {
            p = moby_array_base_veldin_us + h * 0x100;
            r = func_0037E0B8(p);
            if (p == 0 || (*(u8 *)((u8 *)p + 0x20)) == 0xFE || (*(u8 *)((u8 *)p + 0x20)) == 0xFD || (r != 0 && *r <= 0.0f)) {
                flag = 1;
            }
        }
        if (pv->i[0x3A4 / 4] != 0xFF && moby_group_count(pv->i[0x3A4 / 4], -1, 1) != 0) {
            flag = 0;
        }
        if (pv->h[0x234 / 2] == 1 && func_003883C8((s32 *)&pv->b[0x2E6]) != 0 && flag != 0) {
            if ((*(u8 *)((u8 *)m + 0x43)) != 2) func_003BE4F0(m, 2, 0, 10);
            moby_set_state((S_3A9AC0m *)m, 6, 3);
            if (pv->i[0x344 / 4] != 0) {
                moby_set_state((S_3A9AC0m *)m, 0xE, -1);
            } else if (pv->i[0x2FC / 4] != -1) {
                moby_set_state((S_3A9AC0m *)m, 8, -1);
            } else if (pv->i[0x348 / 4] != -1) {
                moby_set_state((S_3A9AC0m *)m, 9, -1);
            } else if (pv->i[0x34C / 4] != -1) {
                moby_set_state((S_3A9AC0m *)m, 9, -1);
            } else if (pv->i[0x314 / 4] != -1) {
                moby_set_state((S_3A9AC0m *)m, 0xA, -1);
            } else if (pv->i[0x3A0 / 4] != -1 && shape_group_table_veldin_us->recs[pv->i[0x3A0 / 4]].n != 0) {
                moby_set_state((S_3A9AC0m *)m, 0xB, -1);
            }
        } else if (pv->i[0x2E8 / 4] != 0 && pv->h[0x2E6 / 2] <= 0) {
            moby_set_state((S_3A9AC0m *)m, 4, 2);
            pv->i[0x2E8 / 4] = 0;
            if (pv->i[0x2E0 / 4] < 300) {
                pv->i[0x2E0 / 4] = func_0037E208(0x1E0, 0x258);
            }
        }
        break;
    case 1:
        if (pv->h[0x234 / 2] == 1) {
            if (pv->i[0x314 / 4] != -1) {
                moby_set_state((S_3A9AC0m *)m, 0xA, -1);
                if ((*(u8 *)((u8 *)m + 0x43)) != 2) func_003BE4F0(m, 2, 0, 10);
            } else if (pv->i[0x3A0 / 4] != -1 && shape_group_table_veldin_us->recs[pv->i[0x3A0 / 4]].n != 0) {
                if ((*(u8 *)((u8 *)m + 0x43)) != 2) func_003BE4F0(m, 2, 0, 10);
                moby_set_state((S_3A9AC0m *)m, 0xB, -1);
            } else {
                if ((*(u8 *)((u8 *)m + 0x43)) != 2) func_003BE4F0(m, 2, 0, 10);
                moby_set_state((S_3A9AC0m *)m, 6, 3);
            }
        }
        break;
    case 2:
        if (pv->h[0x234 / 2] == 1) {
            if ((*(u8 *)((u8 *)m + 0x43)) != 2) func_003BE4F0(m, 2, 0, 10);
            moby_set_state((S_3A9AC0m *)m, 6, 3);
        } else if (pv->i[0x2E0 / 4] == 0) {
            moby_set_state((S_3A9AC0m *)m, 1, 0);
        }
        break;
    case 3:
        if (pv->h[0x234 / 2] != 1 && moby_substate_entered(m) == 0 && (*(u8 *)((u8 *)m + 0x20)) != 8) {
            moby_set_state((S_3A9AC0m *)m, 5, 2);
            if ((*(u8 *)((u8 *)m + 0x43)) != 0) func_003BE4F0(m, 0, 0, 10);
            pv->i[0x2E0 / 4] = func_0037E208(0x244, 0x258);
        }
        break;
    case 4:
        k = enemy_knockback_update(m, &pv->b[0x160]);
        if ((k & 1) || pv->f[0x30 / 4] <= 0.0f) {
            h = pv->i[0x38C / 4];
            if (h != -1) {
                SaucerSoundSlot *e4 = (SaucerSoundSlot *)(sound_slots_base_us + h * 128);
                if ((u8 *)e4->mDC == m && e4->bD0 != 0) {
                    func_0039FB08(h);
                }
            }
            pv->i[0x38C / 4] = -1;
            func_0039FE80(2, 0, m);
            tyhrranoid_saucer_on_killed(m);
            func_L01_0032FE90(m + 0x10, 0, 0x19, 0x14, 0x14, 0x14, 0x14, 0, 1.25f, 0.0f, 0.0f, 2.0f,
                0, 1, 0, 0, 0, 1, 0x01010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            tyhrranoid_saucer_remove((TyhrranoidSaucerMoby *)m, 1);
            return;
        }
        if (k & 2) {
            if (pv->h[0x234 / 2] == 1) {
                if (pv->i[0x314 / 4] == -1) {
                    if ((*(u8 *)((u8 *)m + 0x43)) != 2) func_003BE4F0(m, 2, 0, 10);
                    moby_set_state((S_3A9AC0m *)m, 6, 3);
                } else if (pv->i[0x3A0 / 4] != -1 && shape_group_table_veldin_us->recs[pv->i[0x3A0 / 4]].n != 0) {
                    if ((*(u8 *)((u8 *)m + 0x43)) != 2) func_003BE4F0(m, 2, 0, 10);
                    moby_set_state((S_3A9AC0m *)m, 0xB, -1);
                } else {
                    moby_set_state((S_3A9AC0m *)m, 0xA, -1);
                    if ((*(u8 *)((u8 *)m + 0x43)) != 2) func_003BE4F0(m, 2, 0, 10);
                }
            } else {
                if ((*(u8 *)((u8 *)m + 0x43)) != 0) func_003BE4F0(m, 0, 0, 10);
                moby_set_state((S_3A9AC0m *)m, 4, 2);
                pv->i[0x2E0 / 4] = func_0037E208(0x244, 0x258);
            }
        }
        break;
    }
    switch ((*(u8 *)((u8 *)m + 0x20))) {
    case 1:
        walker_step_in_place_yaw(m, (*(f32 *)((u8 *)m + 0xF8)));
        k = (*(u8 *)((u8 *)m + 0x60));
        k &= 2;
        if (k && (pv->i[0x310 / 4] == 0 || pv->i[0x300 / 4] != -1)) {
            moby_set_state((S_3A9AC0m *)m, 2, -1);
            if ((*(u8 *)((u8 *)m + 0x43)) != 0) func_003BE4F0(m, 0, 0, 10);
            if (pv->i[0x300 / 4] != -1) {
                path = (s32 *)map_path_table_veldin_us[pv->i[0x300 / 4]];
                d = func_00388800(m + 0x10, (u8 *)path + 0x10);
                if (func_00388800(m + 0x10, (u8 *)path + *path * 0x10) < d) {
                    walker_set_path(m, path, 0, *path - 1);
                } else {
                    walker_set_path(m, path, *path - 1, 0);
                }
                moby_set_state((S_3A9AC0m *)m, 3, -1);
            }
        }
        break;
    case 3:
        if (moby_state_entered(m) != 0) {
            pv->i[0xA8 / 4] |= 0x400;
            walker_set_params(m, 0.00166666671f, 0.0666666701f, 0.00698131742f, 0.209439531f);
        }
        if (walker_follow_path_by_index(m, pv->i[0x300 / 4]) != 0) {
            if ((*(u8 *)((u8 *)m + 0x43)) != 1) func_003BE4F0(m, 1, 0, 15);
            moby_set_state((S_3A9AC0m *)m, 1, -1);
        }
        break;
    case 2:
        k = moby_state_entered(m);
        dst = (vu0_v4 *)(&pv->b[0x330]);
        if (k != 0) {
            a = func_0037E2A8();
            rr = func_0037E250(9.0f, 11.0f);
            qzero(&pv->b[0x330]);
            pv->f[0x330 / 4] = func_00388960(a) * rr;
            pv->f[0x334 / 4] = func_00388978(a) * rr;
            vec_add_ab(&pv->b[0x330], &pv->b[0x330], &pv->b[0x320]);
            if (pv->i[0x304 / 4] != -1 && point_in_shape_group(dst, pv->i[0x304 / 4]) == 0) {
                *(vu0_q *)(&pv->b[0x330]) = *(vu0_q *)(&pv->b[0x320]);
            }
            pv->i[0x30C / 4] = func_0037E208(0x2BC, 0x33E);
            walker_set_params(m, 0.000833333354f, 0.0666666701f, 0.00698131742f, 0.209439531f);
        }
        walker_step(m, dst, (*(f32 *)((u8 *)m + 0xF8)));
        angle_approach(m + 0xF8, func_00388A28(pv->f[0x330 / 4] - (*(f32 *)((u8 *)m + 0x10)), pv->f[0x334 / 4] - (*(f32 *)((u8 *)m + 0x14))),
            &pv->b[0x308], 0.00174532935f, 0.000872664677f, 0.0290888231f, 0);
        if (pv->f[0x398 / 4] >= 0.0f) {
            func_003BEC60(m + 0x18, &pv->b[0x308], func_003BE7F0(m + 0x10, 0, 0, 0.5f) + pv->f[0x398 / 4],
                0.00698131742f, 0.00698131742f, 0.209439531f);
        }
        if (func_00388800(m + 0x10, dst) < 0.75f) {
            a = func_0037E2A8();
            rr = func_0037E250(9.0f, 11.0f);
            qzero(&pv->b[0x330]);
            pv->f[0x330 / 4] = func_00388960(a) * rr;
            pv->f[0x334 / 4] = func_00388978(a) * rr;
            vec_add_ab(&pv->b[0x330], &pv->b[0x330], &pv->b[0x320]);
            if (pv->i[0x304 / 4] != -1 && point_in_shape_group(dst, pv->i[0x304 / 4]) == 0) {
                *(vu0_q *)(&pv->b[0x330]) = *(vu0_q *)(&pv->b[0x320]);
            }
        }
        if (func_00388398((s32 *)&pv->b[0x30C]) != 0) {
            if ((*(u8 *)((u8 *)m + 0x43)) != 1) func_003BE4F0(m, 1, 0, 15);
            moby_set_state((S_3A9AC0m *)m, 1, -1);
        }
        break;
    case 5:
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, 0.00166666671f, 0.13333334f, 0.00698131742f, 0.209439531f);
        }
        walker_step_facing_point(m, &pv->b[0x320]);
        if (func_00388800(m + 0x10, &pv->b[0x320]) < 0.75f) {
            moby_set_state((S_3A9AC0m *)m, 1, -1);
            if ((*(u8 *)((u8 *)m + 0x43)) != 1) func_003BE4F0(m, 1, 0, 10);
        }
        break;
    case 8:
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, 0.00499999989f, pv->f[0x390 / 4] * 0.0166666675f, 0.00698131742f, 0.209439531f);
            path = (s32 *)map_path_table_veldin_us[pv->i[0x2FC / 4]];
            d = func_00388800(m + 0x10, (u8 *)path + 0x10);
            if (func_00388800(m + 0x10, (u8 *)path + *path * 0x10) < d) {
                walker_set_path(m, path, 0, 0);
            } else {
                walker_set_path(m, path, *path - 1, 0);
            }
            pv->i[0xA8 / 4] |= 0x400;
        }
        if (walker_follow_path_by_index(m, pv->i[0x2FC / 4]) != 0 || func_00388800(m + 0x10, &pv->b[0x220]) < 5.0f) {
            moby_set_state((S_3A9AC0m *)m, 6, -1);
            if (pv->i[0x300 / 4] != -1) moby_set_state((S_3A9AC0m *)m, 3, 1);
            if (pv->i[0x314 / 4] != -1) {
                moby_set_state((S_3A9AC0m *)m, 0xA, -1);
            } else if (pv->i[0x3A0 / 4] != -1 && shape_group_table_veldin_us->recs[pv->i[0x3A0 / 4]].n != 0) {
                if ((*(u8 *)((u8 *)m + 0x43)) != 2) func_003BE4F0(m, 2, 0, 10);
                moby_set_state((S_3A9AC0m *)m, 0xB, -1);
            }
            pv->i[0xA8 / 4] &= ~0x400;
        }
        break;
    case 11:
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, 0.00166666671f, 0.13333334f, 0.00775701925f, 0.261799395f);
            *(vu0_q *)(&pv->b[0x3B0]) = *(vu0_q *)(level_cuboids_l01_us + (shape_group_table_veldin_us->recs[pv->i[0x3A0 / 4]].list[0] << 7) + 0x30);
            for (i = 0; i < shape_group_table_veldin_us->recs[pv->i[0x3A0 / 4]].n; i++) {
                e = level_cuboids_l01_us + shape_group_table_veldin_us->recs[pv->i[0x3A0 / 4]].list[i] * 0x80;
                d = func_00388800(e + 0x30, &pv->b[0x220]);
                if ((func_00388800(&pv->b[0x3B0], &pv->b[0x220]) < d || func_00388800(m + 0x10, &pv->b[0x3B0]) < 2.0f)
                    && 2.0f < func_00388800(m + 0x10, e + 0x30)) {
                    *(vu0_q *)(&pv->b[0x3B0]) = *(vu0_q *)(e + 0x30);
                }
            }
        }
        if (pv->f[0x398 / 4] >= 0.0f) {
            func_003BEC60(m + 0x18, &pv->b[0x308], func_003BE7F0(m + 0x10, 0, 0, 0.5f) + pv->f[0x398 / 4],
                0.00698131742f, 0.00698131742f, 0.209439531f);
        }
        if (func_00388800(m + 0x10, &pv->b[0x3B0]) < 1.0f) {
            walker_turn_towards(m, func_00388A28(pv->f[0x220 / 4] - (*(f32 *)((u8 *)m + 0x10)), pv->f[0x224 / 4] - (*(f32 *)((u8 *)m + 0x14))));
            if (func_00389468((*(f32 *)((u8 *)m + 0xF8)), func_00388A28(pv->f[0x220 / 4] - (*(f32 *)((u8 *)m + 0x10)), pv->f[0x224 / 4] - (*(f32 *)((u8 *)m + 0x14)))) < 0.279252678f) {
                moby_set_state((S_3A9AC0m *)m, 0xC, -1);
                if ((*(u8 *)((u8 *)m + 0x43)) != 3) func_003BE4F0(m, 3, 0, 10);
            }
        } else {
            walker_step_facing_point(m, &pv->b[0x3B0]);
        }
        break;
    case 9:
        id = pv->i[0x348 / 4];
        if (id == -1) id = pv->i[0x34C / 4];
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, 0.00499999989f, 0.13333334f, 0.00698131742f, 0.209439531f);
            path = (s32 *)map_path_table_veldin_us[id];
            d = func_00388800(m + 0x10, (u8 *)path + 0x10);
            if (func_00388800(m + 0x10, (u8 *)path + *path * 0x10) < d) {
                walker_set_path(m, path, 0, 0);
            } else {
                walker_set_path(m, path, *path - 1, 0);
            }
            pv->i[0xA8 / 4] |= 0x400;
        }
        if (walker_follow_path_by_index(m, id) != 0) {
            moby_set_state((S_3A9AC0m *)m, 6, -1);
            if (pv->i[0x300 / 4] != -1) moby_set_state((S_3A9AC0m *)m, 3, 1);
            if (pv->i[0x314 / 4] != -1) {
                moby_set_state((S_3A9AC0m *)m, 0xA, -1);
            } else if (pv->i[0x3A0 / 4] != -1 && shape_group_table_veldin_us->recs[pv->i[0x3A0 / 4]].n != 0) {
                if ((*(u8 *)((u8 *)m + 0x43)) != 2) func_003BE4F0(m, 2, 0, 10);
                moby_set_state((S_3A9AC0m *)m, 0xB, -1);
            }
            pv->i[0xA8 / 4] &= ~0x400;
        }
        if (pv->i[0x358 / 4] != -1 && func_00388398((s32 *)&pv->b[0x358]) != 0) {
            j = pv->i[0x348 / 4];
            if (j == -1) {
                k = pv->i[0x388 / 4];
                if (k < 10) {
                    ids = (s32 *)&pv->b[0x360];
                    if (*(s32 *)((u8 *)ids + (k << 2)) != j) {
                        Vec4 at;
                        Vec4 tmp;
                        t = (SaucerDropVtable *)class_vtable_get_kind0(0x16BD, 4);
                        o = moby_array_base_veldin_us + *(s32 *)((u8 *)ids + (pv->i[0x388 / 4] << 2)) * 0x100;
                        tmp.q = 0;
                        tmp.f[0] = (*(f32 *)((u8 *)m + 0x10));
                        tmp.f[1] = (*(f32 *)((u8 *)m + 0x14));
                        tmp.f[2] = (*(f32 *)((u8 *)m + 0x18));
                        tmp.f[3] = (*(f32 *)((u8 *)m + 0x1C));
                        at = tmp;
                        t->f0(o, &at);
                        *(s32 *)((u8 *)ids + (pv->i[0x388 / 4] << 2)) = j;
                    }
                    pv->i[0x388 / 4]++;
                }
            }
            pv->i[0x358 / 4] = pv->i[0x35C / 4];
        } else if (pv->i[0x350 / 4] != -1 && func_0037E0F0(m + 0x10, pv->i[0x350 / 4], 0) != 0) {
            pv->i[0x358 / 4] = pv->i[0x35C / 4];
        } else if (pv->i[0x354 / 4] != -1 && func_0037E0F0(m + 0x10, pv->i[0x354 / 4], 0) != 0) {
            pv->i[0x358 / 4] = -1;
        }
        break;
    case 10: {
        SaucerCuboid rec;
        f32 z;
        rec = *(SaucerCuboid *)(level_cuboids_l01_us + pv->i[0x314 / 4] * 0x80);
        if (func_00388800(m + 0x10, &rec.pos) < 0.5f) {
            walker_turn_towards(m, func_00388A28(pv->f[0x220 / 4] - (*(f32 *)((u8 *)m + 0x10)), pv->f[0x224 / 4] - (*(f32 *)((u8 *)m + 0x14))));
            if (func_00389468((*(f32 *)((u8 *)m + 0xF8)), func_00388A28(pv->f[0x220 / 4] - (*(f32 *)((u8 *)m + 0x10)), pv->f[0x224 / 4] - (*(f32 *)((u8 *)m + 0x14)))) < 0.314159274f) {
                moby_set_state((S_3A9AC0m *)m, 0xC, -1);
                if ((*(u8 *)((u8 *)m + 0x43)) != 3) func_003BE4F0(m, 3, 0, 10);
            }
        } else {
            walker_step_facing_point(m, &rec.pos);
            if (pv->f[0x398 / 4] >= 0.0f) {
                func_003BEC60(m + 0x18, &pv->b[0x308], func_003BE7F0(m + 0x10, 0, 0, 0.5f) + pv->f[0x398 / 4], 0.00698131742f, 0.00698131742f, 0.209439531f);
            } else {
                func_003BEC60(m + 0x18, &pv->b[0x308], rec.pos.z, 0.00698131742f, 0.00698131742f, 0.209439531f);
            }
        }
        break;
    }
    case 6:
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, 0.00166666671f, 0.13333334f, 0.00698131742f, 0.209439531f);
        }
        walker_step_facing_point(m, &pv->b[0x220]);
        if (pv->f[0x398 / 4] >= 0.0f) {
            func_003BEC60(m + 0x18, &pv->b[0x308], func_003BE7F0(m + 0x10, 0, 0, 0.5f) + pv->f[0x398 / 4],
                0.00698131742f, 0.00698131742f, 0.209439531f);
        }
        if (func_00388800(m + 0x10, &pv->b[0x220]) < 12.0f) {
            moby_set_state((S_3A9AC0m *)m, 0xC, -1);
            if ((*(u8 *)((u8 *)m + 0x43)) != 3) func_003BE4F0(m, 3, 0, 10);
        }
        break;
    case 7:
        if (moby_state_entered(m) != 0) {
            walker_set_params(m, 0.00166666671f, 0.13333334f, 0.00698131742f, 0.209439531f);
        }
        walker_step_facing_point(m, &pv->b[0x220]);
        if (func_00388800(m + 0x10, &pv->b[0x220]) < 8.0f) {
            moby_set_state((S_3A9AC0m *)m, 0xC, -1);
            if ((*(u8 *)((u8 *)m + 0x43)) != 3) func_003BE4F0(m, 3, 0, 10);
        }
        break;
    case 12:
        if (moby_state_entered(m) != 0) {
            pv->i[0x394 / 4] = 4;
        }
        if (pv->i[0x314 / 4] != -1) {
            SaucerCuboid rec2;
            rec2 = *(SaucerCuboid *)(level_cuboids_l01_us + pv->i[0x314 / 4] * 0x80);
            func_003BEC60(m + 0x18, &pv->b[0x308], rec2.pos.z, 0.00698131742f, 0.00698131742f, 0.209439531f);
        }
        walker_turn_towards(m, func_00388A28(pv->f[0x220 / 4] - (*(f32 *)((u8 *)m + 0x10)), pv->f[0x224 / 4] - (*(f32 *)((u8 *)m + 0x14))));
        if (anim_frame_reached_us(m, 0.0f) != 0 && (*(u8 *)((u8 *)m + 0x42)) == 3) {
            vu0_v4 at2;
            vu0_v4 dir;
            if (!(pv->i[0x394 / 4] & 1)) {
                func_003BDA38(m, 1, &at2);
                vec_sub_ba(&dir, &pv->b[0x220], &at2);
                func_00388830((u8 *)&dir, (Vec4 *)&dir, 0.25f);
                muzzle_flash_spawn(m, (Vec4 *)&at2, (Vec4 *)zero_vector_us_l01, 1.0f);
                tyhrranoid_saucer_shot_spawn(m, (s128_3A7C18 *)&dir, (s128_3A7C18 *)&at2, color, pv->b[0x44]);
            } else {
                func_003BDA38(m, 0, &at2);
                vec_sub_ba(&dir, &pv->b[0x220], &at2);
                func_00388830((u8 *)&dir, (Vec4 *)&dir, 0.25f);
                muzzle_flash_spawn(m, (Vec4 *)&at2, (Vec4 *)zero_vector_us_l01, 1.0f);
                tyhrranoid_saucer_shot_spawn(m, (s128_3A7C18 *)&dir, (s128_3A7C18 *)&at2, color, pv->b[0x44]);
            }
            pv->i[0x394 / 4]--;
        }
        if (((*(u8 *)((u8 *)m + 0x60)) & 2) && pv->i[0x394 / 4] == 0 && pv->i[0x314 / 4] == -1) {
            pv->h[0x2E6 / 2] = func_0037E208(0x2D, 0x4B);
            if ((*(u8 *)((u8 *)m + 0x43)) != 2) func_003BE4F0(m, 2, 0, 3);
            moby_set_state((S_3A9AC0m *)m, 0xD, -1);
        }
        break;
    case 13:
        if (moby_state_entered(m) != 0) {
            pv->h[0x2E6 / 2] = func_0037E208(0x2D, 0x4B);
        }
        if (func_003883C8((s32 *)&pv->b[0x2E6]) != 0) {
            if ((*(u8 *)((u8 *)m + 0x43)) != 0) func_003BE4F0(m, 0, 0, 5);
            moby_set_state((S_3A9AC0m *)m, 6, -1);
            if (pv->i[0x3A0 / 4] != -1 && shape_group_table_veldin_us->recs[pv->i[0x3A0 / 4]].n != 0) {
                moby_set_state((S_3A9AC0m *)m, 0xB, -1);
            }
        }
        break;
    case 14:
        if (moby_state_entered(m) != 0) {
            u16 n = tyhrranoid_saucer_height_ease_frames_us;
            o = (*(u8 * *)((u8 *)m + 0x24));
            (*(u16 *)((u8 *)m + 0x34)) &= 0xFFBE;
            (*(u16 *)((u8 *)m + 0x34)) |= (*(u16 *)((u8 *)o + 0x44)) & 0x1000;
            (*(s32 *)((u8 *)m + 0x98)) = (*(s32 *)((u8 *)o + 0x10));
            pv->h[0x2E4 / 2] = n;
        }
        if (pv->h[0x2E4 / 2] == 0) {
            pv->i[0x344 / 4] = 0;
            moby_set_state((S_3A9AC0m *)m, 6, -1);
            if (pv->i[0x34C / 4] != -1) moby_set_state((S_3A9AC0m *)m, 9, -1);
        } else {
            (*(f32 *)((u8 *)m + 0x18)) = func_003BE6A8(pv->f[0x328 / 4] + 10.0f, pv->f[0x328 / 4], (f32)pv->h[0x2E4 / 2] / (f32)tyhrranoid_saucer_height_ease_frames_us);
        }
        break;
    }
    tyhrranoid_saucer_post_update(m);
}
/* localdecomp:end func_L01_003A3228 */
