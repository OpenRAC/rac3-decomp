#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/level_02.h"
#include "names/levels/level_14.h"
#include "names/levels/qualified.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001d67b4.h"
#include "names/levels/single/d_l01_001d67c0.h"
#include "names/levels/single/d_l01_001d7c50.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001dfc4c.h"
#include "names/levels/single/d_l01_001dfe80.h"
#include "names/levels/single/d_l01_001e29c0.h"
#include "names/levels/single/d_l01_001e29e0.h"
#include "names/levels/single/d_l01_001eaa00.h"
#include "names/levels/single/d_l01_001eaa18.h"
#include "names/levels/single/d_l01_0021f6c0.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/levels/single/d_l01_00236b90.h"
#include "names/levels/single/d_l01_00237800.h"
#include "names/variants/levels/shared/enemies/tyhrranoid_saucer_update.h"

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
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
    s32 xC;
    u8 p10[0x30];
    s32 x40;
    s32 x44;
    s32 x48;
    s32 x4C;
    u8 p50[0x18];
    s32 x68;
    s32 x6C;
    u8 p70[0x64];
    s32 xD4;
} MobyMoverVars;
typedef struct {
    u8 p0[0xB2];
    u16 xB2;
} MobyMoverMoby;
typedef struct {
    u8 p0[0x464];
    u8 x464[1];
} MoverSavedRecordView;
typedef struct {
    u8 pad0[150];
    u16 timer;
} MuzzleFlashMoby;
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef int s128_3A7C18 __attribute__((mode(TI)));
typedef struct {
    s128_3A7C18 q0;
    u8 *parent;
    f32 f14;
    int f18;
    f32 f1C;
    f32 f20;
} SaucerShotVars;
typedef int u128_003A9A80 __attribute__((mode(TI)));
typedef struct {
    u8 pad[0x64];
    u8 *w64;
} CarrierRiderVars;
typedef struct {
    u8 pad[0x30];
    u8 b30;
    u8 pad2[3];
    u16 h34;
    u8 pad3[0x98 - 0x36];
    int x98;
} S_3A9AC0m;
typedef struct {
    int x0;
    int x4;
    u8 pad[0x10];
} S_3A9AC0a;
typedef struct {
    int x0;
    int x4;
    u8 pad[0x28];
} S_3A9AC0b;
typedef struct {
    u8 pad[0x24];
    int n;
    S_3A9AC0b *p;
    u8 pad2[4];
} S_3A9AC0c;
typedef struct {
    u8 pad[8];
    int n8;
    S_3A9AC0a *pC;
    u8 pad2[0x34 - 0x10];
    int n34;
    S_3A9AC0c *p38;
} CarrierRiderJointConfig;
typedef struct {
    u8 pad[0xD0];
    u8 bD0;
    u8 pad2[0xDC - 0xD1];
    S_3A9AC0m *mDC;
} SaucerSoundSlot;
typedef struct {
    u8 pad[0x64];
    S_3A9AC0m *m;
    CarrierRiderJointConfig *d;
    u8 pad2[0xBA0 - 0x6C];
    u8 xBA0[0xC48 - 0xBA0];
    int xC48;
    u8 pad3[0xD1C - 0xC4C];
    int xD1C;
} S_3A9AC0o;
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4_003AB448;

typedef struct {
    u8 pad0[0x60];
    s32 group;
} CarrierGroupVars;

/* localdecomp:start func_L01_003A4970 */
#include "vu0.h"
#define MU8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define MS16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define MU16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define MS32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define MF32(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define MPTR(p, o) (*(u8 **)((u8 *)(p) + (o)))
typedef struct { u8 p[0x12]; s16 n; u8 p14[0xC]; s32 *list; u8 p24[0xC]; } SaucerCuboidGroup;
typedef struct { s32 count; u8 p4[0x1C]; SaucerCuboidGroup recs[1]; } SaucerCuboidGroupTable;
typedef struct { u8 b[0x30]; vu0_v4 pos; u8 b40[0x40]; } SaucerCuboid;
typedef union { u8 b[0x400]; s16 h[0x200]; u16 uh[0x200]; s32 i[0x100]; f32 f[0x100]; u8 *ptr[0x100]; } SaucerVarsView;
typedef struct { void (*f0)(u8 *, void *); } SaucerDropVtable;
extern u8 story_flags[];
extern u8 sound_slots_base[];
extern s32 level_current;
extern u8 zero_vector[8];
extern SaucerCuboidGroupTable *shape_group_table;
extern u8 *moby_array_veldin;
extern u8 *level_cuboids_l01;
extern u8 *map_path_table[];
extern s32 tyhrranoid_saucer_height_ease_frames;
__asm__(".extern D_L01_001DE2B8, 4");
extern s32 tyhrranoid_saucer_common_update(u8 *);
extern void tyhrranoid_saucer_remove(TyhrranoidSaucerMoby *, s32);
extern void tyhrranoid_saucer_on_killed(void *);
extern void tyhrranoid_saucer_post_update(u8 *);
extern u8 *muzzle_flash_spawn(u8 *, Vec4 *, Vec4 *, f32);
extern u8 *tyhrranoid_saucer_shot_spawn(u8 *, s128_3A7C18 *, s128_3A7C18 *, int, f32);
extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 timer_tick(s32 *);
extern s32 timer_tick_short(s32 *);
extern f32 vec_distance_xy(void *, void *);
extern void vec_set_length(u8 *, Vec4 *, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern void moby_point_position(void *, s32, void *);
extern SaucerHandlerVtable *class_vtable_get_kind0(s32, s32);
extern f32 *moby_damage_record(u8 *);
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void moby_set_state(S_3A9AC0m *, int, int);
extern f32 cosine_ease(f32, f32, f32);
extern s32 moby_group_count(s32, s32, s32);
extern s32 moby_class_change(void *, s32, s32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void approach_eased(void *, void *, f32, f32, f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern s32 anim_frame_reached(void *, f32);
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
extern void sound_stop(s32);
extern s32 moby_play_sound(s32, s32, void *);

#define GRP(i) (&D_L01_001DFC4C->recs[i])

/* Per-frame update of the Tyhrranoid saucer. After the common checks it first picks what to do
   next from the substate at +0x95, then runs the current state (+0x20): following paths, moving
   between cuboids, dropping the Tyhrranoids it carries and firing shots. */
void tyhrranoid_saucer_update(u8 *moby) {
    SaucerVarsView *pvars = (SaucerVarsView *)MPTR(moby, 0x68);
    s32 damage_flags;
    s32 st;
    s32 h;
    s32 may_start;
    u8 *watched_moby;
    f32 *health;
    s32 *path;
    f32 distance;
    f32 angle;
    f32 radius;
    s32 drop_path_index;
    s32 i;
    u8 *cuboid;
    s32 k;
    vu0_v4 *goal;
    vu0_v4 *pos;
    SaucerDropVtable *handler;
    SaucerSoundSlot *sound_slot;
    s32 *passengers;
    s32 j;
    u8 *o;

    if (tyhrranoid_saucer_common_update(moby) != 0) {
        tyhrranoid_saucer_remove((TyhrranoidSaucerMoby *)moby, 1);
        return;
    }
    if (story_flags[0x7C] != 0 && pvars->i[0x3C4 / 4] == 0) {
        if (moby_class_change(moby, 0x1F08, 0x18AD) != 0) {
            MS16(moby, 0xAA) = 0x18AD;
            pvars->i[0x3C4 / 4] = 1;
        }
    } else if ((level_current == 0xD || level_current == 0x10 || level_current == 0x1D || level_current == 0xC || level_current == 0x45) && pvars->i[0x3C4 / 4] == 0 && story_flags[0x7C] == 0) {
        pvars->i[0x3C4 / 4] = 1;
        moby_class_change(moby, 0x1EDA, 0x18AD);
        MS16(moby, 0xAA) = 0x18AD;
    }
    damage_flags = 1;
    if (pvars->b[0x5F] != 0) damage_flags = 0x10001;
    if (pvars->i[0x38C / 4] == -1 || (sound_slot = (SaucerSoundSlot *)(sound_slots_base + pvars->i[0x38C / 4] * 0x80), (u8 *)sound_slot->mDC != moby) || sound_slot->bD0 == 0) {
        pvars->i[0x38C / 4] = moby_play_sound(1, 4, moby);
    }
    /* Choose the next state from the substate (+0x95) and the level settings copied into pvars. */
    switch (MU8(moby, 0x95)) {
    case 0:
        if (moby_substate_entered(moby) != 0 && pvars->h[0x2E6 / 2] == 0) {
            pvars->h[0x2E6 / 2] = (rand_int(0, 0x1E) * 5 + 2) / 6;
        }
        if (pvars->i[0x344 / 4] != 0) {
            MS32(moby, 0x98) = 0;
            MU16(moby, 0x34) = (MU16(moby, 0x34) | 0x41) & 0xEFFF;
            moby_sounds_stop((S_3A9AC0m *)moby, 1);
        }
        may_start = 0;
        h = pvars->i[0x39C / 4];
        if (h == -1) {
            may_start = 1;
        } else {
            watched_moby = moby_array_veldin + h * 0x100;
            health = moby_damage_record(watched_moby);
            if (watched_moby == 0 || MU8(watched_moby, 0x20) == 0xFE || MU8(watched_moby, 0x20) == 0xFD || (health != 0 && *health <= 0.0f)) {
                may_start = 1;
            }
        }
        if (pvars->i[0x3A4 / 4] != 0xFF && moby_group_count(pvars->i[0x3A4 / 4], -1, 1) != 0) {
            may_start = 0;
        }
        if (pvars->h[0x234 / 2] == 1 && timer_tick_short((s32 *)&pvars->b[0x2E6]) != 0 && may_start != 0) {
            if (MU8(moby, 0x43) != 2) moby_anim_blend(moby, 2, 0, 8);
            moby_set_state((S_3A9AC0m *)moby, 6, 3);
            if (pvars->i[0x344 / 4] != 0) {
                moby_set_state((S_3A9AC0m *)moby, 0xE, -1);
            } else if (pvars->i[0x2FC / 4] != -1) {
                moby_set_state((S_3A9AC0m *)moby, 8, -1);
            } else if (pvars->i[0x348 / 4] != -1) {
                moby_set_state((S_3A9AC0m *)moby, 9, -1);
            } else if (pvars->i[0x34C / 4] != -1) {
                moby_set_state((S_3A9AC0m *)moby, 9, -1);
            } else if (pvars->i[0x314 / 4] != -1) {
                moby_set_state((S_3A9AC0m *)moby, 0xA, -1);
            } else if (pvars->i[0x3A0 / 4] != -1 && shape_group_table->recs[pvars->i[0x3A0 / 4]].n != 0) {
                moby_set_state((S_3A9AC0m *)moby, 0xB, -1);
            }
        } else if (pvars->i[0x2E8 / 4] != 0 && pvars->h[0x2E6 / 2] <= 0) {
            moby_set_state((S_3A9AC0m *)moby, 4, 2);
            pvars->i[0x2E8 / 4] = 0;
            if (pvars->i[0x2E0 / 4] < 0xFA) {
                pvars->i[0x2E0 / 4] = (rand_int(0x1E0, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    case 1:
        if (pvars->h[0x234 / 2] == 1) {
            if (pvars->i[0x314 / 4] != -1) {
                moby_set_state((S_3A9AC0m *)moby, 0xA, -1);
                if (MU8(moby, 0x43) != 2) moby_anim_blend(moby, 2, 0, 8);
            } else if (pvars->i[0x3A0 / 4] != -1 && shape_group_table->recs[pvars->i[0x3A0 / 4]].n != 0) {
                if (MU8(moby, 0x43) != 2) moby_anim_blend(moby, 2, 0, 8);
                moby_set_state((S_3A9AC0m *)moby, 0xB, -1);
            } else {
                if (MU8(moby, 0x43) != 2) moby_anim_blend(moby, 2, 0, 8);
                moby_set_state((S_3A9AC0m *)moby, 6, 3);
            }
        }
        break;
    case 2:
        if (pvars->h[0x234 / 2] == 1) {
            if (MU8(moby, 0x43) != 2) moby_anim_blend(moby, 2, 0, 8);
            moby_set_state((S_3A9AC0m *)moby, 6, 3);
        } else if (pvars->i[0x2E0 / 4] == 0) {
            moby_set_state((S_3A9AC0m *)moby, 1, 0);
        }
        break;
    case 3:
        if (pvars->h[0x234 / 2] != 1 && moby_substate_entered(moby) == 0 && MU8(moby, 0x20) != 8) {
            moby_set_state((S_3A9AC0m *)moby, 5, 2);
            if (MU8(moby, 0x43) != 0) moby_anim_blend(moby, 0, 0, 8);
            pvars->i[0x2E0 / 4] = (rand_int(0x244, 0x258) * 5 + 2) / 6;
        }
        break;
    case 4:
        k = enemy_knockback_update(moby, &pvars->b[0x160]);
        if ((k & 1) || pvars->f[0x30 / 4] <= 0.0f) {
            h = pvars->i[0x38C / 4];
            if (h != -1) {
                SaucerSoundSlot *e4 = (SaucerSoundSlot *)(sound_slots_base + h * 128);
                if ((u8 *)e4->mDC == moby && e4->bD0 != 0) {
                    sound_stop(h);
                }
            }
            pvars->i[0x38C / 4] = -1;
            moby_play_sound(2, 0, moby);
            tyhrranoid_saucer_on_killed(moby);
            explosion_spawn(moby + 0x10, 0, 0x19, 0x14, 0x14, 0x14, 0x14, 0, 1.25f, 0.0f, 0.0f, 2.0f,
                0, 1, 0, 0, 0, 1, 0x01010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
            tyhrranoid_saucer_remove((TyhrranoidSaucerMoby *)moby, 1);
            return;
        }
        if (k & 2) {
            if (pvars->h[0x234 / 2] == 1) {
                if (pvars->i[0x314 / 4] == -1) {
                    if (MU8(moby, 0x43) != 2) moby_anim_blend(moby, 2, 0, 8);
                    moby_set_state((S_3A9AC0m *)moby, 6, 3);
                } else if (pvars->i[0x3A0 / 4] != -1 && shape_group_table->recs[pvars->i[0x3A0 / 4]].n != 0) {
                    if (MU8(moby, 0x43) != 2) moby_anim_blend(moby, 2, 0, 8);
                    moby_set_state((S_3A9AC0m *)moby, 0xB, -1);
                } else {
                    moby_set_state((S_3A9AC0m *)moby, 0xA, -1);
                    if (MU8(moby, 0x43) != 2) moby_anim_blend(moby, 2, 0, 8);
                }
            } else {
                if (MU8(moby, 0x43) != 0) moby_anim_blend(moby, 0, 0, 8);
                moby_set_state((S_3A9AC0m *)moby, 4, 2);
                pvars->i[0x2E0 / 4] = (rand_int(0x244, 0x258) * 5 + 2) / 6;
            }
        }
        break;
    }
    /* Run the current state (+0x20). */
    switch (MU8(moby, 0x20)) {
    case 1:
        walker_step_in_place_yaw(moby, MF32(moby, 0xF8));
        k = MU8(moby, 0x60);
        k &= 2;
        if (k && (pvars->i[0x310 / 4] == 0 || pvars->i[0x300 / 4] != -1)) {
            moby_set_state((S_3A9AC0m *)moby, 2, -1);
            if (MU8(moby, 0x43) != 0) moby_anim_blend(moby, 0, 0, 8);
            if (pvars->i[0x300 / 4] != -1) {
                path = (s32 *)map_path_table[pvars->i[0x300 / 4]];
                distance = vec_distance_xy(moby + 0x10, (u8 *)path + 0x10);
                if (vec_distance_xy(moby + 0x10, (u8 *)path + *path * 0x10) < distance) {
                    walker_set_path(moby, path, 0, *path - 1);
                } else {
                    walker_set_path(moby, path, *path - 1, 0);
                }
                moby_set_state((S_3A9AC0m *)moby, 3, -1);
            }
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0) {
            pvars->i[0xA8 / 4] |= 0x400;
            walker_set_params(moby, 0.00240000011f, 0.0800000057f, 0.0100530973f, 0.251327425f);
        }
        if (walker_follow_path_by_index(moby, pvars->i[0x300 / 4]) != 0) {
            if (MU8(moby, 0x43) != 1) moby_anim_blend(moby, 1, 0, 0xC);
            moby_set_state((S_3A9AC0m *)moby, 1, -1);
        }
        break;
    case 2:
        k = moby_state_entered(moby);
        goal = (vu0_v4 *)(&pvars->b[0x330]);
        if (k != 0) {
            angle = rand_angle();
            radius = rand_range(9.0f, 11.0f);
            qzero(&pvars->b[0x330]);
            pvars->f[0x330 / 4] = fast_cos(angle) * radius;
            pvars->f[0x334 / 4] = fast_sin(angle) * radius;
            vec_add_ab(&pvars->b[0x330], &pvars->b[0x330], &pvars->b[0x320]);
            if (pvars->i[0x304 / 4] != -1 && point_in_shape_group(goal, pvars->i[0x304 / 4]) == 0) {
                *(vu0_q *)(&pvars->b[0x330]) = *(vu0_q *)(&pvars->b[0x320]);
            }
            pvars->i[0x30C / 4] = rand_int(0x2BC, 0x33E);
            walker_set_params(moby, 0.00120000006f, 0.0800000057f, 0.0100530973f, 0.251327425f);
        }
        walker_step(moby, goal, MF32(moby, 0xF8));
        angle_approach(moby + 0xF8, fast_atan2(pvars->f[0x330 / 4] - MF32(moby, 0x10), pvars->f[0x334 / 4] - MF32(moby, 0x14)),
            &pvars->b[0x308], 0.00251327432f, 0.00125663716f, 0.0349065885f, 0);
        if (pvars->f[0x398 / 4] >= 0.0f) {
            approach_eased(moby + 0x18, &pvars->b[0x308], raycast_down_height_front(moby + 0x10, 0, 0, 0.5f) + pvars->f[0x398 / 4],
                0.0100530973f, 0.0100530973f, 0.251327425f);
        }
        if (vec_distance_xy(moby + 0x10, goal) < 0.75f) {
            angle = rand_angle();
            radius = rand_range(9.0f, 11.0f);
            qzero(&pvars->b[0x330]);
            pvars->f[0x330 / 4] = fast_cos(angle) * radius;
            pvars->f[0x334 / 4] = fast_sin(angle) * radius;
            vec_add_ab(&pvars->b[0x330], &pvars->b[0x330], &pvars->b[0x320]);
            if (pvars->i[0x304 / 4] != -1 && point_in_shape_group(goal, pvars->i[0x304 / 4]) == 0) {
                *(vu0_q *)(&pvars->b[0x330]) = *(vu0_q *)(&pvars->b[0x320]);
            }
        }
        if (timer_tick((s32 *)&pvars->b[0x30C]) != 0) {
            if (MU8(moby, 0x43) != 1) moby_anim_blend(moby, 1, 0, 0xC);
            moby_set_state((S_3A9AC0m *)moby, 1, -1);
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.00240000011f, 0.160000011f, 0.0100530973f, 0.251327425f);
        }
        walker_step_facing_point(moby, &pvars->b[0x320]);
        if (vec_distance_xy(moby + 0x10, &pvars->b[0x320]) < 0.75f) {
            moby_set_state((S_3A9AC0m *)moby, 1, -1);
            if (MU8(moby, 0x43) != 1) moby_anim_blend(moby, 1, 0, 8);
        }
        break;
    case 8:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.00720000034f, pvars->f[0x390 / 4] * 0.0200000014f, 0.0100530973f, 0.251327425f);
            path = (s32 *)map_path_table[pvars->i[0x2FC / 4]];
            distance = vec_distance_xy(moby + 0x10, (u8 *)path + 0x10);
            if (vec_distance_xy(moby + 0x10, (u8 *)path + *path * 0x10) < distance) {
                walker_set_path(moby, path, 0, 0);
            } else {
                walker_set_path(moby, path, *path - 1, 0);
            }
            pvars->i[0xA8 / 4] |= 0x400;
        }
        if (walker_follow_path_by_index(moby, pvars->i[0x2FC / 4]) != 0 || vec_distance_xy(moby + 0x10, &pvars->b[0x220]) < 5.0f) {
            moby_set_state((S_3A9AC0m *)moby, 6, -1);
            if (pvars->i[0x300 / 4] != -1) moby_set_state((S_3A9AC0m *)moby, 3, 1);
            if (pvars->i[0x314 / 4] != -1) {
                moby_set_state((S_3A9AC0m *)moby, 0xA, -1);
            } else if (pvars->i[0x3A0 / 4] != -1 && shape_group_table->recs[pvars->i[0x3A0 / 4]].n != 0) {
                if (MU8(moby, 0x43) != 2) moby_anim_blend(moby, 2, 0, 8);
                moby_set_state((S_3A9AC0m *)moby, 0xB, -1);
            }
            pvars->i[0xA8 / 4] &= ~0x400;
        }
        break;
    case 11:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.00240000011f, 0.160000011f, 0.0111701079f, 0.314159274f);
            *(vu0_q *)(&pvars->b[0x3B0]) = *(vu0_q *)(level_cuboids_l01 + (shape_group_table->recs[pvars->i[0x3A0 / 4]].list[0] << 7) + 0x30);
            for (i = 0; i < shape_group_table->recs[pvars->i[0x3A0 / 4]].n; i++) {
                cuboid = level_cuboids_l01 + shape_group_table->recs[pvars->i[0x3A0 / 4]].list[i] * 0x80;
                distance = vec_distance_xy(cuboid + 0x30, &pvars->b[0x220]);
                if ((vec_distance_xy(&pvars->b[0x3B0], &pvars->b[0x220]) < distance || vec_distance_xy(moby + 0x10, &pvars->b[0x3B0]) < 2.0f)
                    && 2.0f < vec_distance_xy(moby + 0x10, cuboid + 0x30)) {
                    *(vu0_q *)(&pvars->b[0x3B0]) = *(vu0_q *)(cuboid + 0x30);
                }
            }
        }
        if (pvars->f[0x398 / 4] >= 0.0f) {
            approach_eased(moby + 0x18, &pvars->b[0x308], raycast_down_height_front(moby + 0x10, 0, 0, 0.5f) + pvars->f[0x398 / 4],
                0.0100530973f, 0.0100530973f, 0.251327425f);
        }
        if (vec_distance_xy(moby + 0x10, &pvars->b[0x3B0]) < 1.0f) {
            walker_turn_towards(moby, fast_atan2(pvars->f[0x220 / 4] - MF32(moby, 0x10), pvars->f[0x224 / 4] - MF32(moby, 0x14)));
            if (angle_between(MF32(moby, 0xF8), fast_atan2(pvars->f[0x220 / 4] - MF32(moby, 0x10), pvars->f[0x224 / 4] - MF32(moby, 0x14))) < 0.279252678f) {
                moby_set_state((S_3A9AC0m *)moby, 0xC, -1);
                if (MU8(moby, 0x43) != 3) moby_anim_blend(moby, 3, 0, 8);
            }
        } else {
            walker_step_facing_point(moby, &pvars->b[0x3B0]);
        }
        break;
    case 9:
        drop_path_index = pvars->i[0x348 / 4];
        if (drop_path_index == -1) drop_path_index = pvars->i[0x34C / 4];
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.00720000034f, 0.160000011f, 0.0100530973f, 0.251327425f);
            path = (s32 *)map_path_table[drop_path_index];
            distance = vec_distance_xy(moby + 0x10, (u8 *)path + 0x10);
            if (vec_distance_xy(moby + 0x10, (u8 *)path + *path * 0x10) < distance) {
                walker_set_path(moby, path, 0, 0);
            } else {
                walker_set_path(moby, path, *path - 1, 0);
            }
            pvars->i[0xA8 / 4] |= 0x400;
        }
        if (walker_follow_path_by_index(moby, drop_path_index) != 0) {
            moby_set_state((S_3A9AC0m *)moby, 6, -1);
            if (pvars->i[0x300 / 4] != -1) moby_set_state((S_3A9AC0m *)moby, 3, 1);
            if (pvars->i[0x314 / 4] != -1) {
                moby_set_state((S_3A9AC0m *)moby, 0xA, -1);
            } else if (pvars->i[0x3A0 / 4] != -1 && shape_group_table->recs[pvars->i[0x3A0 / 4]].n != 0) {
                if (MU8(moby, 0x43) != 2) moby_anim_blend(moby, 2, 0, 8);
                moby_set_state((S_3A9AC0m *)moby, 0xB, -1);
            }
            pvars->i[0xA8 / 4] &= ~0x400;
        }
        /* Each time the drop timer expires, set down the next carried Tyhrranoid (class 0x16BD)
           at the saucer's position. */
        if (pvars->i[0x358 / 4] != -1 && timer_tick((s32 *)&pvars->b[0x358]) != 0) {
            j = pvars->i[0x348 / 4];
            if (j == -1) {
                k = pvars->i[0x388 / 4];
                if (k < 10) {
                    passengers = (s32 *)&pvars->b[0x360];
                    if (*(s32 *)((u8 *)passengers + (k << 2)) != j) {
                        Vec4 drop_position;
                        Vec4 tmp;
                        handler = (SaucerDropVtable *)class_vtable_get_kind0(0x16BD, 4);
                        o = moby_array_veldin + *(s32 *)((u8 *)passengers + (pvars->i[0x388 / 4] << 2)) * 0x100;
                        tmp.q = 0;
                        tmp.f[0] = MF32(moby, 0x10);
                        tmp.f[1] = MF32(moby, 0x14);
                        tmp.f[2] = MF32(moby, 0x18);
                        tmp.f[3] = MF32(moby, 0x1C);
                        drop_position = tmp;
                        handler->f0(o, &drop_position);
                        *(s32 *)((u8 *)passengers + (pvars->i[0x388 / 4] << 2)) = j;
                    }
                    pvars->i[0x388 / 4]++;
                }
            }
            pvars->i[0x358 / 4] = pvars->i[0x35C / 4];
        } else if (pvars->i[0x350 / 4] != -1 && point_in_cuboid(moby + 0x10, pvars->i[0x350 / 4], 0) != 0) {
            pvars->i[0x358 / 4] = pvars->i[0x35C / 4];
        } else if (pvars->i[0x354 / 4] != -1 && point_in_cuboid(moby + 0x10, pvars->i[0x354 / 4], 0) != 0) {
            pvars->i[0x358 / 4] = -1;
        }
        break;
    case 10: {
        SaucerCuboid rec;
        f32 z;
        rec = *(SaucerCuboid *)(level_cuboids_l01 + pvars->i[0x314 / 4] * 0x80);
        if (vec_distance_xy(moby + 0x10, &rec.pos) < 0.5f) {
            walker_turn_towards(moby, fast_atan2(pvars->f[0x220 / 4] - MF32(moby, 0x10), pvars->f[0x224 / 4] - MF32(moby, 0x14)));
            if (angle_between(MF32(moby, 0xF8), fast_atan2(pvars->f[0x220 / 4] - MF32(moby, 0x10), pvars->f[0x224 / 4] - MF32(moby, 0x14))) < 0.314159274f) {
                moby_set_state((S_3A9AC0m *)moby, 0xC, -1);
                if (MU8(moby, 0x43) != 3) moby_anim_blend(moby, 3, 0, 8);
            }
        } else {
            walker_step_facing_point(moby, &rec.pos);
            if (pvars->f[0x398 / 4] >= 0.0f) {
                approach_eased(moby + 0x18, &pvars->b[0x308], raycast_down_height_front(moby + 0x10, 0, 0, 0.5f) + pvars->f[0x398 / 4], 0.0100530973f, 0.0100530973f, 0.251327425f);
            } else {
                approach_eased(moby + 0x18, &pvars->b[0x308], rec.pos.z, 0.0100530973f, 0.0100530973f, 0.251327425f);
            }
        }
        break;
    }
    case 6:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.00240000011f, 0.160000011f, 0.0100530973f, 0.251327425f);
        }
        walker_step_facing_point(moby, &pvars->b[0x220]);
        if (pvars->f[0x398 / 4] >= 0.0f) {
            approach_eased(moby + 0x18, &pvars->b[0x308], raycast_down_height_front(moby + 0x10, 0, 0, 0.5f) + pvars->f[0x398 / 4],
                0.0100530973f, 0.0100530973f, 0.251327425f);
        }
        if (vec_distance_xy(moby + 0x10, &pvars->b[0x220]) < 12.0f) {
            moby_set_state((S_3A9AC0m *)moby, 0xC, -1);
            if (MU8(moby, 0x43) != 3) moby_anim_blend(moby, 3, 0, 8);
        }
        break;
    case 7:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.00240000011f, 0.160000011f, 0.0100530973f, 0.251327425f);
        }
        walker_step_facing_point(moby, &pvars->b[0x220]);
        if (vec_distance_xy(moby + 0x10, &pvars->b[0x220]) < 8.0f) {
            moby_set_state((S_3A9AC0m *)moby, 0xC, -1);
            if (MU8(moby, 0x43) != 3) moby_anim_blend(moby, 3, 0, 8);
        }
        break;
    case 12:
        if (moby_state_entered(moby) != 0) {
            pvars->i[0x394 / 4] = 4;
        }
        if (pvars->i[0x314 / 4] != -1) {
            SaucerCuboid rec2;
            rec2 = *(SaucerCuboid *)(level_cuboids_l01 + pvars->i[0x314 / 4] * 0x80);
            approach_eased(moby + 0x18, &pvars->b[0x308], rec2.pos.z, 0.0100530973f, 0.0100530973f, 0.251327425f);
        }
        walker_turn_towards(moby, fast_atan2(pvars->f[0x220 / 4] - MF32(moby, 0x10), pvars->f[0x224 / 4] - MF32(moby, 0x14)));
        if (anim_frame_reached(moby, 0.0f) != 0 && MU8(moby, 0x42) == 3) {
            vu0_v4 muzzle_position;
            vu0_v4 aim;
            if (!(pvars->i[0x394 / 4] & 1)) {
                moby_point_position(moby, 1, &muzzle_position);
                vec_sub_ba(&aim, &pvars->b[0x220], &muzzle_position);
                vec_set_length((u8 *)&aim, (Vec4 *)&aim, 0.300000012f);
                muzzle_flash_spawn(moby, (Vec4 *)&muzzle_position, (Vec4 *)zero_vector, 1.0f);
                tyhrranoid_saucer_shot_spawn(moby, (s128_3A7C18 *)&aim, (s128_3A7C18 *)&muzzle_position, damage_flags, pvars->b[0x44]);
            } else {
                moby_point_position(moby, 0, &muzzle_position);
                vec_sub_ba(&aim, &pvars->b[0x220], &muzzle_position);
                vec_set_length((u8 *)&aim, (Vec4 *)&aim, 0.300000012f);
                muzzle_flash_spawn(moby, (Vec4 *)&muzzle_position, (Vec4 *)zero_vector, 1.0f);
                tyhrranoid_saucer_shot_spawn(moby, (s128_3A7C18 *)&aim, (s128_3A7C18 *)&muzzle_position, damage_flags, pvars->b[0x44]);
            }
            pvars->i[0x394 / 4]--;
        }
        if ((MU8(moby, 0x60) & 2) && pvars->i[0x394 / 4] == 0 && pvars->i[0x314 / 4] == -1) {
            pvars->h[0x2E6 / 2] = rand_int(0x2D, 0x4B);
            if (MU8(moby, 0x43) != 2) moby_anim_blend(moby, 2, 0, 2);
            moby_set_state((S_3A9AC0m *)moby, 0xD, -1);
        }
        break;
    case 13:
        if (moby_state_entered(moby) != 0) {
            pvars->h[0x2E6 / 2] = rand_int(0x2D, 0x4B);
        }
        if (timer_tick_short((s32 *)&pvars->b[0x2E6]) != 0) {
            if (MU8(moby, 0x43) != 0) moby_anim_blend(moby, 0, 0, 4);
            moby_set_state((S_3A9AC0m *)moby, 6, -1);
            if (pvars->i[0x3A0 / 4] != -1 && shape_group_table->recs[pvars->i[0x3A0 / 4]].n != 0) {
                moby_set_state((S_3A9AC0m *)moby, 0xB, -1);
            }
        }
        break;
    case 14:
        if (moby_state_entered(moby) != 0) {
            u16 n = tyhrranoid_saucer_height_ease_frames;
            o = MPTR(moby, 0x24);
            MU16(moby, 0x34) &= 0xFFBE;
            MU16(moby, 0x34) |= MU16(o, 0x44) & 0x1000;
            MS32(moby, 0x98) = MS32(o, 0x10);
            pvars->h[0x2E4 / 2] = n;
        }
        if (pvars->h[0x2E4 / 2] == 0) {
            pvars->i[0x344 / 4] = 0;
            moby_set_state((S_3A9AC0m *)moby, 6, -1);
            if (pvars->i[0x34C / 4] != -1) moby_set_state((S_3A9AC0m *)moby, 9, -1);
        } else {
            MF32(moby, 0x18) = cosine_ease(pvars->f[0x328 / 4] + 10.0f, pvars->f[0x328 / 4], (f32)pvars->h[0x2E4 / 2] / (f32)tyhrranoid_saucer_height_ease_frames);
        }
        break;
    }
    tyhrranoid_saucer_post_update(moby);
}
/* localdecomp:end func_L01_003A4970 */

/* localdecomp:start func_L01_003A62F8 */
#define B(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define H(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define W(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define F(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define L(p, o) (*(unsigned long *)((u8 *)(p) + (o)))

extern s32 tyhrranoid_saucer_init(void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern s32 func_L01_00452FB0(void *, void *, s32, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void tyhrranoid_saucer_alert_group(void *);
extern s32 enemy_infection_update(void *, void *, s32);
extern void tyhrranoid_saucer_on_killed(void *);
extern void enemy_roster_add(void *, s32);
extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32);
extern u8 camera_transform[];
extern s32 level_current;
extern s32 frame_counter;

/* Common per-frame checks for the saucer: initializes it in state 0, handles hits, infection and
   death, keeps it on the enemy roster and looks for a target every eighth frame. Returns 1 when
   it is gone and the caller should remove it, else 0. */
s32 tyhrranoid_saucer_common_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 104);

    if (B(moby, 32) == 0) {
        if (tyhrranoid_saucer_init(moby) != 0) {
            return 1;
        }
    }
    if (B(moby, 49) != 0) {
        if (vec_distance_squared(camera_transform, moby + 16) < 576.0f) {
            moby_ground_probe(moby);
            B(moby, 111) = 22;
        }
    }
    if (B(pvars, 62) != 2) {
        if (func_L01_00452FB0(moby, pvars + 352, 0, 0, 0) != 0) {
            moby_play_sound(3, 0, moby);
            tyhrranoid_saucer_alert_group(moby);
        }
        enemy_infection_update(moby, pvars + 48, 0);
        if (B(pvars, 94) == 0) {
            goto rest;
        }
        moby_play_sound(3, 0, moby);
    }
    tyhrranoid_saucer_on_killed(moby);
    return 1;
rest:
    if ((L(moby, 48) & 0x104100000000L) != 0x4100000000L || W(moby, 152) != 0) {
        if (0.0f < F(pvars, 48)) {
            if (B(pvars, 95) != 0) {
                enemy_roster_add(moby, 5);
            } else if (level_current != 9 || (u8)(B(moby, 149) - 3) < 2) {
                enemy_roster_add(moby, 3);
            }
        }
    }
    if ((H(moby, 178) + 8) % 8 != frame_counter % 8) {
        return 0;
    }
    if (B(pvars, 95) != 0) {
        if (B(moby, 149) == 0) {
            enemy_find_target(moby, W(pvars, 720), 0, 0, 0, 0, 3, 0, F(pvars, 724), 10.0f, 1.0f, 0, 0);
        } else {
            enemy_find_target(moby, W(pvars, 728), 0, 0, 0, 0, 3, 0, F(pvars, 732), 10.0f, 1.0f, 0, 0);
        }
    } else {
        if (B(moby, 149) == 0) {
            enemy_find_target(moby, W(pvars, 720), 0, 0, 0, 0, 1, W(pvars, 960) != 0, F(pvars, 724), 10.0f, 1.0f, 0, 0);
        } else {
            enemy_find_target(moby, W(pvars, 728), 0, 0, 0, 0, 1, W(pvars, 960) != 0, F(pvars, 732), 10.0f, 1.0f, 0, 0);
        }
    }
    return 0;
}
/* localdecomp:end func_L01_003A62F8 */

/* localdecomp:start func_L01_003A65F0 */
typedef int Q_003A65F0 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x30];
    f32 f30;
    s16 f34;
    u8 pad36[0x2];
    u8 f38;
    u8 f39;
    u8 pad3A[0x4];
    u8 f3E;
    u8 f3F;
    f32 f40;
    u8 pad44[0x14];
    u8 f58;
    u8 pad59[0x1];
    u8 f5A;
    u8 pad5B[0x3];
    u8 f5E;
    u8 f5F;
    u8 pad60[0x10];
    f32 f70;
    f32 f74;
    f32 f78;
    f32 f7C;
    f32 f80;
    u8 pad84[0x18];
    f32 f9C;
    f32 fA0;
    u8 padA4[0x4];
    s32 fA8;
    u8 padAC[0xC4];
    u8 f170;
    u8 f171;
    u8 f172;
    u8 pad173[0x1D];
    f32 f190;
    f32 f194;
    u8 pad198[0x4];
    f32 f19C;
    u8 pad1A0[0x8];
    u8 f1A8;
    u8 pad1A9[0x2E];
    u8 f1D7;
    u8 f1D8;
    u8 f1D9;
    u8 f1DA;
    u8 f1DB;
    u8 pad1DC[0x64];
    s32 f240;
    u8 pad244[0xA];
    u8 f24E;
    u8 f24F;
    u8 pad250[0x90];
    s32 f2E0;
    s16 f2E4;
    u8 pad2E6[0x2];
    s32 f2E8;
    f32 f2EC;
    u8 pad2F0[0x10];
    s32 f300;
    u8 pad304[0x4];
    s32 f308;
    s32 f30C;
    s32 f310;
    u8 pad314[0x8];
    s32 f31C;
    Q_003A65F0 f320;
    u8 pad330[0x28];
    s32 f358;
    u8 pad35C[0x2C];
    s32 f388;
    u8 pad38C[0x1C];
    s32 f3A8;
    f32 f3AC;
} TyhrranoidSaucerVars;
/* Initializes the saucer's private data (saves its start position and yaw, sets movement, health
   and timer defaults) and enters its first state. Returns 0. */
s32 tyhrranoid_saucer_init(void *moby_arg) {
    extern f32 rand_angle(void);
    extern void walker_set_params(void *, f32, f32, f32, f32);
    extern SaucerHandlerVtable *class_vtable_get_kind0(s32, s32);
    extern void moby_anim_blend(void *, s32, s32, s32);
    extern void tyhrranoid_saucer_park(TyhrranoidSaucerMoby *);
    extern void moby_set_state(S_3A9AC0m *, int, int);
    u8 *moby = moby_arg;
    TyhrranoidSaucerVars *pvars = *(TyhrranoidSaucerVars **)(moby + 0x68);
    SaucerHandlerVtable *handler;
    *(f32 *)(moby + 0x2C) = *(f32 *)(*(u8 **)(moby + 0x24) + 0x24);
    pvars->f320 = *(Q_003A65F0 *)(moby + 0x10);
    pvars->f3AC = *(f32 *)(moby + 0xF8);
    pvars->f2EC = rand_angle();
    pvars->f170 = 0x11;
    pvars->f19C = 0.15f;
    pvars->f1D7 = 1;
    pvars->f1DA = 0;
    pvars->f1A8 = 4;
    pvars->f171 = 4;
    pvars->f172 = 4;
    pvars->fA8 |= 4;
    pvars->f190 = 0.5f;
    pvars->f194 = 0.5f;
    pvars->f1D8 = 2;
    pvars->f1D9 = 2;
    pvars->f1DB = 255;
    pvars->f70 = 1.1f;
    pvars->f74 = 0.05f;
    pvars->f78 = 0.5f;
    pvars->f7C = 1.0f;
    pvars->f80 = 0.7853981852531433f;
    pvars->fA0 = 0.3490658402442932f;
    pvars->f9C = 0.003920000046491623f;
    walker_set_params(moby, 0.002400000113993883f, 0.1600000113248825f, 0.010053097270429134f, 0.25132742524147034f);
    pvars->f58 = 20;
    pvars->f5A = 14;
    if (pvars->f34 == 0) {
        pvars->f34 = 4;
        pvars->f30 = 4.0f;
    }
    pvars->f40 = 0.75f;
    pvars->f38 = 1;
    pvars->f3E = 1;
    pvars->f39 = 0;
    pvars->f3F = 0;
    pvars->f31C = 0;
    pvars->f358 = -1;
    pvars->f388 = 0;
    pvars->f5E = 0;
    pvars->f5F = 0;
    pvars->f2E0 = 0;
    pvars->f2E4 = 0;
    pvars->f2E8 = 0;
    pvars->f308 = 0;
    pvars->f30C = 0;
    if (pvars->f240 > 0) {
        handler = class_vtable_get_kind0(0x19E1, 0x6C);
        pvars->f240 = -1;
        if (moby[0x43]) moby_anim_blend(moby, 0, 0, 0);
        pvars->f24E = 15;
        pvars->f24F = 5;
        handler->f0(moby);
    } else if (pvars->f3A8) {
        tyhrranoid_saucer_park((TyhrranoidSaucerMoby *)moby);
    } else {
        moby_set_state((S_3A9AC0m *)moby, 2, 0);
        if (moby[0x43]) moby_anim_blend(moby, 0, 0, 0);
        if (pvars->f310) moby_set_state((S_3A9AC0m *)moby, 1, -1);
        if (pvars->f300 != -1) moby_set_state((S_3A9AC0m *)moby, 3, -1);
    }
    return 0;
}
/* localdecomp:end func_L01_003A65F0 */

/* localdecomp:start func_L01_003A6898 */
extern u8 *moby_array_veldin;
extern SaucerHandlerVtable *class_vtable_get_kind0(s32, s32);
extern void tyhrranoid_saucer_park(TyhrranoidSaucerMoby *);
extern void moby_remove(TyhrranoidSaucerMoby *);
/* Removes the saucer. If it is run by class 0x19E1's handler, releases the carried Tyhrranoids
   and tells the handler (a second call when flag is set); else if the respawn field is set it is
   only hidden; otherwise the moby is deleted. */
void tyhrranoid_saucer_remove(TyhrranoidSaucerMoby *moby, s32 flag) {
    SaucerRemoveVars *pvars;
    SaucerHandlerVtable *handler;
    s32 i;
    pvars = moby->vars;
    if (pvars->f240 != 0) {
        handler = class_vtable_get_kind0(6625, 108);
        for (i = 0; i < 10; i++) {
            if (pvars->ids[i] != -1) {
                handler->f10(moby_array_veldin + pvars->ids[i] * 256);
                pvars->ids[i] = -1;
            }
        }
        handler->f0(moby);
        if (flag != 0) {
            handler->f4(moby);
        }
    } else if (pvars->f3A8 != 0) {
        tyhrranoid_saucer_park(moby);
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L01_003A6898 */

LINKER_REMNANT("asm/levels", func_L01_003A6988);

/* localdecomp:start func_L01_003A6990 */
extern s32 level_current;
extern s32 skill_point_15_kill_count;
extern s32 skill_point_21_kill_count;
extern u8 zero_vector[] __attribute__((section(".sdata")));
/* Handles the saucer's death: counts kills toward two skill points (levels 12 and 18), spawns
   the death effect unless pvar byte +0x5E is set, and records the moby as killed. */
void tyhrranoid_saucer_on_killed(void *moby) {
    extern void skill_point_award(s32);
    extern void moby_break_apart(void *, f32, f32, s32, f32, void *, s32, s32, f32, f32, s32, f32, f32, s32, s32);
    extern void moby_killed(void *, s32, s32);
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    if (level_current == 12 && *(u8 **)(pvars + 0x48) != 0 && pvars[0x47] == 9) {
        if (++skill_point_15_kill_count >= 20) skill_point_award(15);
    } else if (level_current == 18 && *(u8 **)(pvars + 0x48) != 0 && *(s16 *)(*(u8 **)(pvars + 0x48) + 0xAA) == 0x185E) {
        if (++skill_point_21_kill_count >= 20) skill_point_award(21);
    }
    if (pvars[0x5E] == 0) {
        moby_break_apart(moby, -1.0f, 3.0f, 0x3FFF, 6.0f, zero_vector, 2, 20, 3.0f, 6.0f, 255, -1.0f, -1.0f, 180, 0);
    }
    moby_killed(moby, 0, 3);
}
/* localdecomp:end func_L01_003A6990 */

/* localdecomp:start func_L01_003A6AC0 */
extern f32 tyhrranoid_saucer_bob_height;
__asm__(".extern D_L01_001DE2EC, 4");
extern f32 tyhrranoid_saucer_bob_rate;
__asm__(".extern D_L01_001DE2F0, 4");
extern f32 tyhrranoid_saucer_wobble_phase_rate;
__asm__(".extern D_L01_001DE2F4, 4");
extern f32 tyhrranoid_saucer_wobble_turn_rate;
__asm__(".extern D_L01_001DE2F8, 4");
extern f32 tyhrranoid_saucer_wobble_angle;
__asm__(".extern D_L01_001DE2FC, 4");
/* End-of-frame upkeep: counts down two timers, advances the frame counter at +0x96, updates the
   joint scale layer and applies the hover bob and wobble. */
void tyhrranoid_saucer_post_update(u8 *moby) {
    extern s32 timer_tick(s32 *);
    extern s32 timer_tick_short(s32 *);
    extern void joint_layer_target_scale_by_flag(void *, void *, s32, s32, f32);
    extern void moby_bob(void *, void *, void *, f32, f32, f32);
    extern void moby_wobble(void *, void *, void *, f32, f32, f32);
    u8 *pvars = *(u8 **)(moby + 0x68);
    timer_tick((s32 *)(pvars + 0x2E0));
    timer_tick_short((s32 *)(pvars + 0x2E4));
    if (*(u16 *)(moby + 0x96) < 0xFFFF) ++*(u16 *)(moby + 0x96);
    joint_layer_target_scale_by_flag(moby, pvars + 0x250, 4, 1, 2.5f);
    moby_bob(moby, pvars + 0x2EC, pvars + 0x2F0, tyhrranoid_saucer_bob_height, tyhrranoid_saucer_bob_rate * 0.017453292f * 0.020000001415610313f, -1.0f);
    moby_wobble(moby, pvars + 0x2F4, pvars + 0x2F8, tyhrranoid_saucer_wobble_angle * 0.017453292f, tyhrranoid_saucer_wobble_phase_rate * 0.017453292f * 0.020000001415610313f, tyhrranoid_saucer_wobble_turn_rate * 0.017453292f * 0.020000001415610313f);
}
/* localdecomp:end func_L01_003A6AC0 */

/* localdecomp:start func_L01_003A6BB0 */
extern u16 *moby_groups_veldin[];
extern u8 *moby_array_veldin;
extern s32 moby_group_total_veldin;

/* Alerts the saucer's group: sets the alert word (pvar +0x2E8) on every member of its moby group
   with the same class. */
void tyhrranoid_saucer_alert_group(void *obj) {
    u8 *moby = obj;
    u16 *entry;
    u8 *member;

    if (moby[0x21] == 0xFF) {
        return;
    }
    entry = moby_groups_veldin[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= moby_group_total_veldin && entry != 0 &&
           ((s16)entry[-1] >= 0 || entry == moby_groups_veldin[moby[0x21]])) {
        member = moby_array_veldin + ((*entry & 0x7FFF) << 8);
        if (member == 0) {
            return;
        }
        if (*(s16 *)(member + 0xAA) == *(s16 *)(moby + 0xAA)) {
            *(s32 *)(*(u8 **)(member + 0x68) + 0x2E8) = 1;
        }
        entry++;
    }
}
/* localdecomp:end func_L01_003A6BB0 */




/* localdecomp:start func_L14_0035F870 */
__asm__(".extern D_L14_001DF71C, 16");
extern u8 *moby_array_koros;
__asm__(".extern D_L14_001DF758, 4");
extern s32 moby_group_total_koros;
extern u16 *moby_groups_koros[];

/* Sets the word at pvar +0x2E0 to 1 on every member of the moby's group that has the same class
   as the moby. Probably alerts them. */
void moby_group_flag_pvar_2e0(u8 *moby) {
    u16 *entry;
    u8 *member;

    if (moby[0x21] == 0xFF) {
        return;
    }
    entry = moby_groups_koros[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= moby_group_total_koros && entry != 0 &&
           ((s16)entry[-1] >= 0 || entry == moby_groups_koros[moby[0x21]])) {
        member = moby_array_koros + ((*entry & 0x7FFF) << 8);
        if (member == 0) {
            break;
        }
        if (*(s16 *)(member + 0xAA) == *(s16 *)(moby + 0xAA)) {
            *(s32 *)(*(u8 **)(member + 0x68) + 0x2E0) = 1;
        }
        entry++;
    }
}
/* localdecomp:end func_L14_0035F870 */

/* localdecomp:start func_L02_0034C938 */
__asm__(".extern D_L02_001DE99C, 16");
extern u8 *moby_array_florana;
__asm__(".extern D_L02_001DE9D8, 4");
extern s32 moby_group_total_florana;
extern u16 *moby_groups_florana[];

/* Sets the word at pvar +0x2D8 to 1 on every member of the moby's group that has the same class
   as the moby. Probably alerts them. */
void moby_group_flag_pvar_2d8(u8 *moby) {
    u16 *entry;
    u8 *member;

    if (moby[0x21] == 0xFF) {
        return;
    }
    entry = moby_groups_florana[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= moby_group_total_florana && entry != 0 &&
           ((s16)entry[-1] >= 0 || entry == moby_groups_florana[moby[0x21]])) {
        member = moby_array_florana + ((*entry & 0x7FFF) << 8);
        if (member == 0) {
            break;
        }
        if (*(s16 *)(member + 0xAA) == *(s16 *)(moby + 0xAA)) {
            *(s32 *)(*(u8 **)(member + 0x68) + 0x2D8) = 1;
        }
        entry++;
    }
}
/* localdecomp:end func_L02_0034C938 */

/* localdecomp:start func_L01_003A6C68 */
/* Copies the level settings (path, cuboid and timer values) from the private data of another
   moby into this saucer's, and empties its ten passenger slots. */
void tyhrranoid_saucer_copy_settings(u8 *moby, u8 *source) {
    extern void moby_anim_blend(void *, s32, s32, s32);
    u8 *source_pvars = *(u8 **)(source + 0x68);
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 i;
    s32 *p;
    s32 empty;
    *(s32 *)(pvars + 0x2D0) = *(s32 *)(source_pvars + 0);
    if (*(f32 *)(source_pvars + 4) > 0.0f) *(f32 *)(pvars + 0x2D4) = *(f32 *)(source_pvars + 4);
    *(s32 *)(pvars + 0x2D8) = *(s32 *)(source_pvars + 8);
    if (*(f32 *)(source_pvars + 0xC) > 0.0f) *(f32 *)(pvars + 0x2DC) = *(f32 *)(source_pvars + 0xC);
    *(s32 *)(pvars + 0x2FC) = *(s32 *)(source_pvars + 0x10);
    *(s32 *)(pvars + 0x300) = *(s32 *)(source_pvars + 0x14);
    *(s32 *)(pvars + 0x304) = *(s32 *)(source_pvars + 0x18);
    *(s32 *)(pvars + 0x310) = *(s32 *)(source_pvars + 0x1C);
    *(s32 *)(pvars + 0x314) = *(s32 *)(source_pvars + 0x20);
    *(s32 *)(pvars + 0x344) = *(s32 *)(source_pvars + 0x30);
    *(s32 *)(pvars + 0x348) = *(s32 *)(source_pvars + 0x34);
    *(s32 *)(pvars + 0x34C) = *(s32 *)(source_pvars + 0x38);
    *(s32 *)(pvars + 0x350) = *(s32 *)(source_pvars + 0x40);
    *(s32 *)(pvars + 0x354) = *(s32 *)(source_pvars + 0x44);
    *(s32 *)(pvars + 0x35C) = *(s32 *)(source_pvars + 0x48);
    *(s32 *)(pvars + 0x3A0) = *(s32 *)(source_pvars + 0x68);
    *(s32 *)(pvars + 0x3C0) = *(s32 *)(source_pvars + 0x88);
    *(s32 *)(pvars + 0x318) = -1;
    p = (s32 *)(pvars + 0x384);
    empty = -1;
    i = 9;
    do {
        *p = empty;
        i--;
        p--;
    } while (i >= 0);
    if (moby[0x43] != 0) moby_anim_blend(moby, 0, 0, 0);
}
/* localdecomp:end func_L01_003A6C68 */

/* localdecomp:start func_L01_003A6D78 */
/* Returns 2.0. Probably a per-class value looked up through the class's function table. */
f32 func_L01_003A6D78(void) {
    return 2.0f;
}
/* localdecomp:end func_L01_003A6D78 */

/* localdecomp:start func_L01_003A6D88 */
extern void tyhrranoid_saucer_remove_003A6D88(TyhrranoidSaucerMoby *o, s32 flag);
extern void tyhrranoid_saucer_remove_single(void *p);
extern void tyhrranoid_saucer_remove_single(void *);

 
/* Removes the saucer through the common removal routine, with its second flag clear. */
void tyhrranoid_saucer_remove_single(void *moby) {
    ((void (*)(void *, s32))tyhrranoid_saucer_remove_003A6D88)(moby, 0);
}
/* localdecomp:end func_L01_003A6D88 */

/* localdecomp:start func_L01_003A6DA8 */
__asm__(".extern D_L01_001E0058, 4");
typedef struct {
    u8 p0[0x318];
    s32 f318;
    u8 p31C[0x44];
    s32 arr[10];
} SaucerPassengerVars;
/* Records the saucer's parent moby and, for a moby group other than 255, stores up to ten group
   members as carried passengers and sets bit 1 of their flags. Group 255 empties the slots. */
void tyhrranoid_saucer_load_passengers(u8 *moby, u8 *parent, s32 group) {
    SaucerPassengerVars *pvars = *(SaucerPassengerVars **)(moby + 0x68);
    pvars->f318 = parent != 0 ? (parent - moby_array_veldin) >> 8 : -1;
    if (group != 255) {
        u16 *entry;
        u8 *member;
        s32 i;
        entry = moby_groups_veldin[group];
        i = 0;
        while (((u16)group & 0xFF) != 0xFF && group <= moby_group_total_veldin && entry != 0 &&
               ((s16)entry[-1] >= 0 || entry == moby_groups_veldin[group])) {
            member = moby_array_veldin + ((*entry & 0x7FFF) << 8);
            if (member == 0) return;
            pvars->arr[i] = (member - moby_array_veldin) >> 8;
            i++;
            *(u16 *)(member + 0x34) |= 2;
            entry++;
        }
    } else {
        s32 j;
        s32 *a = &pvars->arr[9];
        for (j = 0; j < 10; j++) {
            *a-- = -1;
        }
    }
}
/* localdecomp:end func_L01_003A6DA8 */

/* localdecomp:start func_L01_003A6EB0 */
#include "vu0.h"
/* Puts the saucer back at its start position and yaw, makes it visible and collidable again, and
   restarts it (following its entry path if it has one). */
void tyhrranoid_saucer_respawn(S_3A9AC0m *obj) {
    extern void moby_anim_blend(void *, s32, s32, s32);
    extern void moby_set_state(S_3A9AC0m *, int, int);
    u8 *moby = (u8 *)obj;
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *model;
    s32 collision;
    pvars[0x5E] = 0;
    pvars[0x60] = 0;
    pvars[0x5F] = 0;
    qzero(moby + 0xF0);
    model = *(u8 **)(moby + 0x24);
    *(f32 *)(moby + 0x2C) = *(f32 *)(model + 0x24);
    *(u128_t *)(moby + 0x10) = *(u128_t *)(pvars + 0x320);
    *(f32 *)(moby + 0xF8) = *(f32 *)(pvars + 0x3AC);
    *(u16 *)(moby + 0x34) &= 0xFFBE;
    *(u16 *)(moby + 0x34) |= *(u16 *)(model + 0x44) & 0x1000;
    collision = *(s32 *)(model + 0x10);
    *(u16 *)(moby + 0x34) &= 0xFFFD;
    *(s32 *)(moby + 0x98) = collision;
    if (moby[0x43] != 2) moby_anim_blend(obj, 2, 0, 8);
    moby_set_state(obj, 6, 3);
    if (*(s32 *)(pvars + 0x2FC) != -1) moby_set_state(obj, 8, -1);
}
/* localdecomp:end func_L01_003A6EB0 */

/* localdecomp:start func_L01_003A6F80 */
/* Parks the saucer for later reuse: restores its health, hides it, stops all its sounds and sets
   state 16. */
void tyhrranoid_saucer_park(TyhrranoidSaucerMoby *obj) {
    extern f32 *moby_damage_record(u8 *);
    extern u8 *moby_reaction_vars(void *);
    extern void enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32);
    extern void moby_sounds_stop(S_3A9AC0m *, int);
    extern s32 sound_slot_active_for_moby(void *, s32);
    extern void sound_stop(int);
    extern void moby_set_state(S_3A9AC0m *, int, int);
    u8 *moby = (u8 *)obj;
    f32 *health;
    u8 *v;
    s32 i = 0;
    moby[0x7F] = 0;
    health = moby_damage_record(moby);
    *health = (f32)*(s16 *)((u8 *)health + 4);
    v = moby_reaction_vars(moby);
    *(s16 *)(v + 0x38) = 0;
    v[7] = 0;
    v[9] = 0;
    v[8] = 0;
    ((s32 (*)(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32))enemy_find_target)(moby, -1, 0, 0, 0, 0, 3, 0, 0.0f, 0.0f, 1.0f, 0, 0);
    moby[0xA8] = 255;
    ((S_3A9AC0m *)moby)->h34 |= 0x43;
    ((S_3A9AC0m *)moby)->h34 &= 0xEFFF;
    ((S_3A9AC0m *)moby)->x98 = 0;
    moby_sounds_stop((S_3A9AC0m *)moby, 1);
    do {
        if (sound_slot_active_for_moby(moby, i) != 0) sound_stop(i);
        i++;
    } while (i < 52);
    moby_set_state((S_3A9AC0m *)moby, 16, 6);
}
/* localdecomp:end func_L01_003A6F80 */

/* localdecomp:start func_L01_003A7080 */
/* Returns 1 if the saucer is parked (state 16, substate 6), else 0. */
long tyhrranoid_saucer_is_parked(u8 *moby) {
    long parked = 0;
    if (moby[0x95] == 6) {
        s32 active = moby[0x20] == 16;
        parked = active;
    }
    return parked;
}
/* localdecomp:end func_L01_003A7080 */

/* localdecomp:start func_L01_003A70A8 */
#include "vu0.h"
extern u8 hero[];
extern u8 item_weapon_rows[];
extern u8 item_flags[];
typedef struct { u8 x0; u8 x1; u8 pad2[0x6A]; f32 f6C; u8 pad70[0x80]; } N60WeaponRow;
extern N60WeaponRow weapon_table_l01[];
extern u8 n60_fire_rumble[];
extern u8 *hero_pad;
extern s32 game_mode_current;
extern s32 n60_fire_timer;
extern s32 n60_fire_count;
extern s32 n60_fire_sound_pending;
extern u8 D_L01_001DAFF0;
extern u8 camera_position[];
extern u8 camera_forward[];
extern s32 n60_muzzle_side;
__asm__(".extern D_L01_001DE360, 4");
extern s32 n60_bullet_life;
__asm__(".extern D_L01_001DE340, 4");
extern u8 n60_muzzle_offset_first[8];
__asm__(".extern D_L01_001DE300, 8");
extern u8 n60_muzzle_offset_second[8];
__asm__(".extern D_L01_001DE310, 8");

/* Returns the address of the hero's data. */
static __inline__ u8 *hero_003A70A8(void) {
    return hero;
}

/* Per-frame update of the N60: places its two muzzle points, finds a target and aims at it, and
   while the fire button is held spawns bullets with muzzle effects and rumble. */
void n60_update(u8 *moby) {
    extern void hero_change_state(s32, s32);
    extern void moby_anim_blend_flags(u8 *, s32, s32, s32, s32);
    extern void vec_rotate_by_matrix(void *, void *, void *);
    extern f32 vec_distance(void *, void *);
    extern f32 angle_add(f32, f32);
    extern u8 *gun_target(void *, void *, f32, f32, f32, f32, f32, s32);
    extern void target_mark_draw(void *, void *, s32);
    extern void reticle_marker_add(s32, void *, s32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern s32 crosshair_colour(f32, f32);
    extern s32 ammo_use(s32, s32);
    extern void hero_fire_anim(s32);
    extern s32 rumble_start(void *, s32);
    extern void n60_bullet_spawn(u8 *, void *, void *, s32, s32, f32, f32);
    extern void draw_callback_add(void *, void *);
    extern void func_L01_003A78E8(u8 *);
    extern void n60_muzzle_draw(u8 *);
    extern void hero_fire_stop(void);
    extern s32 ammo_get(s32);
    extern void rumble_stop(s32, s32);
    extern s32 rumble_step_active(s32, s32);
    u128_t a, b, c;
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *target;
    u8 *muzzle_a;
    s32 weapon_level;
    f32 distance;
    f32 reticle_roll;
    f32 reticle_size;
    f32 f13;

    if (moby[0x20] == 0) {
        moby[0x30] = 0xFF;
        n60_fire_count = 0;
        *(s32 *)(pvars + 0x58) = -1;
        moby[0x20] = 1;
    }
    if (weapon_table_l01[item_weapon_rows[0x2F]].x1 >= 2) item_flags[0x2F] |= 0x20;
    if (weapon_table_l01[item_weapon_rows[0x2F]].x1 >= 3) item_flags[0x2F] |= 2;
    weapon_level = weapon_table_l01[item_weapon_rows[0x2F]].x1;
    if (weapon_level == 2) {
        *(s16 *)(moby + 0x7C) = 3;
    } else if (weapon_level == 1) {
        *(s16 *)(moby + 0x7C) = 1;
    }
    if (*(s32 *)(hero_003A70A8() + 0x25C4) == 1) hero_change_state(0x1D, 1);
    if (moby[0x42] == moby[0x43] && (moby[0x60] & 2)) {
        moby_anim_blend_flags(moby, 1, 0, 2, 0);
    }
    vec_rotate_by_matrix(&a, n60_muzzle_offset_first, moby + 0xC0);
    vec_add_ab(&a, &a, moby + 0x10);
    *(u128_t *)(pvars + 0x10) = a;
    vec_rotate_by_matrix(&b, n60_muzzle_offset_second, moby + 0xC0);
    vec_add_ab(&b, &b, moby + 0x10);
    *(u128_t *)(pvars + 0x20) = b;
    muzzle_a = pvars + 0x10;
    vec_set_length(pvars + 0x40, (Vec4 *)(moby + 0xD0), -20.0f);
    vec_set_length(pvars + 0x30, (Vec4 *)(*(u8 **)(hero_003A70A8() + 0x25C0) + 0xC0), 1.0f);
    if (D_L01_001DAFF0 != 0) {
        target = gun_target(muzzle_a, pvars + 0x30, 0.34906584f, 0.17453292f, 50.0f, 0.78539819f, 0.78539819f, 0);
    } else {
        target = gun_target(muzzle_a, pvars + 0x30, 0.052359879f, 0.10471976f, 35.0f, 0.78539819f, 0.78539819f, 0);
    }
    if (*(u8 **)(hero_003A70A8() + 0x1430) != 0) {
        *(u8 **)(hero_003A70A8() + 0xBD8) = *(u8 **)(hero_003A70A8() + 0x1430);
        target = *(u8 **)(hero_003A70A8() + 0x1430);
    }
    if (target != 0) {
        target_mark_draw(&c, target, 0);
        vec_sub_ba(pvars + 0x30, &c, pvars + 0x10);
        vec_set_length(pvars + 0x30, (Vec4 *)(pvars + 0x30), 20.0f);
        vec_add_ab(pvars, pvars + 0x30, &a);
        if (*(s32 *)(hero_003A70A8() + 0x25C4) != 0x1D && *(s32 *)(hero_003A70A8() + 0x16B0) == 0) {
            distance = vec_distance(camera_position, &c) / 150.0f;
            reticle_roll = angle_add(*(f32 *)(pvars + 0x5C), 0.034906585f);
            *(f32 *)(pvars + 0x5C) = reticle_roll;
            reticle_size = fabs_asm(0.9f - distance * 0.65f);
            reticle_marker_add(0, moby, 0xFF0FFF0F, &c, 0x26, -1, 4, reticle_size, -reticle_roll, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
            *(u8 **)(hero_003A70A8() + 0xBD8) = target;
        }
    }
    if (*(s16 *)(hero_003A70A8() + 0x2874) != 0 && *(s32 *)(hero_003A70A8() + 0x25C4) != 0x1D &&
        (*(s32 *)(hero_003A70A8() + 0x16B0) == 0 || *(s32 *)(hero_003A70A8() + 0x1430) != 0)) {
        vec_set_length(pvars + 0x30, (Vec4 *)(moby + 0xD0), -20.0f);
        vec_add_ab(pvars, pvars + 0x30, &a);
        *(s32 *)(hero_003A70A8() + 0x16D4) = 0;
        *(s32 *)(hero_003A70A8() + 0x16D8) = 0;
    } else if (*(s32 *)(hero_003A70A8() + 0x25C4) == 0x1D ||
               (*(s32 *)(hero_003A70A8() + 0x16B0) != 0 && *(s32 *)(hero_003A70A8() + 0x1430) == 0)) {
        vec_set_length(pvars + 0x30, (Vec4 *)camera_forward, 20.0f);
        vec_add_ba(pvars, pvars + 0x30, &a);
        reticle_marker_add(0, moby, crosshair_colour(0.99f, 150.0f), 0, 0x56, -1, 4, 0.75f, 0.0f, 90.0f, 0.5f, 0.5f, 40.0f, 40.0f);
        *(u8 **)(hero_003A70A8() + 0xBD8) = target;
    } else if (*(s32 *)(hero_003A70A8() + 0x25C4) == 0x1D ||
               (*(s32 *)(hero_003A70A8() + 0x16B0) != 0 && *(s32 *)(hero_003A70A8() + 0x1430) != 0)) {
        target_mark_draw(&c, target, 0);
        vec_sub_ba(pvars + 0x30, &c, pvars + 0x10);
        vec_set_length(pvars + 0x30, (Vec4 *)(pvars + 0x30), 20.0f);
        vec_add_ab(pvars, pvars + 0x30, &a);
        *(s32 *)(hero_003A70A8() + 0x16D4) = 0;
        *(s32 *)(hero_003A70A8() + 0x16D8) = 0;
    } else if (target == 0) {
        vec_set_length(pvars + 0x30, (Vec4 *)(*(u8 **)(hero_003A70A8() + 0x25C0) + 0xC0), 20.0f);
        vec_add_ab(pvars, pvars + 0x30, &a);
        *(s32 *)(hero_003A70A8() + 0x16D4) = 0;
        *(s32 *)(hero_003A70A8() + 0x16D8) = 0;
    }
    if ((hero_003A70A8()[0x25ED] == 0 && game_mode_current == 0 && *(s32 *)(hero_003A70A8() + 0x1220) >= 0x13 &&
         (*(s32 *)(hero_pad + 0x1A0) & *(s32 *)(hero_003A70A8() + 0x1210)) != 0) ||
        ((*(s32 *)(hero_pad + 0x1A0) & 8) != 0 && *(s32 *)(hero_003A70A8() + 0x25C4) == 0x1D)) {
        /* the same two statements in a do { } while (0) block as the matched twin
           `hydra_charge_glow` (src/levels/shared/L01_00322F80.c); rac2 precedent for the block as a
           scheduler barrier: src/core/00124568.c cd_shutdown */
        do {
            n60_fire_count = n60_fire_count + 1;
            *(s32 *)(pvars + 0x54) = 0x11;
        } while (0);
        if (timer_tick(&n60_fire_timer) != 0) {
            if (ammo_use(-1, 1) != 0) {
                hero_fire_anim(-1);
                n60_fire_sound_pending = 1;
                *(s32 *)(pvars + 0x58) = rumble_start(n60_fire_rumble, 0);
                vec_set_length((u8 *)&c, (Vec4 *)(pvars + 0x30), rand_range(60.0f, 80.0f) * 0.020000001f);
                moby_play_sound(3, 0, moby);
                f13 = 0.75f;
                if (target != 0) f13 = 0.0f;
                if (n60_muzzle_side != 0) {
                    n60_bullet_spawn(moby, pvars + 0x20, &c, 0x10000, n60_bullet_life, (weapon_table_l01 + item_weapon_rows[0x2F])->f6C, f13);
                    n60_muzzle_side = 0;
                } else {
                    n60_bullet_spawn(moby, pvars + 0x10, &c, 0x10000, n60_bullet_life, (weapon_table_l01 + item_weapon_rows[0x2F])->f6C, f13);
                    n60_muzzle_side = 1;
                }
                n60_fire_timer = 12;
                draw_callback_add(n60_muzzle_draw, moby);
                func_L01_003A78E8(moby);
            } else if ((*(s32 *)(hero_pad + 0x1A4) & *(s32 *)(hero_003A70A8() + 0x1210)) != 0 || n60_fire_sound_pending == 1) {
                moby_play_sound(4, 0, moby);
                n60_fire_sound_pending = 0;
            }
        }
    } else {
        s32 n;
        hero_fire_stop();
        n = *(s32 *)(pvars + 0x54);
        n60_fire_timer = 0;
        if (n <= 0) n60_fire_count = 0;
    }
    if (!((*(s32 *)(hero_pad + 0x1A0) & *(s32 *)(hero_003A70A8() + 0x1210)) != 0 && ammo_get(-1) != 0 &&
          hero_003A70A8()[0x25E9] != 0)) {
        if (*(s32 *)(pvars + 0x58) < 0) return;
        rumble_stop(*(s32 *)(pvars + 0x58), 0);
        *(s32 *)(pvars + 0x58) = -1;
    }
    if (*(s32 *)(pvars + 0x58) > 0) {
        if (rumble_step_active(*(s32 *)(pvars + 0x58) - 1, 0) == 0) {
            *(s32 *)(pvars + 0x58) = -1;
        }
    }
}
/* localdecomp:end func_L01_003A70A8 */

/* localdecomp:start func_L01_003A78E8 */
#include "vu0.h"
typedef int Q_003A78E8 __attribute__((mode(TI)));
typedef union { Q_003A78E8 q; f32 f[4]; } N60FlameVec;
__asm__(".extern D_L01_001DE360_003A78E8, 4");
extern s32 n60_muzzle_side_003A78E8;
__asm__(".extern D_L01_001DE340, 4");
extern s32 n60_bullet_life;
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern u8 *particle_type_textures[];
/* Spawns the N60's muzzle flame and glow particles at whichever muzzle fires this shot, stepping
   them forward along the gun. */
void func_L01_003A78E8(u8 *moby) {
    extern void vec_scale(void *, void *, f32);
    extern f32 rand_range_signed(f32, f32);
    extern s32 rand_below(s32);
    extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    N60FlameVec pos, offset, step, point;
    f32 spread, scale;
    s32 i, r;
    u8 *p;
    u8 *pvars = *(u8 **)(moby + 0x68);
    if (n60_muzzle_side_003A78E8) pos.q = *(Q_003A78E8 *)(pvars + 0x10);
    else pos.q = *(Q_003A78E8 *)(pvars + 0x20);
    vec_scale(&offset, moby + 0xD0, -0.1f);
    vec_add_ba(&pos, &pos, &offset);
    vec_scale(&step, moby + 0xE0, 0.15f);
    vec_add_ab(&pos, &pos, &step);
    vec_scale(&step, moby + 0xE0, -0.033333335f);
    if (n60_bullet_life) { spread = 0.15f; scale = 0.2f; }
    else { scale = 0.175f; spread = 0.1f; }
    for (i = 0; i < 9; i++) {
        point.f[0] = pos.f[0] + rand_range_signed(0.0f, spread);
        point.f[1] = pos.f[1] + rand_range_signed(0.0f, spread);
        point.f[2] = pos.f[2] + rand_range_signed(0.0f, spread);
        r = rand_below(255);
        particle_spawn_flame(&point, zero_vector, 3, 0x808080, r, 127, 127, scale * 210000.0f, scale * 210000.0f, 0.0f, 1);
        p = particle_spawn_flame(&pos, zero_vector, 3, 0x203080, r, 16, 16, 262500.0f, 262500.0f, 0.0f, 1);
        if (p) p[2] = *particle_type_textures[0xD4 / 4];
        vec_add_ab(&pos, &pos, &step);
    }
}
/* localdecomp:end func_L01_003A78E8 */

/* localdecomp:start func_L01_003A7B38 */
typedef struct {
    u8 pad_0[0x10];
    u8 muzzle_a[0x10];         /* 0x10: the muzzle when the flag is set */
    u8 muzzle_b[0x10];         /* 0x20: the muzzle otherwise */
    u8 pad_30[0x54 - 0x30];
    s32 timer;                 /* 0x54: the draw waits while it runs */
} N60MuzzleVars;
typedef struct {
    u8 pad_0[0x68];
    N60MuzzleVars *vars;
} N60MuzzleMoby;

extern s32 n60_muzzle_side;
__asm__(".extern D_L01_001DE360, 4");
extern s32 timer_tick(s32 *);
extern f32 rand_angle(void);
extern f32 rand_range(f32 a, f32 b);
extern void fx_billboard(void *p, s32 a, s32 b, s32 c, f32 d, f32 e, f32 f);

/* n60_muzzle_draw: the N60's muzzle for the frame of a shot: additive billboards of textures 49
   (twice, random rolls) and 11 (pushed 0.08 toward the camera), then a star of 65 at a roll of
   30-60 degrees */
void n60_muzzle_draw(N60MuzzleMoby *gun) {
    N60MuzzleVars *vars = gun->vars;
    if (timer_tick(&vars->timer))
        return;
    if (n60_muzzle_side) {
        fx_billboard(vars->muzzle_a, 0x31, 0x3F204090, 1, 0.6f, 0.0f, rand_angle());
        fx_billboard(vars->muzzle_a, 0x31, 0x3F204090, 1, 0.6f, 0.0f, rand_angle());
        fx_billboard(vars->muzzle_a, 0xB, 0x3F204090, 1, 0.6f, 0.0799999982118f, 0.0f);
        fx_billboard(vars->muzzle_a, 0x41, 0x3F909090, 1, 0.75f, 0.0f,
                      rand_range(30.0f, 60.0f) * 0.01745329238474369f);
    } else {
        fx_billboard(vars->muzzle_b, 0x31, 0x3F204090, 1, 0.6f, 0.0f, rand_angle());
        fx_billboard(vars->muzzle_b, 0x31, 0x3F204090, 1, 0.6f, 0.0f, rand_angle());
        fx_billboard(vars->muzzle_b, 0xB, 0x3F204090, 1, 0.6f, 0.0799999982118f, 0.0f);
        fx_billboard(vars->muzzle_b, 0x41, 0x3F909090, 1, 0.75f, 0.0f,
                      rand_range(30.0f, 60.0f) * 0.01745329238474369f);
    }
}
/* localdecomp:end func_L01_003A7B38 */

LINKER_REMNANT("asm/levels", func_L01_003A7D50);

/* localdecomp:start func_L01_003A7D70 */
extern void moby_mover_init(u8 *, u8 *);
extern void moby_mover_run(u8 *, u8 *);

/* Update routine for a moby that moves another moby: initializes it in state 0 and runs it in
   state 1. */
void moby_mover_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        moby_mover_init(moby, pvars);
        break;
    case 1:
        moby_mover_run(moby, pvars);
        break;
    }
}
/* localdecomp:end func_L01_003A7D70 */

/* localdecomp:start func_L01_003A7DC0 */
#include "vu0.h"
/* functional: high. Needs the file's vu0.h/S_3A9AC0m context */
__asm__(".extern D_L01_001E001C_003A7DC0, 16");
__asm__(".extern D_001D545C_003A7DC0, 4");
extern u8 *moby_array_003A7DC0;
extern s32 level_current_003A7DC0;
extern u8 progress_flags[];
extern u8 D_001BBB18[];
/* Initializes a mover: takes its target moby's position and rotation as the start pose and, if
   it was already triggered in the save data, jumps straight to the end pose. Then enters state
   1. */
void moby_mover_init(u8 *moby, u8 *pvars)
{
    extern void matrix_from_angles(void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern f32 angle_add(f32, f32);
    extern void mat3_from_euler_vu0(void *, void *);
    extern void moby_update_bounds_003A7DC0(u8 *);
    extern void moby_set_state(S_3A9AC0m *, int, int);
    vu0_v4 axis_step, offset, start_position;
    u8 *target;
    *(s32 *)(pvars+0x50)=-1;
    *(s32 *)(pvars+0x54)=-1;
    *(s32 *)(pvars+0x68)=0;
    *(s32 *)(pvars+0x6C)=0;
    *(s32 *)(pvars+0x60)=0;
    *(s32 *)(pvars+0x64)=0;
    matrix_from_angles(pvars+0x90,moby+0xF0);
    target=moby_array_003A7DC0+(*(s32 *)(pvars+8)<<8);
    *(vu0_q *)(pvars+0x70)=*(vu0_q *)(target+0x10);
    *(vu0_q *)(pvars+0x80)=*(vu0_q *)(target+0xF0);
    *(vu0_q *)(moby+0x10)=*(vu0_q *)(target+0x10);
    *(vu0_q *)(moby+0xF0)=*(vu0_q *)(target+0xF0);
    if(*(s32 *)(pvars+0xC)) {
        if ((moby[0xB0]!=255 && (*(u8 *)((moby[0xB0]+(level_current_003A7DC0<<4))+(s32)progress_flags) & 0x80)) ||
            (*(s32 *)(pvars+0x5C)!=-1 && D_001BBB18[*(s32 *)(pvars+0x5C)+(level_current_003A7DC0<<3)])) {
            *(s32 *)(pvars+0x68)=1;
            *(s32 *)(pvars+0)=-1;
            *(s32 *)(pvars+4)=-1;
            if(*(f32 *)(pvars+0x10)!=0 || *(f32 *)(pvars+0x14)!=0 || *(f32 *)(pvars+0x18)!=0) {
                vec_scale(&offset,pvars+0x90,*(f32 *)(pvars+0x10));
                vec_scale(&axis_step,pvars+0xA0,*(f32 *)(pvars+0x14));
                vec_add_ab(&offset, &offset, &axis_step);
                vec_scale(&axis_step,pvars+0xB0,*(f32 *)(pvars+0x18));
                __asm__("lqc2 $vf1, %3\n\tlqc2 $vf2, %0\n\tvadd.xyz $vf2, $vf2, $vf1\n\t"
                    "lqc2 $vf1, %4\n\tsqc2 $vf1, %1\n\tsqc2 $vf2, %0\n\t"
                    "lqc2 $vf1, %0\n\tlqc2 $vf2, %1\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %2"
                    : "+m"(offset), "=m"(start_position), "=m"(*(vu0_v4 *)(moby+0x10))
                    : "m"(axis_step), "m"(*(vu0_v4 *)(pvars+0x70)) : "vf1", "vf2");
                *(vu0_q *)(target+0x10)=*(vu0_q *)(moby+0x10);
            }
            if(*(f32 *)(pvars+0x28)!=0 || *(f32 *)(pvars+0x2C)!=0 || *(f32 *)(pvars+0x30)!=0) {
                *(f32 *)(moby+0xF0)=angle_add(*(f32 *)(pvars+0x80),*(f32 *)(pvars+0x28)*0.0174532924f);
                *(f32 *)(moby+0xF4)=angle_add(*(f32 *)(pvars+0x84),*(f32 *)(pvars+0x2C)*0.0174532924f);
                *(f32 *)(moby+0xF8)=angle_add(*(f32 *)(pvars+0x88),*(f32 *)(pvars+0x30)*0.0174532924f);
                mat3_from_euler_vu0(moby+0xC0,moby+0xF0);
                *(vu0_q *)(target+0xF0)=*(vu0_q *)(moby+0xF0);
                mat3_from_euler_vu0(target+0xC0,target+0xF0);
            }
            moby_update_bounds_003A7DC0(target);
        }
    }
    moby_set_state((S_3A9AC0m *)moby,1,-1);
}
/* localdecomp:end func_L01_003A7DC0 */

/* localdecomp:start func_L01_003A8048 */
extern s32 moby_is_triggered(void *);
extern s32 timer_tick(s32 *);
extern void level_l01_sound_play(s32, s32, void *, s32);
extern u8 *moby_array_veldin;
extern s32 level_current;
extern s32 moby_mover_switch_delay;
extern MoverSavedRecordView checkpoint_saved_record;
extern u8 moby_kill_counts[];

/* Works out whether the mover is activated (both linked mobys triggered, or a saved flag),
   applies the change after a delay with an optional effect call, and returns the current state.
   With saving enabled it also bumps the moby's saved counter while active. */
s32 moby_mover_update_activation(MobyMoverMoby *moby, MobyMoverVars *pvars) {
    s32 wanted = 1;
    if (pvars->x0 != -1) {
        if (!moby_is_triggered(moby_array_veldin + (pvars->x0 << 8))) wanted = 0;
    }
    if (pvars->x4 != -1) {
        if (!moby_is_triggered(moby_array_veldin + (pvars->x4 << 8))) wanted = 0;
    }
    if (pvars->xD4) {
        u16 h = moby->xB2;
        s32 b;
        if (checkpoint_saved_record.x464[(s16)h] || (b = moby_kill_counts[((s16)h >> 1) + (level_current << 10)], (h & 1) ? (b >> 4) & 7 : b & 7)) wanted = 1;
    }
    if (pvars->x68 != wanted) {
        if (pvars->x6C == 0) pvars->x6C = moby_mover_switch_delay;
        if (timer_tick(&pvars->x6C)) {
            s32 a, f;
            pvars->x68 = wanted;
            if (pvars->xC && wanted) {
                pvars->x0 = -1;
                pvars->x4 = -1;
            }
            if (wanted) {
                a = pvars->x40;
                if (a < 0) goto done;
                f = pvars->x48;
            } else {
                a = pvars->x44;
                if (a < 0) goto done;
                f = pvars->x4C;
            }
            if (f == 0) level_l01_sound_play(a, 0, moby_array_veldin + (pvars->x8 << 8), 0);
        }
    } else {
        pvars->x6C = 0;
    }
done:
    if (pvars->xD4 && wanted) {
        u16 h = moby->xB2;
        if (h & 1) {
            u8 *q = &moby_kill_counts[((s16)h >> 1) + (level_current << 10)];
            if (((*q >> 4) & 7) != 7) *q += 16;
        } else {
            u8 *q = &moby_kill_counts[((s16)h >> 1) + (level_current << 10)];
            if ((*q & 7) != 7) *q += 1;
        }
    }
    return pvars->x68;
}
/* localdecomp:end func_L01_003A8048 */

/* localdecomp:start func_L01_003A8288 */
extern u8 *moby_array_veldin;
extern u8 sound_slots_base[];
/* Stops the sound in slot id if it is still the one playing on this moby; -1 means none. */
static __inline__ void stop_003A8288(s32 id, u8 *moby) {
    extern void sound_stop(int);
    if (id != -1) {
        u8 *entry = sound_slots_base + (id << 7);
        if (*(u8 **)(entry + 0xDC) == moby && entry[0xD0]) sound_stop(id);
    }
}
/* Run state of a mover: eases its target moby toward the start or end pose (translation along
   three axes and rotation in degrees), moves it only when the pose changed, and starts or stops
   the movement sounds. */
void moby_mover_run(u8 *mover, u8 *pvars) {
    extern s32 moby_mover_update_activation(MobyMoverMoby *o, MobyMoverVars *p);
    extern void vec_scale(void *, void *, f32);
    extern f32 vec_length(void *);
    extern void approach_eased_speed(f32 *, f32, f32, f32, f32);
    extern void vec_set_length(u8 *, Vec4 *, f32);
    extern f32 vec_distance(void *, void *);
    extern f32 angle_add(f32, f32);
    extern void mat3_from_euler_vu0(void *, void *);
    extern f32 vec_distance_squared(void *, void *);
    extern void moby_update_bounds(void *);
    extern s32 sound_slot_active_for_moby(void *, s32);
    Vec4 vectors[5];
    u8 *target;
    Vec4 *origin, *position;
    s32 rotate, changed;
    f32 distance;
    vectors[0].q = *(u128_t *)(mover + 0x10);
    vectors[1].q = *(u128_t *)(mover + 0xF0);
    moby_mover_update_activation((MobyMoverMoby *)mover, (MobyMoverVars *)pvars);
    target = moby_array_veldin + (*(s32 *)(pvars + 8) << 8);
    if (*(f32 *)(pvars + 0x10) != 0.0f || *(f32 *)(pvars + 0x14) != 0.0f || *(f32 *)(pvars + 0x18) != 0.0f) {
        rotate = 1;
        if (*(f32 *)(pvars + 0x28) == 0.0f && *(f32 *)(pvars + 0x2C) == 0.0f) {
            rotate = 0;
            if (*(f32 *)(pvars + 0x30) != 0.0f) rotate = 1;
        }
        origin = (Vec4 *)(pvars + 0x70);
        vectors[2].q = origin->q;
        if (*(s32 *)(pvars + 0x68)) {
            vec_scale(&vectors[4], pvars + 0x90, *(f32 *)(pvars + 0x10));
            vec_add_ba(&vectors[2], &vectors[2], &vectors[4]);
            vec_scale(&vectors[4], pvars + 0xA0, *(f32 *)(pvars + 0x14));
            vec_add_ba(&vectors[2], &vectors[2], &vectors[4]);
            vec_scale(&vectors[4], pvars + 0xB0, *(f32 *)(pvars + 0x18));
            vec_add_ab(&vectors[2], &vectors[2], &vectors[4]);
        }
        position = (Vec4 *)(mover + 0x10);
        vec_sub_ba(&vectors[4], &vectors[2], position);
        distance = vec_length(&vectors[4]);
        approach_eased_speed((f32 *)(pvars + 0x60), distance, *(f32 *)(pvars + 0x20) * 0.0004000000189989805f, *(f32 *)(pvars + 0x24) * 0.0004000000189989805f, *(f32 *)(pvars + 0x1C) * 0.020000001415610313f);
        vec_set_length((u8 *)&vectors[4], &vectors[4], *(f32 *)(pvars + 0x60));
        vec_add_ab(position, position, &vectors[4]);
        if (rotate) {
            f32 length, fraction;
            vectors[4].f[0] = *(f32 *)(pvars + 0x10);
            vectors[4].f[1] = *(f32 *)(pvars + 0x14);
            vectors[4].f[2] = *(f32 *)(pvars + 0x18);
            length = vec_length(&vectors[4]);
            fraction = vec_distance(position, origin) / length;
            *(f32 *)(mover + 0xF0) = angle_add(*(f32 *)(pvars + 0x80), *(f32 *)(pvars + 0x28) * fraction * 0.01745329238474369f);
            *(f32 *)(mover + 0xF4) = angle_add(*(f32 *)(pvars + 0x84), *(f32 *)(pvars + 0x2C) * fraction * 0.01745329238474369f);
            *(f32 *)(mover + 0xF8) = angle_add(*(f32 *)(pvars + 0x88), *(f32 *)(pvars + 0x30) * fraction * 0.01745329238474369f);
            mat3_from_euler_vu0(mover + 0xC0, mover + 0xF0);
        }
    } else {
        rotate = 1;
        vectors[3].q = *(u128_t *)(pvars + 0x80);
        if (*(s32 *)(pvars + 0x68)) {
            vectors[3].f[0] += *(f32 *)(pvars + 0x28);
            vectors[3].f[1] += *(f32 *)(pvars + 0x2C);
            vectors[3].f[2] += *(f32 *)(pvars + 0x30);
        }
    }
    changed = 0;
    if (rotate && vec_distance_squared(&vectors[1], mover + 0xF0) > 3.0461741573617473e-08f) changed = 1;
    else if (vec_distance_squared(&vectors[0], mover + 0x10) > 1.0000001111620804e-06f) changed = 1;
    if (changed) {
        if (*(s16 *)(target + 0xAA) == 0x1C28 && !*(s32 *)(pvars + 0x58)) {
            s32 id = *(s32 *)(pvars + 0xD0);
            u8 *entry;
            if (id == -1 || (entry = sound_slots_base + (id << 7), *(u8 **)(entry + 0xDC) != target) || !entry[0xD0]) {
                *(s32 *)(pvars + 0xD0) = moby_play_sound(0, 4, target);
            }
        }
        *(u128_t *)(target + 0x10) = *(u128_t *)(mover + 0x10);
        if (rotate) {
            *(u128_t *)(target + 0xF0) = *(u128_t *)(mover + 0xF0);
            mat3_from_euler_vu0(target + 0xC0, target + 0xF0);
        }
        moby_update_bounds(target);
        if (*(unsigned long *)(pvars + 0x48) == 0) return;
        if (*(s32 *)(pvars + 0x68)) {
            if (*(s32 *)(pvars + 0x40) >= 0 && *(s32 *)(pvars + 0x48) && !sound_slot_active_for_moby(target, *(s32 *)(pvars + 0x50))) {
                *(s32 *)(pvars + 0x50) = moby_play_sound(*(s32 *)(pvars + 0x40), 4, target);
            }
            stop_003A8288(*(s32 *)(pvars + 0x54), target);
            *(s32 *)(pvars + 0x54) = -1;
        } else {
            if (*(s32 *)(pvars + 0x44) >= 0 && *(s32 *)(pvars + 0x4C) && !sound_slot_active_for_moby(target, *(s32 *)(pvars + 0x54))) {
                *(s32 *)(pvars + 0x54) = moby_play_sound(*(s32 *)(pvars + 0x44), 4, target);
            }
            stop_003A8288(*(s32 *)(pvars + 0x50), target);
            *(s32 *)(pvars + 0x50) = -1;
        }
    } else {
        stop_003A8288(*(s32 *)(pvars + 0x54), target);
        *(s32 *)(pvars + 0x54) = -1;
        stop_003A8288(*(s32 *)(pvars + 0x50), target);
        *(s32 *)(pvars + 0x50) = -1;
        stop_003A8288(*(s32 *)(pvars + 0xD0), target);
        *(s32 *)(pvars + 0xD0) = -1;
    }
}
/* localdecomp:end func_L01_003A8288 */

/* localdecomp:start func_L01_003A8850 */
#include "vu0.h"
typedef struct {
    u8 header[0x40];
    s32 colors[4];
    f32 uv[8];
    u8 pad70[0x20];
} MuzzleFlashQuad;
extern s32 D_L01_001DBCA0;
__asm__(".extern D_L01_001DBCA0, 16");
extern u8 hero_gravity_down[];
extern Vec4 billboard_quad_corners[];
/* Draws the muzzle flash: two textured quads facing along the moby's forward direction, with
   size and alpha chosen by its frame count. */
void muzzle_flash_draw(MuzzleFlashMoby *flash) {
    extern void fx_quad_setup(void *, s32, s32, s32);
    extern s32 colour_from_floats(f32, f32, f32, f32);
    extern void vec_set_length(u8 *, Vec4 *, f32);
    extern void vec3_cross(u8 *, u8 *, u8 *);
    extern void vec_rotate_axis(void *, void *, void *, f32);
    extern void mat3_from_euler_vu0(void *, void *);
    extern void matrix_multiply(void *, void *, void *);
    extern void vec_scale(void *, void *, f32);
    extern void vec4_transform(void *, void *, void *);
    extern void fx_quad_draw(void *, s32, s32);
    extern f32 rand_angle(void);
    MuzzleFlashQuad quad;
    Vec4 basis[3];
    Vec4 pos;
    Vec4 temp;
    Vec4 rotation[3];
    Vec4 *out;
    Vec4 *corners;
    u8 *moby = (u8 *)flash;
    f32 angle;
    f32 scale;
    f32 alpha;
    s32 color;
    s32 i;
    s32 j;
    D_L01_001DBCA0 |= 1;
    fx_quad_setup(&quad, 0x3F, 1, 0x80);
    angle = 0.0f;
    alpha = 223.0f;
    scale = 0.8f;
    switch (flash->timer) {
    case 1: alpha = 239.0f; scale = 0.4f; break;
    case 3: alpha = 127.0f; scale = 1.0f; break;
    case 4: alpha = 127.0f; scale = 0.75f; break;
    case 2:
    case 5: alpha = 175.0f; scale = 0.8f; break;
    }
    scale *= *(f32 *)(moby + 0x1C);
    color = colour_from_floats(128.0f,128.0f,128.0f,alpha);
    quad.colors[3] = color;
    quad.colors[2] = color;
    quad.colors[1] = color;
    quad.colors[0] = color;
    quad.uv[0] = 0.0f;
    quad.uv[1] = 0.0f;
    quad.uv[2] = 0.0f;
    quad.uv[3] = 1.0f;
    quad.uv[4] = 1.0f;
    quad.uv[5] = 0.0f;
    quad.uv[6] = 1.0f;
    quad.uv[7] = 1.0f;
    pos = *(Vec4 *)(moby + 0x10);
    basis[0] = *(Vec4 *)(moby + 0xC0);
    vec_set_length((u8 *)&basis[0], &basis[0], 1.0f);
    vec3_cross((u8 *)&basis[1], (u8 *)&basis[0], hero_gravity_down);
    vec_set_length((u8 *)&basis[1], &basis[1], 1.0f);
    vec3_cross((u8 *)&basis[2], (u8 *)&basis[1], (u8 *)&basis[0]);
    vec_rotate_axis(&basis[0], &basis[0], &basis[2], 1.5707964f);
    vec_rotate_axis(&basis[1], &basis[1], &basis[2], 1.5707964f);
    if (angle != 0.0f) {
        temp.q = 0;
        temp.f[0] = angle;
        mat3_from_euler_vu0(rotation, &temp);
        matrix_multiply(basis, basis, rotation);
    }
    vec_scale(&temp, &basis[1], scale * -1.75f);
    vec_add_ab(&pos, &pos, &temp);
    out = (Vec4 *)&quad;
    corners = billboard_quad_corners;
    i = 3;
    do {
        vec_scale(out, corners, scale + scale);
        corners++;
        vec4_transform(out, out, basis);
        out++;
    } while (--i >= 0);
    fx_quad_draw(&quad, 0, 0);
    angle = rand_angle();
    fx_quad_setup(&quad, 0x41, 1, 0x80);
    pos = *(Vec4 *)(moby + 0x10);
    basis[0] = *(Vec4 *)(moby + 0xC0);
    vec_set_length((u8 *)&basis[0], &basis[0], 1.0f);
    vec3_cross((u8 *)&basis[1], (u8 *)&basis[0], hero_gravity_down);
    vec_set_length((u8 *)&basis[1], &basis[1], 1.0f);
    vec3_cross((u8 *)&basis[2], (u8 *)&basis[1], (u8 *)&basis[0]);
    if (angle != 0.0f) {
        temp.q = 0;
        temp.f[0] = angle;
        mat3_from_euler_vu0(rotation, &temp);
        matrix_multiply(basis, basis, rotation);
    }
    vec_scale(&temp, &basis[0], 0.1f);
    vec_add_ab(&pos, &pos, &temp);
    out = (Vec4 *)&quad;
    j = 3;
    do {
        vec_scale(out, &billboard_quad_corners[3 - j], scale * 1.8f);
        j--;
        vec4_transform(out, out, basis);
        out++;
    } while (j >= 0);
    fx_quad_draw(&quad, 0, 0);
}
/* localdecomp:end func_L01_003A8850 */

/* localdecomp:start func_L01_003A8C98 */
extern void moby_remove(TyhrranoidSaucerMoby *);

extern void muzzle_flash_draw(MuzzleFlashMoby *);
extern void draw_callback2_add(void (*)(MuzzleFlashMoby *), MuzzleFlashMoby *);

/* Update of the muzzle flash: counts frames, queues its draw and removes it after six frames. */
void muzzle_flash_update(MuzzleFlashMoby *flash) {
    flash->timer++;
    draw_callback2_add(muzzle_flash_draw, flash);
    if (flash->timer >= 7) {
        ((void (*)(MuzzleFlashMoby *))moby_remove)(flash);
    }
}
/* localdecomp:end func_L01_003A8C98 */

/* localdecomp:start func_L01_003A8CF0 */

extern u8 hero_gravity_down[];
extern u8 *moby_spawn(s32, s32);
extern void vec_set_length(u8 *, Vec4 *, f32);
extern void vec3_cross(u8 *, u8 *, u8 *);

/* Spawns a muzzle flash (class 0x18F3) for parent at the given position and scale, oriented
   along direction, or with the parent's orientation if direction is zero. Returns the new moby,
   or 0. */
u8 *muzzle_flash_spawn(u8 *parent, Vec4 *position, Vec4 *direction, f32 scale)
{
    Vec4 position_copy;
    Vec4 direction_copy;
    u8 *flash;
    Vec4 *direction_ptr = &direction_copy;

    position_copy = *position;
    direction_copy = *direction;
    flash = moby_spawn(6387, 128);
    if (flash != 0) {
        flash[48] = 255;
        *(s16 *)(flash + 50) = 255;
        flash[49] = 1;
        flash[32] = 0;
        *(u8 **)(flash + 184) = parent;
        *(u128_t *)(flash + 16) = position_copy.q;
        *(u16 *)(flash + 52) |= 0x100;
        *(f32 *)(*(u8 **)(flash + 104) + 16) = scale;
        *(f32 *)(flash + 28) = scale;
        if (direction_ptr->f[0] != 0.0f || direction_ptr->f[1] != 0.0f || direction_ptr->f[2] != 0.0f) {
            vec_set_length(flash + 192, direction_ptr, 1.0f);
            vec3_cross(flash + 208, flash + 192, hero_gravity_down);
            vec_set_length(flash + 208, (Vec4 *)(flash + 208), 1.0f);
            vec3_cross(flash + 224, flash + 208, flash + 192);
        } else {
            *(u128_t *)(flash + 192) = *(u128_t *)(parent + 192);
            *(u128_t *)(flash + 208) = *(u128_t *)(parent + 208);
            *(u128_t *)(flash + 224) = *(u128_t *)(parent + 224);
        }
    }
    return flash;
}
/* localdecomp:end func_L01_003A8CF0 */

/* localdecomp:start func_L01_003A8E50 */
typedef struct { u8 pad[0x18]; u8 b18,b19; u16 h1A; u8 tail[0x14]; } SaucerShotDamageInfo;
extern u8 *coll_hit_moby[];
/* Update of the saucer's shot: spins two particle trails around its path, moves it and tests for
   hits, damaging what it strikes. After 240 frames it expires with a blast; state 1 explodes and
   removes it. */
void tyhrranoid_saucer_shot_update(u8 *shot) {
    extern s32 ball_damage_pushed(void *,f32,void *,s32,f32,f32,s32,s32,s32);
    extern void moby_set_state(S_3A9AC0m *,int,int);
    extern f32 fast_cos(f32);
    extern f32 fast_sin(f32);
    extern void particle_spawn_drift(void *,void *,s32,s32,s32,s32,s32,s32,f32);
    extern void damage_info_fill(void *,void *,s32,f32,void *);
    extern void moby_list_coll_on(void);
    extern void moby_list_coll_off(void);
    extern s32 coll_line(void *,void *,s32,void *,void *);
    extern void vec_scale(void *,void *,f32);
    extern void ball_damage(void *,s32,void *,void *,f32);
    extern s32 explosion_spawn(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    extern void tyhrranoid_saucer_shot_draw(u8 *);
    extern void draw_callback_add(void (*)(u8 *),u8 *);
    Vec4 pos, direction, up, side, end;
    u8 *position;
    Vec4 *effect;
    SaucerShotDamageInfo hit;
    Vec4 impulse;
    SaucerShotDamageInfo hit2;
    Vec4 tmp1,tmp2;
    SaucerShotVars *pvars=*(SaucerShotVars **)(shot+0x68);
    f32 spin_x,spin_y;
    s32 hit_something;
    u8 *other;
    if (++pvars->f18>240) {
        ball_damage_pushed(shot,0.6f,shot+0x10,0x10001,pvars->f14,0.0f,0,1,0);
        moby_set_state((S_3A9AC0m *)shot,1,-1);
    }
    direction.q=pvars->q0;
    qzero(&up);
    up.f[2]=1.0f;
    vec3_cross((u8 *)&side,(u8 *)&up,(u8 *)&direction);
    vec_set_length((u8 *)&side,&side,1.0f);
    position=shot+0x10;
    effect=&pos;
    qzero(&pos);
    spin_x=fast_cos(pvars->f20)*0.25f;
    spin_y=fast_sin(pvars->f20)*0.25f;
    vec_set_length((u8 *)&side,&side,spin_x);
    vec_set_length((u8 *)&up,&up,spin_y);
    {
        vu0_q qa, qb, qr, qc;
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(up));
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(pos));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(shot+0x10)));
        __asm__("sqc2 %1, %0" : "=m"(tmp1) : "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(pos) : "j"(qa));
    }
    vec_add_ba(&pos,&pos,&side);
    vec_add_ba(&pos,&pos,&tmp1);
    particle_spawn_drift(effect,zero_vector,0x60202080,16,0,0,64,0,0.75f);
    qzero(&up);qzero(&pos);
    up.f[2]=1.0f;
    vec3_cross((u8 *)&side,(u8 *)&up,(u8 *)&direction);
    vec_set_length((u8 *)&side,&side,1.0f);
    vec_set_length((u8 *)&side,&side,-spin_x);
    vec_set_length((u8 *)&up,&up,-spin_y);
    {
        vu0_q qa, qb, qr, qc;
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(up));
        __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(pos));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
        __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(*(vu0_v4 *)(shot+0x10)));
        __asm__("sqc2 %1, %0" : "=m"(tmp2) : "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(pos) : "j"(qa));
    }
    vec_add_ba(&pos,&pos,&side);
    vec_add_ab(&pos,&pos,&tmp2);
    particle_spawn_drift(effect,zero_vector,0x60202080,16,0,0,64,0,0.75f);
    pvars->f20-=0.25f;
    if(pvars->f20 < -3.1415927410125732f) pvars->f20=3.1415927410125732f;
    switch(shot[0x20]) {
    case 0:
    vec_add_ba(&end,(Vec4 *)(shot+0x10),(Vec4 *)pvars);
        damage_info_fill(&hit,shot,(s32)((Vec4 *)pvars)->f[3],pvars->f14,pvars);
        hit.h1A=*(u16 *)(shot+0xAA);
        moby_list_coll_on();
        hit_something=coll_line(position,&end,0,shot,&hit);
        if(hit_something) {
            other=coll_hit_moby[0];
            if(other && *(s16 *)(other+0xAA)==0x186D && other[0x20]!=2 && other[0x20]!=5) other[0x20]=4;
        }
        moby_list_coll_off();
        if(hit_something) {
            if(coll_hit_moby[0]) {
                if(coll_hit_moby[0]==pvars->parent) goto keep_moving;
                impulse.q=pvars->q0;
                vec_scale(&impulse,&impulse,1.5f);
                impulse.f[2]=1.0f;
                impulse.f[3]=5627.9248046875f;
                damage_info_fill(&hit2,shot,(s32)((Vec4 *)pvars)->f[3],pvars->f14,&impulse);
                hit2.b19=1;hit2.h1A=*(u16 *)(shot+0xAA);hit2.b18=0;
                ball_damage(shot+0x10,0,shot,&hit2,0.6f);
                moby_set_state((S_3A9AC0m *)shot,1,-1);
                return;
            } else {
                impulse.q=pvars->q0;
                vec_scale(&impulse,&impulse,3.0f);
                impulse.f[2]=1.0f;
                impulse.f[3]=5627.9248046875f;
                damage_info_fill(&hit2,shot,(s32)((Vec4 *)pvars)->f[3],pvars->f14,&impulse);
                hit2.b19=1;hit2.h1A=*(u16 *)(shot+0xAA);hit2.b18=0;
                ball_damage(shot+0x10,0,shot,&hit2,0.6f);
                moby_set_state((S_3A9AC0m *)shot,1,-1);
                return;
            }
        }
keep_moving:
        *(u128_t *)(shot+0x10)=end.q;
        vec_scale(&impulse,pvars,-0.5f);
        break;
    case 1:
        explosion_spawn(position,0,10,10,10,10,10,0,0.25f,0.0f,0.0f,2.0f,
            0,1,0,0,0,0,0x1010000,0,0x388EF7,0x63F7,0x407FFF,0x20FF,0x8FFF,0x3064FF,0x7F60A0FF,0x280000FF,0x3064FF,0);
        moby_remove((TyhrranoidSaucerMoby *)shot);
        return;
    }
    draw_callback_add(tyhrranoid_saucer_shot_draw,shot);
}
/* localdecomp:end func_L01_003A8E50 */

/* localdecomp:start func_L01_003A93A0 */


extern u8 *moby_spawn(int, int);
extern f32 rand_angle(void);
extern void mat3_from_euler_vu0(void *, void *);

/* Spawns a Tyhrranoid saucer shot at pos with velocity a, carrying damage f and damage flags n,
   facing as the parent does. Returns the new moby, or 0. */
u8 *tyhrranoid_saucer_shot_spawn(u8 *parent, s128_3A7C18 *velocity, s128_3A7C18 *position, int damage_flags, f32 damage) {
    u8 *shot = moby_spawn(6390, 128);
    SaucerShotVars *pvars;

    if (shot != 0) {
        shot[0x30] = 0xFF;
        *(s16 *)(shot + 0x32) = 0xFF;
        shot[0x31] = 1;
        shot[0x20] = 0;
        pvars = *(SaucerShotVars **)(shot + 0x68);
        *(long *)(shot + 0x38) = *(long *)(parent + 0x38);
        *(s128_3A7C18 *)(shot + 0x10) = *position;
        pvars->q0 = *velocity;
        pvars->f14 = damage;
        pvars->parent = parent;
        pvars->f20 = rand_angle();
        *(u16 *)(shot + 0x34) |= 0x208;
        *(f32 *)((u8 *)pvars + 0xC) = (f32)damage_flags;
        *(s128_3A7C18 *)(shot + 0xF0) = *(s128_3A7C18 *)(parent + 0xF0);
        mat3_from_euler_vu0(shot + 0xC0, shot + 0xF0);
        shot[0x23] = 0x80;
        *(u16 *)(shot + 0x34) |= 0x100;
        pvars->f18 = 0;
    }
    return shot;
}
/* localdecomp:end func_L01_003A93A0 */

/* localdecomp:start func_L01_003A94A8 */
#include "vu0.h"
typedef struct {
    Vec4 v[4];
    s32 color[4];
    f32 uv[8];
    long zero, texture, clamp, primitive;
} SaucerShotQuadPacket;
extern u8 camera_position[];
extern const f32 effectUV_003A94A8[4][2] __asm__("D_L01_001DE378") __attribute__((section(".sdata")));
/* Draw the glow and two textured quads, scrolling U in the second pass. */
void tyhrranoid_saucer_shot_draw(u8 *shot) {
    extern void vec3_cross(u8 *, u8 *, u8 *);
    extern f32 rand_range_signed(f32, f32);
    extern long fx_tex0(s32);
    extern void fx_quad_draw(void *, f32 *, s32);
    Vec4 origin;
    SaucerShotQuadPacket packet;
    Vec4 sideA, sideB, axis, endpoint, vertex, offsetVertex;
    u8 *pvars;
    f32 scale;
    s32 i;
    s32 j;
    f32 *textureU, *textureV;

    origin = *(Vec4 *)(shot + 0x10);
    pvars = *(u8 **)(shot + 0x68);
    fx_billboard(&origin, 0x41, 0x40206080, 1, 0.75f, 0.01f, rand_angle());
    vec_set_length((u8 *)&endpoint, (Vec4 *)pvars, -3.0f);
    vec_add_ab(&endpoint, &origin, &endpoint);
    scale = rand_range_signed(0.0f, 0.2f);
    vec_sub_ba(&axis, &origin, &endpoint);

    vec_sub_ab(&sideA, &origin, camera_position);
    vec_sub_ab(&sideB, &endpoint, camera_position);
    vec3_cross((u8 *)&sideA, (u8 *)&sideA, (u8 *)&axis);
    vec_set_length((u8 *)&sideA, &sideA, scale + 0.75f);
    vec3_cross((u8 *)&sideB, (u8 *)&sideB, (u8 *)&axis);
    vec_set_length((u8 *)&sideB, &sideB, scale + 0.75f);
    packet.texture = fx_tex0(0x3F);
    packet.clamp = 0xFF9000000260L;
    packet.primitive = 0x8000000048L;
    packet.zero = 0;
    packet.color[0] = packet.color[1] = packet.color[2] = packet.color[3] = 0x50206080;
    {
        textureU = &packet.uv[0];
        textureV = &packet.uv[1];
        for (i = 0; i < 4; i++) {
            textureU[i * 2] = effectUV_003A94A8[i][0];
            textureV[i * 2] = effectUV_003A94A8[i][1];
        }
    }
    /* The packet receives a copy of the vertex written by the VU. */
    vec_sub_ab(&offsetVertex, &endpoint, &sideA);
    vertex = offsetVertex;
    packet.v[0] = vertex;
    vec_add_ab(&offsetVertex, &endpoint, &sideA);
    vertex = offsetVertex;
    packet.v[1] = vertex;
    vec_sub_ab(&offsetVertex, &origin, &sideB);
    vertex = offsetVertex;
    packet.v[2] = vertex;
    vec_add_ab(&offsetVertex, &origin, &sideB);
    vertex = offsetVertex;
    packet.v[3] = vertex;
    fx_quad_draw(&packet, 0, 0);
    *(f32 *)(pvars + 0x1C) += 0.15f;
    if (*(f32 *)(pvars + 0x1C) >= 4.0f)
        *(f32 *)(pvars + 0x1C) -= 4.0f;
    vec_sub_ba(&axis, &origin, &endpoint);

    vec_sub_ba(&sideA, &origin, camera_position);
    vec_sub_ab(&sideB, &endpoint, camera_position);
    vec3_cross((u8 *)&sideA, (u8 *)&sideA, (u8 *)&axis);
    vec_set_length((u8 *)&sideA, &sideA, 0.15f);
    vec3_cross((u8 *)&sideB, (u8 *)&sideB, (u8 *)&axis);
    vec_set_length((u8 *)&sideB, &sideB, 0.4f);
    packet.texture = fx_tex0(0x3D);
    packet.clamp = 0xFF9000000260L;
    packet.primitive = 0x8000000048L;
    packet.zero = 0;
    packet.color[0] = packet.color[1] = packet.color[2] = packet.color[3] = 0x80202080;
    {
        for (j = 0; j < 4; j++) {
            f32 scroll = *(f32 *)(pvars + 0x1C);
            textureU[j * 2] = effectUV_003A94A8[j][0] + scroll;
            textureV[j * 2] = effectUV_003A94A8[j][1];
        }
    }
    vec_sub_ab(&offsetVertex, &endpoint, &sideA);
    vertex = offsetVertex;
    packet.v[0] = vertex;
    vec_add_ab(&offsetVertex, &endpoint, &sideA);
    vertex = offsetVertex;
    packet.v[1] = vertex;
    vec_sub_ab(&offsetVertex, &origin, &sideB);
    vertex = offsetVertex;
    packet.v[2] = vertex;
    vec_add_ab(&offsetVertex, &origin, &sideB);
    vertex = offsetVertex;
    packet.v[3] = vertex;
    fx_quad_draw(&packet, 0, 0);
}
/* localdecomp:end func_L01_003A94A8 */

/* localdecomp:start func_L01_003A9928 */
/* Sets bit 1 of the moby's flags at +0x34. */
void func_L01_003A9928(u8 *moby) {
    *(u16 *)(moby + 52) |= 2;
}
/* localdecomp:end func_L01_003A9928 */

/* localdecomp:start func_L01_003A9938 */
/* Sets bit 1 of the moby's flags at +0x34. */
void func_L01_003A9938(void *moby) {
    *(u16 *)((u8 *)moby + 0x34) = (u16) ((*(u16 *)((u8 *)moby + 0x34)) | 2);
}
/* localdecomp:end func_L01_003A9938 */

/* localdecomp:start func_L01_003A9948 */
/* Sets bit 1 of the moby's flags at +0x34. */
void func_L01_003A9948(void *moby) {
    *(u16 *)((u8 *)moby + 0x34) = (u16) ((*(u16 *)((u8 *)moby + 0x34)) | 2);
}
/* localdecomp:end func_L01_003A9948 */

/* localdecomp:start func_L01_003A9958 */
/* Sets bit 1 of the moby's flags at +0x34. */
void func_L01_003A9958(void *moby) {
    *(u16 *)((u8 *)moby + 0x34) = (u16) ((*(u16 *)((u8 *)moby + 0x34)) | 2);
}
/* localdecomp:end func_L01_003A9958 */

/* localdecomp:start func_L01_003A9968 */
/* Sets bit 1 of the moby's flags at +0x34. */
void func_L01_003A9968(void *moby) {
    *(u16 *)((u8 *)moby + 0x34) = (u16) ((*(u16 *)((u8 *)moby + 0x34)) | 2);
}
/* localdecomp:end func_L01_003A9968 */

/* localdecomp:start func_L01_003A9978 */
#include "vu0.h"
typedef struct { u8 pad[0x1A]; u16 h1A; u8 tail[0x14]; } MechaBeamDamageInfo;
typedef struct { u8 pad[0x25C0]; u8 *moby; } MechaBeamHeroView;
typedef struct { u8 pad00[0x18]; u8 *moby; u8 pad1C[4]; vu0_v4 pos; u8 pad30[0x10]; vu0_v4 normal; } MechaBeamCollResult;
extern u8 hero[];
extern u8 coll_result[];

/* Line test from a to b with moby-list collision on. If it hits a shield moby (class 0x186D)
   that is not in state 2 or 5, sets the shield's state to 4. Returns the test's result. */
static __inline__ s32 trace_003A9978(void *a, void *b, s32 mask, void *par, void *hit)
{
    extern void moby_list_coll_on(void);
    extern void moby_list_coll_off(void);
    extern s32 coll_line(void *, void *, s32, void *, void *);
    s32 r;
    u8 *t;

    moby_list_coll_on();
    r = coll_line(a, b, mask, par, hit);
    if (r != 0) {
        t = *(u8 **)(coll_result + 0x18);
        if (t != 0 && *(s16 *)(t + 0xAA) == 0x186D && t[0x20] != 2 && t[0x20] != 5) {
            t[0x20] = 4;
        }
    }
    moby_list_coll_off();
    return r;
}

/* Update of a beam shot: grows its width and later fades it, extends it from the muzzle, stops
   it at what it hits and damages that, then sprays sparks at the tip and queues the beam's draw. */
void mecha_beam_update(u8 *beam)
{
    extern s32 refractor_clip_segment(void *, void *, void *, void *);
    extern void refractor_set_incoming_beam(void *, s32, s32, void *, void *, s32);
    extern void refractor_power_beam(void *, f32);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern s32 refractor_is_deployed(void);
    extern f32 vec_length_xy(void *);
    extern void approach_float(f32 *, f32, f32);
    extern void rand_direction(void *, f32, f32);
    extern f32 rand_range_signed(f32, f32);
    extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
    extern void draw_callback_add(void (*)(u8 *), u8 *);
    extern void mecha_beam_draw(u8 *);
    vu0_v4 pos;
    vu0_q qa, qb, qr;
    vu0_v4 dir;
    vu0_v4 scratch;
    MechaBeamDamageInfo hit;
    u8 *pvars;
    u8 *o;
    u8 *ratchet;
    s32 lifetime;
    s32 flags;
    s32 hit_something;
    s32 i;
    s32 r;
    s32 c1, c2;
    f32 width;
    f32 width_now;
    u8 *particle;
    MechaBeamCollResult *e;

    *(u16 *)(beam + 0x96) = *(u16 *)(beam + 0x96) + 1;
    lifetime = 30;
    pvars = *(u8 **)(beam + 0x68);
    if (*(f32 *)(pvars + 0x30) < 2.0f) {
        lifetime = 20;
    }
    if (lifetime < *(u16 *)(beam + 0x96)) {
        f32 down = *(f32 *)(pvars + 0x1C);
        down -= 0.015f;
        *(f32 *)(pvars + 0x1C) = down;
        if (down <= 0.0f) {
            moby_set_state((S_3A9AC0m *)beam, 1, -1);
        }
    } else {
        width = *(f32 *)(pvars + 0x1C);
        width += 0.015f;
        *(f32 *)(pvars + 0x1C) = width;
        if (0.4f < width) {
            *(f32 *)(pvars + 0x1C) = 0.4f;
        }
    }
    width_now = *(f32 *)(pvars + 0x1C);
    switch (beam[0x20]) {
    case 0:
        __asm__ __volatile__("lqc2 %0, %2\n\tlqc2 %1, %3" : "=j"(qa), "=j"(qb) : "m"(*(vu0_v4 *)(pvars + 0x10)), "m"(*(vu0_v4 *)pvars));
        __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(qa), "j"(qb));
        __asm__("sqc2 %1, %0" : "=m"(pos) : "j"(qr));
        if (refractor_clip_segment(pvars + 0x20, &pos, &dir, &scratch) != 0) {
            pos = dir;
            refractor_set_incoming_beam(beam, 0, 1, pvars + 0x20, &dir, 0x2F2020FF);
            o = (u8 *)moby_damage_record(*(u8 **)(beam + 0xB8));
            refractor_power_beam(beam, (f32)o[0x16]);
        } else {
            refractor_set_incoming_beam(beam, 0, 0, zero_vector, zero_vector, 0x2F2020FF);
        }
        flags = 1;
        o = (u8 *)moby_damage_record(*(u8 **)(beam + 0xB8));
        if (o != 0 && o[0x2F] != 0) {
            flags = 0x10000;
        }
        damage_info_fill(&hit, beam, flags, *(f32 *)(pvars + 0x30), pvars);
        hit.h1A = *(u16 *)(beam + 0xAA);
        if (refractor_is_deployed() != 0) {
            *(s32 *)(((MechaBeamHeroView *)hero)->moby + 0x98) = 0;
        }
        hit_something = trace_003A9978(pvars + 0x20, pvars + 0x10, 0x10, *(u8 **)(beam + 0xB8), &hit);
        ratchet = ((MechaBeamHeroView *)hero)->moby;
        *(s32 *)(ratchet + 0x98) = *(s32 *)(*(u8 **)(ratchet + 0x24) + 0x10);
        if (hit_something != 0 && ((MechaBeamCollResult *)coll_result)->moby != 0) {
            hit_something = trace_003A9978(pvars + 0x20, pvars + 0x10, 0x12, *(u8 **)(beam + 0xB8), 0);
        }
        if (*(u8 **)(beam + 0xB8) != 0) {
            o = (u8 *)moby_damage_record(*(u8 **)(beam + 0xB8));
            if (o != 0 && o[0x2F] == 0) {
                damage_info_fill(&hit, beam, 0x10000, *(f32 *)(pvars + 0x30) * 0.25f, pvars);
                hit.h1A = *(u16 *)(beam + 0xAA);
                trace_003A9978(pvars + 0x20, pvars + 0x10, 0x10, *(u8 **)(beam + 0xB8), &hit);
            }
        }
        if (hit_something != 0) {
            e = (MechaBeamCollResult *)coll_result;
            if (fast_atan2(e->normal.z, vec_length_xy(&e->normal)) < 0.43633232f) {
                approach_float(&pos.z, e->pos.z, 0.5f);
            } else {
                pos = e->pos;
            }
        }
        *(vu0_v4 *)(pvars + 0x10) = pos;
        *(f32 *)(pvars + 0x1C) = width_now;
        break;
    case 1:
        refractor_set_incoming_beam(beam, 0, 0, zero_vector, zero_vector, 0x2F2020FF);
        moby_remove((TyhrranoidSaucerMoby *)beam);
        return;
    }
    pos = *(vu0_v4 *)(pvars + 0x10);
    pos.z -= *(f32 *)(pvars + 0x1C) * 0.5f;
    for (i = 1; i >= 0; i--) {
        c1 = 0x202080;
        c2 = 0x2040DD;
        if (*(f32 *)(pvars + 0xC) != 0.0f && level_current == 1) {
            c1 = 0x208020;
            c2 = 0x20DD40;
        }
        rand_direction(&dir, 0.20000002f, 0.26000002f);
        if (dir.z < 0.0f) {
            dir.z = -dir.z;
        }
        r = (s32)rand_range_signed(2.0f, 5.0f);
        particle = particle_spawn_sprite(&pos, &dir, 8, c1, r, 0x7F, 0x7F, rand_range(0.6f, 1.0f) * 210000.0f, 2100.0f, 0.00584f, 6);
        if (particle != 0) {
            particle[2] = *particle_type_textures[0xD4 / 4];
        }
        r = (s32)rand_range_signed(2.0f, 5.0f);
        particle = particle_spawn_sprite(&pos, &dir, 8, c2, r, 0x30, 0x30, rand_range(0.6f, 1.0f) * 210000.0f * 3.0f, 4200.0f, 0.00584f, 0);
        if (particle != 0) {
            particle[2] = *particle_type_textures[0xD4 / 4];
        }
    }
    draw_callback_add(mecha_beam_draw, beam);
}
/* localdecomp:end func_L01_003A9978 */

/* localdecomp:start func_L01_003AA018 */
#include "vu0.h"
/* Spawns a beam (class 0x1939) at position with velocity a, carrying the given damage. Returns
   the new moby, or 0. */
u8 *mecha_beam_spawn(u8 *parent, u128_t *velocity, u128_t *position, s32 variant, f32 damage) {
    extern u8 *moby_spawn(s32, s32);
    u8 *beam = moby_spawn(6457, 128);
    u8 *pvars;
    f32 tenth;
    if (beam != 0) {
        beam[0x30] = 255;
        *(s16 *)(beam + 0x32) = 255;
        beam[0x31] = 1;
        beam[0x20] = 0;
        pvars = *(u8 **)(beam + 0x68);
        tenth = 0.1f;
        *(long *)(beam + 0x38) = *(long *)(parent + 0x38);
        *(u128_t *)(beam + 0x10) = *position;
        *(u128_t *)(pvars + 0x00) = *velocity;
        *(u128_t *)(pvars + 0x10) = *position;
        *(u128_t *)(pvars + 0x20) = *position;
        *(f32 *)(pvars + 0x1C) = 1.0f;
        *(f32 *)(pvars + 0x2C) = tenth;
        *(s16 *)(beam + 0x96) = 0;
        *(s32 *)(beam + 0x48) = 0;
        *(f32 *)(pvars + 0x0C) = (f32)variant;
        *(u8 **)(beam + 0xB8) = parent;
        *(f32 *)(pvars + 0x30) = damage;
        beam[0x23] = 128;
        qzero(beam + 0xF0);
        *(u16 *)(beam + 0x34) |= 0x100;
    }
    return beam;
}
/* localdecomp:end func_L01_003AA018 */

/* localdecomp:start func_L01_003AA120 */
extern s32 mecha_beam_glow_texture;
extern s32 mecha_beam_texture;
extern u32 mecha_beam_red_outer_colour;
extern u32 mecha_beam_red_inner_colour;
__asm__(".extern D_L01_001DE398, 4");
__asm__(".extern D_L01_001DE39C, 4");
__asm__(".extern D_L01_001DE3A0, 4");
__asm__(".extern D_L01_001DE3A4, 4");
/* Draws a beam: two layered beam strips and glow billboards at its ends, red when its damage is
   above 3 and green otherwise. */
void mecha_beam_draw(u8 *beam) {
    extern void fx_beam(void *, void *, s32, s32, u32, u32, u32, u32, f32, f32, f32);
    extern f32 angle_add(f32, f32);
    extern f32 angle_sub(f32, f32);
    extern f32 rand_angle(void);
    u128_t a, b;
    u8 *pvars = *(u8 **)(beam + 0x68);
    if (!pvars) return;
    *(f32 *)(beam + 0x48) += 0.04f;
    if (*(f32 *)(beam + 0x48) >= 4.0f) *(f32 *)(beam + 0x48) -= 4.0f;
    if (*(f32 *)(pvars + 0x30) > 3.0f) {
        u8 *r;
        u8 *s;
        f32 angle;
        f32 size0, size1, size2;
        a = *(u128_t *)(pvars + 0x20);
        b = *(u128_t *)(pvars + 0x10);
        fx_beam(&a, &b, mecha_beam_texture, 1, mecha_beam_red_outer_colour, mecha_beam_red_outer_colour, mecha_beam_red_outer_colour, mecha_beam_red_outer_colour, *(f32 *)(pvars + 0x1C), 1.0f, *(f32 *)(beam + 0x48));
        a = *(u128_t *)(pvars + 0x20);
        b = *(u128_t *)(pvars + 0x10);
        fx_beam(&a, &b, mecha_beam_texture, 1, mecha_beam_red_inner_colour, mecha_beam_red_inner_colour, mecha_beam_red_inner_colour, mecha_beam_red_inner_colour, *(f32 *)(pvars + 0x1C) * 0.5f, 1.0f, -*(f32 *)(beam + 0x48));
        r = pvars + 0x20;
        s = pvars + 0x10;
        *(f32 *)(beam + 0xF0) = angle_add(*(f32 *)(beam + 0xF0), 0.10471975803375244f);
        *(f32 *)(beam + 0xF4) = angle_sub(*(f32 *)(beam + 0xF4), 0.10471975803375244f);
        fx_billboard(r, 0x31, 0x7F2020FF, 1, *(f32 *)(pvars + 0x1C) * 4.0f, 0.35f, *(f32 *)(beam + 0xF0));
        fx_billboard(r, 0x31, 0x7F2020FF, 1, *(f32 *)(pvars + 0x1C) * 4.0f, 0.35f, *(f32 *)(beam + 0xF4));
        angle = rand_angle();
        fx_billboard(r, mecha_beam_glow_texture, 0x5F2020FF, 1, *(f32 *)(pvars + 0x1C), 0.35f, angle);
        size0 = *(f32 *)(pvars + 0x1C) * 1.5f;
        angle = rand_angle();
        fx_billboard(s, 0x39, 0xFF3020FF, 1, size0, 0.08f, angle);
        size1 = *(f32 *)(pvars + 0x1C) * 2.0f;
        angle = rand_angle();
        fx_billboard(s, 0x39, 0x4F3020FF, 1, size1, 0.08f, angle);
        size2 = *(f32 *)(pvars + 0x1C) * 2.5f;
        angle = rand_angle();
        fx_billboard(s, 0x31, 0x606040FF, 1, size2, 0.08f, angle);
    } else {
        u8 *r;
        u8 *s;
        f32 angle;
        f32 size0, size1, size2;
        a = *(u128_t *)(pvars + 0x20);
        b = *(u128_t *)(pvars + 0x10);
        fx_beam(&a, &b, mecha_beam_texture, 1, 0x5F20FF20, 0x5F20FF20, 0x5F20FF20, 0x5F20FF20, *(f32 *)(pvars + 0x1C), 1.0f, *(f32 *)(beam + 0x48));
        a = *(u128_t *)(pvars + 0x20);
        b = *(u128_t *)(pvars + 0x10);
        fx_beam(&a, &b, mecha_beam_texture, 1, 0x5F20FFFF, 0x5F20FFFF, 0x5F20FFFF, 0x5F20FFFF, *(f32 *)(pvars + 0x1C) * 0.5f, 1.0f, -*(f32 *)(beam + 0x48));
        r = pvars + 0x20;
        s = pvars + 0x10;
        *(f32 *)(beam + 0xF0) = angle_add(*(f32 *)(beam + 0xF0), 0.10471975803375244f);
        *(f32 *)(beam + 0xF4) = angle_sub(*(f32 *)(beam + 0xF4), 0.10471975803375244f);
        fx_billboard(r, 0x31, 0x7F20FF20, 1, *(f32 *)(pvars + 0x1C) * 4.0f, 0.35f, *(f32 *)(beam + 0xF0));
        fx_billboard(r, 0x31, 0x7F20FF20, 1, *(f32 *)(pvars + 0x1C) * 4.0f, 0.35f, *(f32 *)(beam + 0xF4));
        angle = rand_angle();
        fx_billboard(r, mecha_beam_glow_texture, 0x5F20FF20, 1, *(f32 *)(pvars + 0x1C), 0.35f, angle);
        size0 = *(f32 *)(pvars + 0x1C) * 1.5f;
        angle = rand_angle();
        fx_billboard(s, 0x39, 0xFF30FF20, 1, size0, 0.08f, angle);
        size1 = *(f32 *)(pvars + 0x1C) * 2.0f;
        angle = rand_angle();
        fx_billboard(s, 0x39, 0x4F30FF20, 1, size1, 0.08f, angle);
        size2 = *(f32 *)(pvars + 0x1C) * 2.5f;
        angle = rand_angle();
        fx_billboard(s, 0x31, 0x6060FF40, 1, size2, 0.08f, angle);
    }
}
/* localdecomp:end func_L01_003AA120 */

/* localdecomp:start func_L01_003AA618 */
extern u8 D_L01_001DE498[8];
__asm__(".extern D_L01_001DE498, 8");
extern u8 D_L01_001DE478[8];
__asm__(".extern D_L01_001DE478, 8");

/* Returns one of two constant tables and writes a value with it: for a1 = 0 the table at
   D_L01_001DE498 and 4, for a1 = 1 the table at D_L01_001DE478 and 28. Returns 0 otherwise. */
u8 *func_L01_003AA618(s32 a0, s32 a1, s32 *a2) {
    switch (a1) {
    case 0:
        *a2 = 4;
        return D_L01_001DE498;
    case 1:
        *a2 = 0x1C;
        return D_L01_001DE478;
    }
    return 0;
}
/* localdecomp:end func_L01_003AA618 */

/* localdecomp:start func_L01_003AA658 */
typedef struct {
    u8 pad0[0xC90];
    s32 xC90[8];
    s32 xCB0[4];
    s32 xCC0[4];
    s32 xCD0[4];
    s32 xCE0[5];
    s32 xCF4;
    s32 xCF8;
    u8 padCFC[0xD0C - 0xCFC];
    s32 xD0C;
} CarrierWaypointTimers;
extern void rider_carrier_init(u8 *, u8 *);
extern s32 rig_update_body(u8 *, u8 *);
extern s32 moby_substate_entered(u8 *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void rig_fire_muzzles(u8 *, u8 *);
extern void moby_set_substate(u8 *, s32);
extern s32 rider_carrier_start_condition(s32, u8 *);
extern void rider_carrier_attach_from_group(u8 *, CarrierGroupVars *);
extern void moby_set_state(S_3A9AC0m *, int, int);
extern void rider_carrier_next_waypoint(u8 *, u8 *);
extern s32 timer_tick(s32 *);
extern s32 sound_slot_active_for_moby(void *, s32);
extern s32 rider_carrier_move(u8 *, u8 *);
extern void rig_pulse_start(u8 *, u8 *);
extern s32 rig_request_group_item(u8 *, u8 *);
extern void rig_deploy_member(u8 *, u8 *, s32);
extern void rig_setup(u8 *, s32);
extern void rider_carrier_hover();
extern f32 angle_add(f32, f32);
extern void rig_update_lean_and_jets(u8 *, u8 *, void *);
extern void rig_pulse_update(u8 *, u8 *);
extern void rig_aim_joints(u8 *, u8 *);
extern void rider_carrier_place_rider(u8 *, CarrierRiderVars *);
extern u8 *moby_get_walker(u8 *);
/* Update of a carrier that flies between cuboid waypoints with a rider moby on it: handles
   triggers, waits, attacks and path movement, applies the hover motion and keeps the rider in
   place. */
void rider_carrier_update(u8 *moby) {
    u128_t saved[2];
    f32 dz, rx, ry;
    u8 *pvars = *(u8 **)(moby + 0x68);
    CarrierWaypointTimers *waypoints = (CarrierWaypointTimers *)pvars;
    u8 *config;
    u8 *walker;
    u8 *rotation;
    s32 move_result;
    if (moby[0x20] == 0) { rider_carrier_init(moby, pvars); return; }
    if (rig_update_body(moby, pvars)) return;
    saved[0] = *(u128_t *)(moby + 0x10); saved[1] = *(u128_t *)(moby + 0xf0);
    *(u128_t *)(moby + 0x10) = *(u128_t *)(pvars + 0x80);
    *(u128_t *)(moby + 0xf0) = *(u128_t *)(pvars + 0x90);
    switch (moby[0x95]) {
    case 0: case 4: break;
    case 1:
        if (moby_substate_entered(moby)) {
            moby_anim_blend(*(u8 **)(pvars + 0x64), *(s32 *)(*(u8 **)(pvars + 0x68) + 0x68), 0, 8);
            *(f32 *)(*(u8 **)(pvars + 0x64) + 0x48) = 1.0f;
        }
        break;
    case 2:
        if (moby_substate_entered(moby)) {
            moby_anim_blend(*(u8 **)(pvars + 0x64), *(s32 *)(*(u8 **)(pvars + 0x68) + 0x6c), *(s32 *)(*(u8 **)(pvars + 0x68) + 0x78), 4);
            *(f32 *)(*(u8 **)(pvars + 0x64) + 0x48) = *(f32 *)(*(u8 **)(pvars + 0x68) + 0x7c);
        }
        rig_fire_muzzles(moby, pvars); break;
    case 3:
        if (moby_substate_entered(moby)) {
            moby_anim_blend(*(u8 **)(pvars + 0x64), *(s32 *)(*(u8 **)(pvars + 0x68) + 0x70), 0, 8);
            *(f32 *)(*(u8 **)(pvars + 0x64) + 0x48) = 1.0f;
            if (*(s32 *)(*(u8 **)(pvars + 0x68) + 0x74) >= 0) moby_play_sound(*(s32 *)(*(u8 **)(pvars + 0x68) + 0x74), 0, *(u8 **)(pvars + 0x64));
        }
        if ((*(u8 **)(pvars + 0x64))[0x60] & 2) {
            moby_set_substate(moby, 1);
            moby_anim_blend(*(u8 **)(pvars + 0x64), *(s32 *)(*(u8 **)(pvars + 0x68) + 0x68), 0, 0);
        }
        break;
    }
    switch (moby[0x20]) {
    case 1:
        if (!rider_carrier_start_condition((s32)moby, pvars)) return;
        rider_carrier_attach_from_group(moby, (CarrierGroupVars *)pvars);
        moby_set_state((S_3A9AC0m *)moby, 1, 1);
        *(s32 *)(pvars + 0xd0c) = -1;
        rider_carrier_next_waypoint(moby, pvars);
        break;
    case 2:
        if (rider_carrier_start_condition((s32)moby, pvars) && timer_tick((s32 *)(pvars + 0xcf4))) {
            *(s32 *)(pvars + 0xd0c) = -1;
            rider_carrier_next_waypoint(moby, pvars);
            *(s32 *)(pvars + 0xd18) = 0;
        }
        break;
    case 3:
        /*SND3*/if (*(s32 *)(*(u8 **)(pvars + 0x68) + 0x64) >= 0 && !sound_slot_active_for_moby(*(u8 **)(pvars + 0x64), *(s32 *)(pvars + 0xd1c))) {
            *(s32 *)(pvars + 0xd1c) = ((s32 (*)(s32, s32, void *))moby_play_sound)(*(s32 *)(*(u8 **)(pvars + 0x68) + 0x64), 4, *(u8 **)(pvars + 0x64));
        }
        move_result = rider_carrier_move(moby, pvars);
        if (move_result && waypoints->xC90[waypoints->xD0C] == -1) {
            /*C3A*/if (waypoints->xCB0[waypoints->xD0C] <= 0) {
                rider_carrier_next_waypoint(moby, pvars);
            } else {
                moby_set_state((S_3A9AC0m *)moby, 4, -1);
                *(s32 *)(pvars + 0xcf4) = waypoints->xCB0[waypoints->xD0C];
            }/*C3B*/
        } else if (move_result == 2) {
            config = *(u8 **)(pvars + 0x68);
            rig_pulse_start(moby, pvars);
            moby_set_state((S_3A9AC0m *)moby, 4, -1);
            *(s32 *)(pvars + 0xcf4) = waypoints->xCB0[waypoints->xD0C];
            *(s32 *)(pvars + 0xcf8) = *(s32 *)(pvars + 0x6c) % *(s32 *)(config + 0x34);
        }
        break;
    case 4:
        /*SND4*/if (*(s32 *)(*(u8 **)(pvars + 0x68) + 0x64) >= 0 && !sound_slot_active_for_moby(*(u8 **)(pvars + 0x64), *(s32 *)(pvars + 0xd1c))) {
            *(s32 *)(pvars + 0xd1c) = ((s32 (*)(s32, s32, void *))moby_play_sound)(*(s32 *)(*(u8 **)(pvars + 0x68) + 0x64), 4, *(u8 **)(pvars + 0x64));
        }
        /*C4A*/if (timer_tick((s32 *)(pvars + 0xcf4))) {
            s32 n;
            if (waypoints->xC90[waypoints->xD0C] != -1 && (n = rig_request_group_item(moby, pvars))) {
                rig_deploy_member(moby, pvars, n);
                if (rig_request_group_item(moby, pvars)) *(s32 *)(pvars + 0xcf4) = waypoints->xCC0[waypoints->xD0C];
                else *(s32 *)(pvars + 0xcf4) = waypoints->xCD0[waypoints->xD0C];
            } else rider_carrier_next_waypoint(moby, pvars);
        }/*C4B*/
        break;
    case 5:
        /*SND5*/if (*(s32 *)(*(u8 **)(pvars + 0x68) + 0x64) >= 0 && !sound_slot_active_for_moby(*(u8 **)(pvars + 0x64), *(s32 *)(pvars + 0xd1c))) {
            *(s32 *)(pvars + 0xd1c) = ((s32 (*)(s32, s32, void *))moby_play_sound)(*(s32 *)(*(u8 **)(pvars + 0x68) + 0x64), 4, *(u8 **)(pvars + 0x64));
        }
        /*C5A*/if (rider_carrier_move(moby, pvars) && *(s32 *)(pvars + 0xc5c)) { rig_setup(moby, 1); return; }/*C5B*/
        break;
    case 6: break;
    }
    *(u128_t *)(pvars + 0x80) = *(u128_t *)(moby + 0x10);
    rotation = moby + 0xf0;
    *(u128_t *)(pvars + 0x90) = *(u128_t *)rotation;
    rider_carrier_hover(moby, pvars, &dz, &rx, &ry);
    *(f32 *)(moby + 0x18) += dz;
    *(f32 *)(moby + 0xf0) = angle_add(*(f32 *)(moby + 0xf0), rx);
    *(f32 *)(moby + 0xf4) = angle_add(*(f32 *)(moby + 0xf4), ry);
    mat3_from_euler_vu0(moby + 0xc0, rotation);
    rig_update_lean_and_jets(moby, pvars, saved);
    rig_pulse_update(moby, pvars);
    rig_aim_joints(moby, pvars);
    if (*(u8 **)(pvars + 0x64)) {
        if (moby[0x20] != 1) rider_carrier_place_rider(moby, (CarrierRiderVars *)pvars);
        walker = moby_get_walker(*(u8 **)(pvars + 0x64));
        __asm__("lqc2 $vf1,%1\n\tlqc2 $vf2,%2\n\tvsub.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0"
          : "=m"(*(Vec4 *)(walker + 0xa0))
          : "m"(*(Vec4 *)(moby + 0x10)), "m"(*(Vec4 *)&saved[0]) : "vf1", "vf2");
    }
}
/* localdecomp:end func_L01_003AA658 */

/* localdecomp:start func_L01_003AABB0 */
#include "vu0.h"
typedef struct { s32 id; u8 pad[0x3C]; } CarrierRiderPoint;
typedef struct {
    s32 health;
    u8 pad4[12];
    s32 count;
    CarrierRiderPoint *items;
    u8 pad18[0x50];
    s32 mode;
} CarrierRiderConfig;
typedef CarrierRiderConfig *(*Get_003AABB0)(void);
/* Takes a moby on as the carrier's rider: loads the rider configuration for its class, sets its
   health, visibility and state, and computes the average offset of its listed points. */
void rider_carrier_attach(u8 *carrier, CarrierGroupVars *pvars, u8 *rider)
{
    extern Get_003AABB0 *class_vtable_get(s32, s32, s32);
    extern void moby_set_state(S_3A9AC0m *, int, int);
    extern void rider_carrier_place_rider(u8 *, CarrierRiderVars *);
    extern void moby_joint_point_local(u8 *, s32, Vec4 *);
    extern void vec_scale(void *, void *, f32);
    extern void moby_anim_cut(u8 *, s32, s32);
    extern void moby_update_bounds(void *);
    Vec4 v;
    Get_003AABB0 *table;
    CarrierRiderConfig *config;
    u8 *rider_pvars;
    u8 *rider_class;
    CarrierRiderPoint *item;
    s32 i;
    u16 health;
    table = class_vtable_get(*(s16 *)(rider + 0xAA), 3, 8);
    *(u8 **)((u8 *)pvars + 0x64) = rider;
    *(Get_003AABB0 **)((u8 *)pvars + 0xC48) = table;
    config = (*table)();
    *(CarrierRiderConfig **)((u8 *)pvars + 0x68) = config;
    rider_class = *(u8 **)(rider + 0x24);
    rider_pvars = *(u8 **)(rider + 0x68);
    *(u16 *)(rider + 0x34) &= 0xFFBC;
    *(u16 *)(rider + 0x34) |= *(u16 *)(rider_class + 0x44) & 0x1000;
    *(s32 *)(rider + 0x98) = *(s32 *)(rider_class + 0x10);
    if (*(u16 *)(carrier + 0x34) & 0x80)
        *(u16 *)(rider + 0x34) |= 0x80;
    else
        *(u16 *)(rider + 0x34) &= 0xFF7F;
    (*(u8 **)(rider + 0x24))[0x46] = 5;
    rider[0x30] = carrier[0x30];
    *(u16 *)(rider + 0x32) = *(u16 *)(carrier + 0x32);
    rider[0x31] = 1;
    moby_set_state((S_3A9AC0m *)rider, 2, -1);
    *(f32 *)(rider_pvars + 0x30) = config->health;
    health = config->health;
    rider_pvars[0x3E] = 1;
    rider_pvars[0xE6] = 1;
    rider_pvars[0xE7] = 1;
    rider_pvars[0x39] = 0;
    rider_pvars[0x64] = 0;
    rider_pvars[0x3F] = 0;
    rider_pvars[0x8A] = 0;
    *(u16 *)(rider_pvars + 0xA8) = 0;
    rider_pvars[0x80] = 255;
    rider_pvars[0xB8] = 255;
    rider_pvars[0x81] = 255;
    rider_pvars[0x38] = 2;
    *(f32 *)(rider_pvars + 0x40) = -0.1f;
    rider_pvars[0x58] = 30;
    rider_pvars[0x5A] = 120;
    *(u16 *)(rider_pvars + 0x34) = health;
    rider_carrier_place_rider(carrier, (CarrierRiderVars *)pvars);
    qzero((u8 *)pvars + 0xD90);
    item = config->items;
    for (i = 0; i < config->count; i++, item++) {
        moby_joint_point_local(*(u8 **)((u8 *)pvars + 0x64), item->id, &v);
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
            : "=m"(*(Vec4 *)((u8 *)pvars + 0xD90)) : "m"(*(Vec4 *)((u8 *)pvars + 0xD90)), "m"(v) : "vf1", "vf2");
    }
    vec_scale((u8 *)pvars + 0xD90, (u8 *)pvars + 0xD90, 1.0f / config->count);
    moby_anim_cut(*(u8 **)((u8 *)pvars + 0x64), config->mode, 0);
    moby_update_bounds(rider);
}
/* localdecomp:end func_L01_003AABB0 */

/* localdecomp:start func_L01_003AADB8 */
extern u16 *moby_groups_veldin[];
extern s32 moby_group_total_veldin;
extern void rider_carrier_attach(u8 *a0, CarrierGroupVars *a1, u8 *a2);

/* Finds the first member in state 1 of the carrier's moby group and attaches it as the rider. */
void rider_carrier_attach_from_group(u8 *carrier, CarrierGroupVars *pvars) {
    u16 *entry;
    u8 *member;

    for (entry = moby_groups_veldin[pvars->group];
         (pvars->group & 0xFF) != 0xFF && pvars->group <= moby_group_total_veldin && entry != 0 &&
         ((s16)entry[-1] >= 0 || entry == moby_groups_veldin[pvars->group]);
         entry++) {
        member = moby_array_veldin + ((*entry & 0x7FFF) << 8);
        if (member == 0) {
            break;
        }
        if (member[0x20] == 1) {
            rider_carrier_attach(carrier, pvars, member);
            break;
        }
    }
}
/* localdecomp:end func_L01_003AADB8 */

/* localdecomp:start func_L01_003AAE80 */
#include "vu0.h"
extern u8 *map_path_table[];
extern f32 rider_carrier_hover_height_003AAE80,rider_carrier_turn_speed;
extern s32 rider_carrier_start_delay;
__asm__(".extern D_L01_001DE3A8_003AAE80, 4");
__asm__(".extern D_L01_001DE3D4, 4");
__asm__(".extern D_L01_001DE43C, 4");
/* Initializes the carrier: faces it along its first path, seeds the hover phases, then parks it,
   attaches a rider or starts it waiting according to the level settings. */
void rider_carrier_init(u8 *moby, u8 *pvars) {
 extern void spline_measure_segments(s32,s32);
 extern f32 vec_length_xy(void *);
 extern f32 fast_atan2(f32,f32);
 extern void mat3_from_euler_vu0(void *,void *);
 extern void rider_carrier_set_base_pose(u8 *,Vec4_003AB448,Vec4_003AB448);
 extern f32 rand_range(f32,f32);
 extern SaucerHandlerVtable *class_vtable_get_kind0(s32,s32);
 extern void rider_carrier_attach_from_group(u8 *,CarrierGroupVars *);
 extern void moby_set_state(S_3A9AC0m *,int,int);
 Vec4_003AB448 pos,rot;
 SaucerHandlerVtable *table;
 s32 changed=0,i;
 if(*(s32 *)(pvars+0x50)==0 || abs_asm(*(s32 *)(pvars+0x50))==2) {
  s32 *ids=(s32 *)(pvars+0xc70), *states=(s32 *)(pvars+0xc80);
  for(i=0;i<4;i++) {
   if(states[i]!=-1) {
    spline_measure_segments(ids[i],0);
    changed=1;
   }
  }
  spline_measure_segments(*(s32 *)(pvars+0xc50),0);
 }
 moby[0x30]=255;
 if(*(s16 *)(moby+0x32)<128) *(s16 *)(moby+0x32)=128;
 if(*(s32 *)(pvars+0xc50)!=-1 && !changed) {
  u8 *rotation=moby+0xf0;
  {
   u8 *target=map_path_table[*(s32 *)(pvars+0xc50)];
   vec_sub_ba(&pos, (Vec4_003AB448 *)(target+0x10), (Vec4_003AB448 *)(moby+0x10));
  }
  qzero(rotation);
  *(f32 *)(moby+0xf4)=-fast_atan2(vec_length_xy(&pos),pos.v[2]);
  *(f32 *)(moby+0xf8)=fast_atan2(pos.v[0],pos.v[1]);
  mat3_from_euler_vu0(moby+0xc0,rotation);
 }
 pos=*(Vec4_003AB448 *)(moby+0x10);
 rot=*(Vec4_003AB448 *)(moby+0xf0);
 rider_carrier_set_base_pose(pvars,pos,rot);
 { f32 amplitude=rider_carrier_hover_height_003AAE80;
 *(s32 *)(pvars+0xd20)=0;
 *(s32 *)(pvars+0xd1c)=-1;
 *(s32 *)(pvars+0xd0c)=-1;
 *(f32 *)(pvars+0xd00)=rand_range(-amplitude,amplitude); }
 *(f32 *)(pvars+0xd04)=rand_range(0.0f,3.141592741f);
 { f32 phase=rand_range(0.0f,3.141592741f);
 f32 speed=rider_carrier_turn_speed*0.020000001415610313f;
 f32 scale;
 qzero(pvars+0xd50);
 scale=*(f32 *)(pvars+0xc64);
 *(f32 *)(pvars+0xd08)=phase;
 *(f32 *)(pvars+0xd18)=speed*scale;
 *(f32 *)(pvars+0xc44)=1.0f;
 *(f32 *)(pvars+0xc6c)=*(f32 *)(pvars+0xc64);
 *(s32 *)(pvars+0xc40)=0;
 *(f32 *)(pvars+0xcfc)=0.0f;
 *(s32 *)(pvars+0xc60)=0;
 *(s32 *)(pvars+0xcec)=-1;
 *(s32 *)(pvars+0x64)=0;
 *(s32 *)(pvars+0x68)=0;
 *(s32 *)(pvars+0xc48)=0; }
 if(*(s32 *)(pvars+0x50)>0) {
  s32 i;
  table=class_vtable_get_kind0(6625,108);
  *(s32 *)(pvars+0x50)=-*(s32 *)(pvars+0x50);
  for(i=0;i<4;i++) {
   if(((s32 *)(pvars+0xc80))[i]!=-1) break;
  }
  if(i<4) {
   u8 *target=map_path_table[*(s32 *)(pvars+(i<<2)+0xc70)];
   *(u128_t *)(pvars+0xd30)=*(u128_t *)(target+0x10);
   vec_sub_ab(&pos, (Vec4_003AB448 *)(target+0x20), (Vec4_003AB448 *)(target+0x10));
   qzero(pvars+0xd40);
   *(f32 *)(pvars+0xd44)=-fast_atan2(vec_length_xy(&pos),pos.v[2]);
   *(f32 *)(pvars+0xd48)=fast_atan2(pos.v[0],pos.v[1]);
  } else {
   *(u128_t *)(pvars+0xd30)=*(u128_t *)(moby+0x10);
   *(u128_t *)(pvars+0xd40)=*(u128_t *)(moby+0xf0);
  }
  pvars[0x5e]=6;
  pvars[0x5f]=4;
  table->f0(moby);
 } else if(*(s16 *)(pvars+0xd2e)) {
  rider_carrier_attach_from_group(moby,(CarrierGroupVars *)pvars);
  *(s32 *)(pvars+0xcf4)=rider_carrier_start_delay;
  *(f32 *)(pvars+0xc44)=0.0f;
  moby_set_state((S_3A9AC0m *)moby,2,1);
 } else {
  moby_set_state((S_3A9AC0m *)moby,1,0);
 }
}
/* localdecomp:end func_L01_003AAE80 */

/* localdecomp:start func_L01_003AB208 */


extern void mat3_from_euler_vu0(void *, void *);

/* Copies the carrier's position and rotation to its rider and rebuilds the rider's basis. */
void rider_carrier_place_rider(u8 *carrier, CarrierRiderVars *pvars) {
    *(u128_003A9A80 *)(pvars->w64 + 16) = *(u128_003A9A80 *)(carrier + 16);
    *(u128_003A9A80 *)(pvars->w64 + 240) = *(u128_003A9A80 *)(carrier + 240);
    mat3_from_euler_vu0(pvars->w64 + 192, carrier + 240);
}
/* localdecomp:end func_L01_003AB208 */

/* localdecomp:start func_L01_003AB248 */

extern u8 sound_slots_base[];
extern void sound_stop(int);
extern void joint_layer_reset(S_3A9AC0m *, void *);
extern void moby_sounds_stop(S_3A9AC0m *, int);
extern void moby_set_state(S_3A9AC0m *, int, int);

/* Lets go of the rider: stops the carrier's sound, detaches the effects placed on the rider,
   then either sets it to state 1 (when flag is set) or state 3, and clears the carrier's rider
   fields. */
void rider_carrier_release_rider(int unused, S_3A9AC0o *pvars, int flag) {
    CarrierRiderJointConfig *config = pvars->d;
    S_3A9AC0a *a;
    S_3A9AC0b *b;
    S_3A9AC0c *c;
    int i, j;
    int sound = pvars->xD1C;

    if (sound != -1) {
        SaucerSoundSlot *e = (SaucerSoundSlot *)(sound_slots_base + sound * 128);
        if (e->mDC == pvars->m && e->bD0 != 0) {
            sound_stop(sound);
        }
    }
    pvars->xD1C = -1;
    joint_layer_reset(pvars->m, pvars->xBA0);
    if (config->n8 != 0) {
        a = config->pC;
        for (i = 0; i < config->n8; i++) {
            joint_layer_reset(pvars->m, (u8 *)pvars + (a->x4 * 128 + 160));
            a++;
        }
    }
    if (config->n34 != 0) {
        c = config->p38;
        for (j = 0; j < config->n34; j++) {
            if (c->n != 0) {
                b = c->p;
                for (i = 0; i < c->n; i++) {
                    joint_layer_reset(pvars->m, (u8 *)pvars + (b->x4 * 128 + 160));
                    b++;
                }
            }
            c++;
        }
    }
    pvars->m->h34 |= 0x41;
    pvars->m->h34 &= 0xEFFF;
    pvars->m->x98 = 0;
    moby_sounds_stop(pvars->m, 1);
    if (flag) {
        moby_set_state(pvars->m, 1, -1);
        pvars->m->h34 |= 2;
    } else {
        pvars->m->b30 = 255;
        moby_set_state(pvars->m, 3, -1);
    }
    pvars->d = 0;
    pvars->m = 0;
    pvars->xC48 = 0;
}
/* localdecomp:end func_L01_003AB248 */

/* localdecomp:start func_L01_003AB448 */

/* Stores the carrier's base position and rotation in its private data (+0x80 and +0x90). */
void rider_carrier_set_base_pose(u8 *pvars, Vec4_003AB448 position, Vec4_003AB448 rotation) {
    *(Vec4_003AB448 *)(pvars + 128) = position;
    *(Vec4_003AB448 *)(pvars + 144) = rotation;
}
/* localdecomp:end func_L01_003AB448 */

/* localdecomp:start func_L01_003AB470 */
extern u8 hero_position[];
extern u8 *moby_array_veldin;
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 point_in_shape_group(void *, s32);
extern s32 moby_group_count(s32, s32, s32);
extern f32 *moby_damage_record(u8 *);

/* Returns 1 if any of the carrier's start conditions holds: hero in a set cuboid or shape group,
   a moby group down to a given count, a forced flag, a watched moby gone or dead, or a second
   group empty. */
s32 rider_carrier_start_condition(s32 moby, u8 *pvars) {
    u8 *watched;
    f32 *health;

    if (*(s32 *)(pvars + 0xC20) != -1 && point_in_cuboid(hero_position, *(s32 *)(pvars + 0xC20), 0) != 0) {
        return 1;
    }
    if (*(s32 *)(pvars + 0xC24) != -1 && point_in_shape_group(hero_position, *(s32 *)(pvars + 0xC24)) != 0) {
        return 1;
    }
    if (*(s32 *)(pvars + 0xD28) != -1 && moby_group_count(*(s32 *)(pvars + 0xD28), -1, 0) <= *(s16 *)(pvars + 0xD2C)) {
        return 1;
    }
    if (*(s32 *)(pvars + 0xD24) != 0) {
        return 1;
    }
    if (*(s32 *)(pvars + 0xC28) != -1) {
        watched = moby_array_veldin + (*(s32 *)(pvars + 0xC28) << 8);
        if (watched == 0 || watched[0x20] == 254) {
            return 1;
        }
        if (watched[0x20] == 253) {
            return 1;
        }
        health = moby_damage_record(watched);
        if (health != 0 && *health <= 0.0f) {
            return 1;
        }
    }
    if (*(s32 *)(pvars + 0xC2C) != -1 && moby_group_count(*(s32 *)(pvars + 0xC2C), -1, 1) == 0) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_003AB470 */

/* localdecomp:start func_L01_003AB598 */
typedef struct { u8 p0[0x34]; s16 h34; u8 p36[0x44 - 0x36]; u8 b44; } S_003AB598;
typedef struct { s32 w0; u8 p4[0x14]; f32 f18; } O_003AB598;
/* If the moby's pvar half-word at +0x34 is 2 or more, copies it into out->w0; if pvar byte +0x44
   is nonzero, stores it as a float in out->f18. */
void func_L01_003AB598(u8 *moby, O_003AB598 *out) {
    S_003AB598 *pvars = *(S_003AB598 **)(moby + 0x68);
    if (pvars->h34 >= 2) {
        out->w0 = pvars->h34;
    }
    if (pvars->b44 != 0) {
        out->f18 = (f32)pvars->b44;
    }
}
/* localdecomp:end func_L01_003AB598 */

/* localdecomp:start func_L01_003AB5D0 */
extern f32 rider_carrier_hover_ramp_step __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE440, 4");
extern f32 rider_carrier_hover_rate __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE3AC, 4");
extern f32 rider_carrier_hover_height __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE3A8, 4");
extern f32 rider_carrier_tilt_angle __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE3B8, 4");
extern f32 rider_carrier_tilt_rate_first __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE3BC, 4");
extern f32 rider_carrier_tilt_rate_second __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE3C0, 4");
extern f32 rider_carrier_sway_phase __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE3B0, 4");
extern f32 rider_carrier_sway_angle __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE3B4, 4");
typedef struct { u8 pad0[0xC44]; f32 strength; u8 padC48[0xD00-0xC48]; f32 a, b, c; } CarrierHoverState;
/* Computes the carrier's hover motion for this frame: a height offset and two tilt angles from
   three advancing phases, scaled by a strength that ramps up to 1 outside state 2. */
void rider_carrier_hover(u8 *moby, CarrierHoverState *pvars, f32 *height_offset, f32 *tilt_x, f32 *tilt_y) {
    extern f32 angle_add(f32, f32);
    extern f32 fast_sin(f32);
    extern f32 fast_cos(f32);
    f32 degrees_to_radians;
    f32 seconds_per_frame;
    if (moby[0x20] == 2) {
        *height_offset = 0;
        *tilt_x = 0;
        *tilt_y = 0;
    } else if (pvars->strength < 1.0f) {
        pvars->strength += rider_carrier_hover_ramp_step;
        if (pvars->strength > 1.0f)
            pvars->strength = 1.0f;
    }
    degrees_to_radians = 0.01745329238474369f;
    seconds_per_frame = 0.020000001415610313f;
    pvars->a = angle_add(pvars->a, rider_carrier_hover_rate * degrees_to_radians * seconds_per_frame);
    *height_offset = fast_sin(pvars->a) * rider_carrier_hover_height * pvars->strength;
    { f32 sb = fast_sin(pvars->b);
      f32 sc = fast_sin(pvars->c);
      *tilt_x = rider_carrier_tilt_angle * sb * sc * 1.5f * pvars->strength; }
    { f32 sb = fast_sin(pvars->b);
      f32 cc = fast_cos(pvars->c);
      *tilt_y = rider_carrier_tilt_angle * sb * cc * pvars->strength; }
    pvars->b = angle_add(pvars->b, rider_carrier_tilt_rate_first * degrees_to_radians * seconds_per_frame);
    pvars->c = angle_add(pvars->c, rider_carrier_tilt_rate_second * degrees_to_radians * seconds_per_frame);
    *tilt_y += fast_sin(pvars->a + rider_carrier_sway_phase) * rider_carrier_sway_angle * pvars->strength;
}
/* localdecomp:end func_L01_003AB5D0 */

/* localdecomp:start func_L01_003AB790 */
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) V_003AB790;
extern u8 progress_flags[];
typedef struct { u8 pad[0x464]; u8 bytes[1]; } CarrierLiveRecordView;
extern CarrierLiveRecordView checkpoint_live_record;
typedef struct { u8 pad[0xC70]; s32 path[4]; s32 ids[4]; } CarrierWaypointList;
extern u8 level_progress_flags_copy[] __attribute__((section(".sdata")));
extern u8 *map_path_table[];
__asm__(".extern D_L01_001DE3C4,4");
extern f32 rider_carrier_path_snap_distance __attribute__((section(".sdata")));
extern u8 *level_cuboids_l01;
/* Advances the carrier to its next waypoint and sets up the path to it. With none left it heads
   out on its exit path or, without one, counts itself as killed in the save data and enters
   state 5. */
void rider_carrier_next_waypoint(u8 *moby, u8 *pvars) {
    extern void rig_pulse_stop(u8 *,u8 *);
    extern void moby_set_state(S_3A9AC0m *,int,int);
    extern f32 vec_distance(void *,void *);
    extern void vec_set_length(u8 *,Vec4 *,f32);
    Vec4 tmp, tmp2;
    s32 waypoint, no_more_waypoints;
    u8 *path, *cuboid;
    f32 distance;
    rig_pulse_stop(moby,pvars);
    waypoint=*(s32 *)(pvars+0xD0C)+1;
    while(waypoint<4 && ((CarrierWaypointList *)pvars)->ids[waypoint]==-1) waypoint++;
    no_more_waypoints=waypoint==4;
    if(no_more_waypoints) {
        if(*(s32 *)(pvars+0xC50)==-1) {
            if(*(s32 *)(pvars+0xC5C) && !(moby[0xB1]&0x80)) {
            u16 h=*(u16 *)(moby+0xB2);
            if(h&1) {
                u8 *q=&moby_kill_counts[((s16)h>>1)+(level_current<<10)];
                if(((*q>>4)&7)!=7) *q+=16;
            } else {
                u8 *q=&moby_kill_counts[((s16)h>>1)+(level_current<<10)];
                if((*q&7)!=7) *q+=1;
            }
            checkpoint_live_record.bytes[*(s16 *)(moby+0xB2)]=moby[0xB0]+2;
            if(moby[0xB0]==255 || (!(*(u8 *)((s32)(u8)moby[0xB0]+(s32)level_progress_flags_copy)&0x80) && (progress_flags[(u8)moby[0xB0]+(level_current<<4)]&0x80)))
                checkpoint_saved_record.x464[*(s16 *)(moby+0xB2)]=moby[0xB0]+2;
            }
            moby_set_state((S_3A9AC0m *)moby,5,-1);
            return;
        }
        if(!*(s32 *)(pvars+0xC54) && *(s32 *)(pvars+0xC5C) && !(moby[0xB1]&0x80)) {
            u16 h=*(u16 *)(moby+0xB2);
            if(h&1) {
                u8 *q=&moby_kill_counts[((s16)h>>1)+(level_current<<10)];
                if(((*q>>4)&7)!=7) *q+=16;
            } else {
                u8 *q=&moby_kill_counts[((s16)h>>1)+(level_current<<10)];
                if((*q&7)!=7) *q+=1;
            }
            checkpoint_live_record.bytes[*(s16 *)(moby+0xB2)]=moby[0xB0]+2;
            if(moby[0xB0]==255 || (!(*(u8 *)((s32)(u8)moby[0xB0]+(s32)level_progress_flags_copy)&0x80) && (progress_flags[(u8)moby[0xB0]+(level_current<<4)]&0x80)))
                checkpoint_saved_record.x464[*(s16 *)(moby+0xB2)]=moby[0xB0]+2;
        }
        *(s32 *)(pvars+0xD10)=*(s32 *)(pvars+0xC50);
        *(f32 *)(pvars+0xC6C)=*(f32 *)(pvars+0xC68);
    } else {
        *(s32 *)(pvars+0xD0C)=waypoint;
        *(s32 *)(pvars+0xD10)=((CarrierWaypointList *)pvars)->path[waypoint];
        *(f32 *)(pvars+0xC6C)=*(f32 *)(pvars+0xC64);
    }
    path=map_path_table[*(s32 *)(pvars+0xD10)];
    if(vec_distance(moby+0x10,path+0x10)<rider_carrier_path_snap_distance) {
        *(s32 *)(pvars+0xD14)=0;
        *(u128_t *)(pvars+0xD60)=*(u128_t *)(path+0x10);
        distance=-1.0f;
    } else {
        *(f32 *)(pvars+0xD14)=-1.0f;
        *(u128_t *)(pvars+0xD60)=*(u128_t *)(moby+0x10);
        distance=vec_distance(moby+0x10,path+0x10);
    }
    *(f32 *)(pvars+0xD6C)=distance;
    if(no_more_waypoints) {
        moby_set_state((S_3A9AC0m *)moby,5,-1);
        if(*(s32 *)(pvars+0xC54)) {
            distance=vec_distance(path+0x10,path+(*(s32 *)path<<4));
            *(f32 *)(path+((*(s32 *)path-1)<<4)+0x1C)=distance;
            *(u128_t *)(pvars+0xD70)=*(u128_t *)(path+0x10);
            *(f32 *)(pvars+0xD7C)=*(f32 *)(path+0x1C);
            *(u128_t *)(pvars+0xD80)=*(u128_t *)(path+0x20);
            *(f32 *)(pvars+0xD8C)=*(f32 *)(path+0x2C);
        } else {
            u8 *last=(u8 *)((*(s32 *)path<<4)+(s32)path);
            vec_sub_ba(&tmp,last,last-16);
            vec_set_length((u8 *)&tmp,&tmp,0.1f);
            *(f32 *)(path+((*(s32 *)path-1)<<4)+0x1C)=0.1f;
            {
                vu0_q qb, qa;
                __asm__("lqc2 %0, %1" : "=j"(qb) : "m"(tmp));
                vec_copy(&tmp2,&tmp);
                last=(u8 *)((*(s32 *)path<<4)+(s32)path);
                __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(*(vu0_v4 *)last));
                __asm__("vadd.xyz %0, %1, %2" : "=j"(qa) : "j"(qa), "j"(qb));
                __asm__("sqc2 %1, %0" : "=m"(*(vu0_v4 *)(pvars+0xD70)) : "j"(qa));
            }
            *(f32 *)(pvars+0xD7C)=0.1f;
            __asm__ __volatile__("lqc2 $vf1,%1\n\tlqc2 $vf2,%2\n\tvadd.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0" : "=m"(*(V_003AB790 *)(pvars+0xD80)) : "m"(*(V_003AB790 *)(pvars+0xD70)),"m"(tmp2) : "vf1","vf2");
            *(f32 *)(pvars+0xD8C)=0.1f;
        }
    } else {
        moby_set_state((S_3A9AC0m *)moby,3,-1);
        cuboid=level_cuboids_l01+(((CarrierWaypointList *)pvars)->ids[waypoint]<<7);
        *(u128_t *)(pvars+0xD70)=*(u128_t *)(cuboid+0x30);
        distance=vec_distance(cuboid+0x30,path+(*(s32 *)path<<4));
        *(f32 *)(path+((*(s32 *)path-1)<<4)+0x1C)=distance;
        vec_set_length(pvars+0xD80,(Vec4 *)cuboid,10.0f);
        vec_add_ba(pvars+0xD80,pvars+0xD80,cuboid+0x30);
        *(f32 *)(pvars+0xD7C)=vec_distance(pvars+0xD80,cuboid+0x30);
        *(f32 *)(pvars+0xD8C)=5.0f;
    }
}
/* localdecomp:end func_L01_003AB790 */

/* localdecomp:start func_L01_003ABD10 */
/* Returns value unchanged for a looping carrier in state 5; otherwise returns it as filtered by
   func_L01_00477ED0 for the current path and position. */
f32 rider_carrier_path_speed(u8 *moby, u8 *pvars, f32 value) {
    extern f32 func_L01_00477ED0(s32, s32, f32, f32, f32);
    if (moby[0x20] == 5 && *(s32 *)(pvars + 0xC54) != 0) return value;
    return func_L01_00477ED0(*(s32 *)(pvars + 0xD10), 1, *(f32 *)(pvars + 0xD6C), *(f32 *)(pvars + 0xD14), value);
}
/* localdecomp:end func_L01_003ABD10 */

/* localdecomp:start func_L01_003ABD60 */
typedef struct {
    s32 count;
    u8 pad4[12];
    Vec4_003AB448 pts[1];
} CarrierPath;
/* Moves a path position (segment index plus fraction) forward by distance, using each segment's
   length, and writes the segment it lands in to index. Negative positions are on the lead-in
   segment before the first point. Returns the new position. */
f32 spline_l01_advance(u8 *pvars, CarrierPath *path, s32 *index, f32 position, f32 distance) {
    f32 step;
    f32 ratio;
    f32 remaining = 1.0f;
    while (0.0f < remaining) {
        if (position < 0.0f) {
            *index = -1;
            step = (distance / *(f32 *)(pvars + 0xD6C)) * remaining;
            if (position + step >= 0.0f) {
                *index = 0;
                ratio = (0.0f - position) / step;
                remaining -= ratio * remaining;
                position = 0.0f;
            } else {
                position += step;
                remaining = 0.0f;
            }
        } else {
            s32 seg = (s32)position;
            f32 offset;
            *index = seg;
            step = (distance / path->pts[seg].v[3]) * remaining;
            offset = position + step - (f32)seg;
            if (offset >= 1.0f && seg < path->count - 1) {
                ratio = (step - (offset - 1.0f)) / step;
                position += step * ratio;
                remaining -= ratio * remaining;
                *index = (s32)position;
            } else {
                position += step;
                remaining = 0.0f;
            }
        }
    }
    return position;
}
/* localdecomp:end func_L01_003ABD60 */

/* localdecomp:start func_L01_003ABE88 */
typedef struct { s32 count; u8 pad[12]; Vec4_003AB448 a[1]; Vec4_003AB448 b[1]; } CarrierPathPoints;
/* Copies a 16-byte vector. */
static __inline__ void copy_003ABE88(Vec4_003AB448 *dst, Vec4_003AB448 *src) {
    *(u128_t *)dst = *(u128_t *)src;
}
/* Interpolates a point at fraction t of path segment index into out, using the carrier's own
   points for the lead-in before the path and the extension after it. */
void rider_carrier_path_point(u8 *pvars, CarrierPathPoints *path, s32 index, void *out, f32 t) {
    extern void vec3_lerp(void *, void *, void *, f32);
    Vec4_003AB448 a;
    Vec4_003AB448 b;
    s32 n = path->count;
    if (index >= n) {
        copy_003ABE88(&a, &(*(Vec4_003AB448 *)(pvars + 0xD70)));
        copy_003ABE88(&b, &(*(Vec4_003AB448 *)(pvars + 0xD80)));
    } else if (index == n - 2) {
        copy_003ABE88(&a, &(((CarrierPathPoints *)((index << 4) + (s32)path))->a[0]));
        copy_003ABE88(&b, &(((CarrierPathPoints *)((index << 4) + (s32)path))->b[0]));
    } else if (index == n - 1) {
        b = *(Vec4_003AB448 *)(pvars + 0xD70);
        a = ((CarrierPathPoints *)((index << 4) + (s32)path))->a[0];
    } else {
        if (index < 0) {
            a = *(Vec4_003AB448 *)(pvars + 0xD60);
        } else {
            a = ((CarrierPathPoints *)((index << 4) + (s32)path))->a[0];
        }
        b = ((CarrierPathPoints *)((index << 4) + (s32)path))->b[0];
    }
    vec3_lerp(out, &a, &b, t);
}
/* localdecomp:end func_L01_003ABE88 */

/* localdecomp:start func_L01_003ABF48 */
#include "vu0.h"
extern f32 rider_carrier_lean_step_limit;
__asm__(".extern D_L01_001DE418, 4");
extern f32 rider_carrier_lean_roll_gain;
__asm__(".extern D_L01_001DE41C, 4");
extern f32 rider_carrier_lean_pitch_gain;
__asm__(".extern D_L01_001DE420, 4");
extern void vec_set_length(u8 *, Vec4 *, f32);
extern f32 vec_length(Vec4 *);
extern f32 vec3_dot(Vec4 *, u8 *);

/* Turns the moby's movement since the previous position (clamped in length) into two lean angles
   by projecting it on its axes. */
void rider_carrier_lean_from_motion(u8 *obj, s32 unused, Vec4 *previous_position, f32 *roll, f32 *pitch) {
    Vec4 q = *previous_position;
    Vec4 v;
    f32 t;

    vec_sub_ab(&v, obj + 0x10, &q);
    t = vec_length(&v);
    if (rider_carrier_lean_step_limit < t) {
        vec_set_length((u8 *)&v, &v, rider_carrier_lean_step_limit);
    }
    *roll = vec3_dot(&v, obj + 0xD0) * rider_carrier_lean_roll_gain;
    *pitch = vec3_dot(&v, obj + 0xC0) * rider_carrier_lean_pitch_gain;
}
/* localdecomp:end func_L01_003ABF48 */

/* localdecomp:start func_L01_003AC000 */
#include "vu0.h"
extern u8 *map_path_table[];
extern u8 *level_cuboids_l01;
extern f32 rider_carrier_path_snap_distance __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DE3C4, 4");
__asm__(".extern D_L01_001DE3C8, 4");
extern f32 rider_carrier_max_speed;
__asm__(".extern D_L01_001DE3D0, 4");
extern f32 rider_carrier_alignment_gain;
__asm__(".extern D_L01_001DE3D4, 4");
extern f32 rider_carrier_turn_speed;
__asm__(".extern D_L01_001DE3D8, 4");
extern f32 rider_carrier_max_accel;
__asm__(".extern D_L01_001DE3DC, 4");
extern f32 rider_carrier_turn_accel;
__asm__(".extern D_L01_001DE3E0, 4");
extern f32 rider_carrier_look_ahead_factor;
__asm__(".extern D_L01_001DE3E4, 4");
extern f32 rider_carrier_look_ahead_max;
__asm__(".extern D_L01_001DE3E8, 4");
extern f32 rider_carrier_look_ahead_min;
__asm__(".extern D_L01_001DE3EC, 4");
extern f32 rider_carrier_aim_tolerance;
__asm__(".extern D_L01_001DE3F0, 4");
extern f32 rider_carrier_pitch_limit;
__asm__(".extern D_L01_001DE3F4, 4");
extern f32 rider_carrier_pitch_accel;
__asm__(".extern D_L01_001DE3F8, 4");
extern f32 rider_carrier_pitch_speed;
__asm__(".extern D_L01_001DE3FC, 4");
extern f32 rider_carrier_yaw_accel;
__asm__(".extern D_L01_001DE400, 4");
extern f32 rider_carrier_yaw_speed;
__asm__(".extern D_L01_001DE404, 4");
extern f32 rider_carrier_roll_limit;
__asm__(".extern D_L01_001DE408, 4");
extern f32 rider_carrier_roll_speed;
__asm__(".extern D_L01_001DE40C, 4");
extern f32 rider_carrier_roll_accel;
__asm__(".extern D_L01_001DE410, 4");
extern f32 rider_carrier_bank_gain;
extern void vec_set_length(u8 *, Vec4 *, f32);
extern f32 vec3_dot(Vec4 *, u8 *);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 angle_add(f32, f32);
extern void approach_eased(void *, void *, f32, f32, f32, f32);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern f32 rider_carrier_path_speed(u8 *object, u8 *state, f32 value);
extern f32 spline_l01_advance(u8 *object, CarrierPath *path, s32 *index, f32 position, f32 distance);
extern void rider_carrier_path_point(u8 *object, CarrierPathPoints *points, s32 index, void *out, f32 t);
extern void rider_carrier_lean_from_motion_003AC000(u8 *obj, s32 unused, Vec4 *a2, f32 *out1, f32 *out2);

typedef struct {
    u8 pad0[0xC80];
    s32 xC80[4];
    u8 padC90[0x10];
    s32 xCA0[4];
    u8 padCB0[0xD0C - 0xCB0];
    s32 xD0C;
} CarrierMoveState;
/* Moves the carrier along its path with eased speed and steers its rotation. Returns 0 while on
   the way, 1 at the end but not yet turned to match the waypoint cuboid, and 2 once arrived and
   aligned. */
s32 rider_carrier_move(u8 *moby, u8 *pvars) {
    extern f32 vec_length_xy(void *);
    extern f32 vec_distance(void *, void *);
    Vec4 dir;
    Vec4 pos;
    Vec4 rot;
    Vec4 look_point;
    Vec4 d2;
    f32 tmp;
    s32 seg;
    CarrierPath *path;
    u8 *cuboid;
    f32 target_speed;
    f32 g;
    f32 h;
    f32 dot;
    f32 look_ahead;
    f32 max_speed;
    f32 acceleration;
    f32 k;
    f32 fraction;
    s32 result;
    s32 at_end;

    path = (CarrierPath *)map_path_table[*(s32 *)(pvars + 0xD10)];
    cuboid = level_cuboids_l01 + (((CarrierMoveState *)pvars)->xC80[((CarrierMoveState *)pvars)->xD0C] << 7);
    pos.q = *(u128_t *)(moby + 0x10);
    target_speed = rider_carrier_path_speed(moby, pvars, rider_carrier_max_speed * *(f32 *)(pvars + 0xC6C));
    if (*(f32 *)(pvars + 0xD14) < 0.0f) {
        vec_sub_ba(&dir, &path->pts[0], pvars + 0xD60);
    } else {
        seg = *(f32 *)(pvars + 0xD14);
        if (seg == path->count - 1) {
            vec_sub_ba(&dir, pvars + 0xD70, &path->pts[seg]);
        } else {
            vec_sub_ba(&dir, &path->pts[seg + 1], &path->pts[seg]);
        }
    }
    vec_set_length((u8 *)&dir, &dir, 1.0f);
    dot = vec3_dot(&dir, moby + 0xC0);
    if (dot <= 0.0f) {
        max_speed = rider_carrier_turn_speed;
        acceleration = rider_carrier_turn_accel;
    } else {
        dot = dot * rider_carrier_alignment_gain;
        if (1.0f < dot) {
            dot = 1.0f;
        }
        max_speed = rider_carrier_turn_speed + (rider_carrier_max_speed - rider_carrier_turn_speed) * dot;
        acceleration = rider_carrier_turn_accel + (rider_carrier_max_accel - rider_carrier_turn_accel) * dot;
    }
    /* Dead clamp: dot is not read again, so flow deletes both stores, jump2 the empty branch and
     * flow2 the compare (all after register allocation). Until then the compare keeps dot live
     * across the dot <= 0 arm, so dot conflicts with sp there and global.c gives sp $f5 (retail);
     * without it sp shares dot's $f4. Its two extra insns also lengthen path's life, which puts
     * the C54 arm's path + 0x10 ahead of path in priority (retail's $s1/$s2). No live form gives
     * either: retail reads $f4 nowhere after this point, and with the default loaded before the
     * test cse1 reuses it for the else arm's `rider_carrier_turn_speed` (retail reloads it). Precedents: rac2
     * src/pal/levels/06_notak/L06_00405FA8-hz.c (velocity[2] = 0.0f, a dead store giving a value
     * the use that shapes allocation) and the sibling `shuttle_fly_path` (dead clamp of the call
     * result). The bound is arbitrary: 1.0f, 0.0f and -1.0f fail only because cse/gcse share the
     * constant with later code (k + 1.0f, tmp = 0.0f, -1.0f). */
    dot = (2.0f < dot) ? 2.0f : dot;
    k = *(f32 *)(pvars + 0xC6C);
    max_speed = max_speed * k;
    acceleration = acceleration * (((k + 1.0f) + k) * 0.33333334f);
    tmp = 0.0f;
    approach_eased(&tmp, pvars + 0xD18, target_speed, acceleration * 0.00040000002f, acceleration * 0.00040000002f, max_speed * 0.020000001f);
    result = 0;
    fraction = spline_l01_advance(pvars, path, &seg, *(f32 *)(pvars + 0xD14), *(f32 *)(pvars + 0xD18));
    *(f32 *)(pvars + 0xD14) = fraction;
    at_end = 0;
    if (seg >= path->count - 1) {
        seg = path->count - 1;
        at_end = 1;
    }
    g = fraction;
    fraction = fraction - seg;
    if (at_end && 1.0f <= fraction) {
        if (moby[0x20] == 5 && *(s32 *)(pvars + 0xC54) != 0) {
            if (vec_distance(moby + 0x10, &path->pts[0]) < rider_carrier_path_snap_distance) {
                *(f32 *)(pvars + 0xD14) = *(f32 *)(pvars + 0xD14) - (f32)(path->count - 1);
                *(u128_t *)(pvars + 0xD60) = *(u128_t *)&path->pts[0];
                *(f32 *)(pvars + 0xD6C) = -1.0f;
            } else {
                *(f32 *)(pvars + 0xD14) = *(f32 *)(pvars + 0xD14) - (f32)path->count;
                *(u128_t *)(pvars + 0xD60) = *(u128_t *)(moby + 0x10);
                *(f32 *)(pvars + 0xD6C) = vec_distance(moby + 0x10, &path->pts[0]);
            }
            seg = *(f32 *)(pvars + 0xD14);
            fraction = *(f32 *)(pvars + 0xD14) - seg;
        } else {
            result = 2;
            fraction = 1.0f;
            *(f32 *)(pvars + 0xD14) = g - *(f32 *)(pvars + 0xD18) / path->pts[seg].v[3];
        }
    }
    rider_carrier_path_point(pvars, (CarrierPathPoints *)path, seg, moby + 0x10, fraction);
    if (*(s32 *)(pvars + 0xC4C) != 0 && *(s16 *)(pvars + 0x44) == 1) {
        vec_sub_ba(&dir, pvars + 0x30, moby + 0x10);
        rider_carrier_lean_from_motion_003AC000(moby, (s32)pvars, &pos, &rot.f[0], &rot.f[1]);
        rot.f[1] = angle_add(rot.f[1], -fast_atan2(vec_length_xy(&dir), dir.f[2]));
        if (rider_carrier_pitch_limit * 0.017453292f < rot.f[1]) {
            rot.f[1] = rider_carrier_pitch_limit * 0.017453292f;
        } else if (rot.f[1] < -(rider_carrier_pitch_limit * 0.017453292f)) {
            rot.f[1] = -(rider_carrier_pitch_limit * 0.017453292f);
        }
        rot.f[2] = fast_atan2(dir.f[0], dir.f[1]);
    } else {
        if (moby[0x20] == 5 && *(s32 *)(pvars + 0xC58) != 0) {
            rider_carrier_lean_from_motion_003AC000(moby, (s32)pvars, &pos, &rot.f[0], &rot.f[1]);
            rot.f[0] = angle_add(rot.f[0], *(f32 *)(cuboid + 0x70));
            if (rider_carrier_pitch_limit * 0.017453292f < rot.f[1]) {
                rot.f[1] = rider_carrier_pitch_limit * 0.017453292f;
            } else if (rot.f[1] < -(rider_carrier_pitch_limit * 0.017453292f)) {
                rot.f[1] = -(rider_carrier_pitch_limit * 0.017453292f);
            }
            rot.f[1] = angle_add(rot.f[1], *(f32 *)(cuboid + 0x74));
            rot.f[2] = *(f32 *)(moby + 0xF8);
        } else if (moby[0x20] != 5 && seg >= path->count - ((CarrierMoveState *)pvars)->xCA0[((CarrierMoveState *)pvars)->xD0C]) {
            rider_carrier_lean_from_motion_003AC000(moby, (s32)pvars, &pos, &rot.f[0], &rot.f[1]);
            rot.f[0] = -rot.f[0];
            rot.f[1] = -rot.f[1];
            rot.f[0] = angle_add(rot.f[0], *(f32 *)(cuboid + 0x70));
            if (rider_carrier_pitch_limit * 0.017453292f < rot.f[1]) {
                rot.f[1] = rider_carrier_pitch_limit * 0.017453292f;
            } else if (rot.f[1] < -(rider_carrier_pitch_limit * 0.017453292f)) {
                rot.f[1] = -(rider_carrier_pitch_limit * 0.017453292f);
            }
            rot.f[1] = angle_add(rot.f[1], *(f32 *)(cuboid + 0x74));
            rot.f[2] = *(f32 *)(cuboid + 0x78);
        } else if (((0.0f < *(f32 *)(pvars + 0xD6C) && seg == -1) || (*(f32 *)(pvars + 0xD6C) < 0.0f && seg == 0)) && !(moby[0x20] == 5 && *(s32 *)(pvars + 0xC70) == -1 && seg == -1)) {
            rider_carrier_lean_from_motion_003AC000(moby, (s32)pvars, &pos, &rot.f[0], &rot.f[1]);
            rot.f[0] = angle_add(rot.f[0], *(f32 *)(cuboid + 0x70));
            if (rider_carrier_pitch_limit * 0.017453292f < rot.f[1]) {
                rot.f[1] = rider_carrier_pitch_limit * 0.017453292f;
            } else if (rot.f[1] < -(rider_carrier_pitch_limit * 0.017453292f)) {
                rot.f[1] = -(rider_carrier_pitch_limit * 0.017453292f);
            }
            rot.f[1] = angle_add(rot.f[1], *(f32 *)(cuboid + 0x74));
            rot.f[2] = *(f32 *)(moby + 0xF8);
        } else {
            look_ahead = *(f32 *)(pvars + 0xD18) * rider_carrier_look_ahead_factor;
            if (rider_carrier_look_ahead_max < look_ahead) {
                look_ahead = rider_carrier_look_ahead_max;
            } else if (look_ahead < rider_carrier_look_ahead_min) {
                look_ahead = rider_carrier_look_ahead_min;
            }
            h = spline_l01_advance(pvars, path, &seg, *(f32 *)(pvars + 0xD14), look_ahead);
            seg = h;
            rider_carrier_path_point(pvars, (CarrierPathPoints *)path, seg, &look_point, h - seg);
            vec_sub_ab(&d2, &look_point, moby + 0x10);
            rot.f[0] = 0.0f;
            rot.f[1] = -fast_atan2(vec_length_xy(&d2), d2.f[2]);
            if (rider_carrier_pitch_limit * 0.017453292f < rot.f[1]) {
                rot.f[1] = rider_carrier_pitch_limit * 0.017453292f;
            } else if (rot.f[1] < -(rider_carrier_pitch_limit * 0.017453292f)) {
                rot.f[1] = -(rider_carrier_pitch_limit * 0.017453292f);
            }
            rot.f[2] = fast_atan2(d2.f[0], d2.f[1]);
        }
    }
    angle_approach(moby + 0xF4, rot.f[1], pvars + 0xD54, rider_carrier_pitch_accel * 0.017453292f * 0.00040000002f,
                      rider_carrier_pitch_accel * 0.017453292f * 0.00040000002f, rider_carrier_pitch_speed * 0.017453292f * 0.020000001f, 0);
    angle_approach(moby + 0xF8, rot.f[2], pvars + 0xD58, rider_carrier_yaw_accel * 0.017453292f * 0.00040000002f,
                      rider_carrier_yaw_accel * 0.017453292f * 0.00040000002f, rider_carrier_yaw_speed * 0.017453292f * 0.020000001f, 0);
    rot.f[0] = angle_add(rot.f[0], *(f32 *)(pvars + 0xD58) * *(f32 *)(pvars + 0xD18) * rider_carrier_bank_gain);
    if (rider_carrier_roll_limit * 0.017453292f < rot.f[0]) {
        rot.f[0] = rider_carrier_roll_limit * 0.017453292f;
    } else if (rot.f[0] < -(rider_carrier_roll_limit * 0.017453292f)) {
        rot.f[0] = -(rider_carrier_roll_limit * 0.017453292f);
    }
    angle_approach(moby + 0xF0, rot.f[0], pvars + 0xD50, rider_carrier_roll_accel * 0.017453292f * 0.00040000002f,
                      rider_carrier_roll_accel * 0.017453292f * 0.00040000002f, rider_carrier_roll_speed * 0.017453292f * 0.020000001f, 0);
    rot.q = *(u128_t *)(cuboid + 0x70);
    if (result == 2) {
        if (rider_carrier_aim_tolerance < fabs_asm(angle_between(*(f32 *)(moby + 0xF0), rot.f[0]))
            || rider_carrier_aim_tolerance < fabs_asm(angle_between(*(f32 *)(moby + 0xF4), rot.f[1]))
            || rider_carrier_aim_tolerance < fabs_asm(angle_between(*(f32 *)(moby + 0xF8), rot.f[2]))) {
            result = 1;
        }
    }
    return result;
}
/* localdecomp:end func_L01_003AC000 */
