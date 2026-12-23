#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l04_001dfd9c.h"
#include "names/variants/levels/shared/enemies/tyhrranoid_three_eyed_update.h"
#include "vu0.h"

/* localdecomp:start func_L04_00360D80 */
typedef struct {
    char pad0[0x10];
    s32 w10;
    char pad14[0x24 - 0x14];
    f32 f24;
    char pad28[0x44 - 0x28];
    u16 h44;
} TyhrranoidMobyClass;

typedef struct TyhrranoidThreeEyedMoby {
    char pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 b21;
    char pad22[2];
    TyhrranoidMobyClass *cls;
    char pad28[0x2C - 0x28];
    f32 f2C;
    u8 b30;
    u8 b31;
    u16 h32;
    u16 flags;
    char pad36[0x43 - 0x36];
    u8 b43;
    char pad44[0x68 - 0x44];
    struct TyhrranoidThreeEyedVars *pv;
    char pad6C[0x6F - 0x6C];
    u8 b6F;
    char pad70[0x95 - 0x70];
    u8 b95;
    char pad96[2];
    s32 w98;
    char pad9C[0xAA - 0x9C];
    s16 hAA;
    char padAC[0xB2 - 0xAC];
    s16 hB2;
    char padB4[0xD0 - 0xB4];
    vu0_v4 vD0;
    vu0_v4 vE0;
    char padF0[0xF8 - 0xF0];
    f32 fF8;
    char padFC[0x100 - 0xFC];
} TyhrranoidThreeEyedMoby;

typedef struct TyhrranoidThreeEyedVars {
    char pad0[0x30];
    f32 health;
    s16 max_health;
    char pad36[0x38 - 0x36];
    u8 b38;
    u8 b39;
    char pad3A[0x3E - 0x3A];
    u8 b3E;
    u8 b3F;
    f32 f40;
    u8 shot_damage;
    u8 b45;
    u8 b46;
    char pad47[0x58 - 0x47];
    u8 b58;
    char pad59;
    u8 b5A;
    char pad5B[0x5E - 0x5B];
    u8 b5E;
    u8 infected;
    char pad60;
    u8 b61;
    char pad62[0x70 - 0x62];
    f32 f70;
    f32 f74;
    f32 f78;
    f32 f7C;
    f32 f80;
    char pad84[0x9C - 0x84];
    f32 f9C;
    f32 fA0;
    char padA4[0xA8 - 0xA4];
    s32 wA8;
    char padAC[0xBC - 0xAC];
    void *pBC;
    char padC0[0x160 - 0xC0];
    u8 x160[0x10];
    u8 b170;
    u8 b171;
    u8 b172;
    char pad173[0x176 - 0x173];
    u8 b176;
    char pad177[0x17C - 0x177];
    f32 f17C;
    f32 f180;
    f32 f184;
    f32 f188;
    f32 f18C;
    f32 f190;
    f32 f194;
    char pad198[0x19C - 0x198];
    f32 f19C;
    f32 f1A0;
    char pad1A4[0x1A8 - 0x1A4];
    u8 b1A8;
    u8 b1A9;
    s16 h1AA;
    char pad1AC[0x1CC - 0x1AC];
    u8 b1CC;
    u8 b1CD;
    u8 b1CE;
    u8 b1CF;
    char pad1D0[0x1D7 - 0x1D0];
    u8 b1D7;
    u8 b1D8;
    u8 b1D9;
    u8 b1DA;
    u8 b1DB;
    s32 w1DC;
    char pad1E0[0x210 - 0x1E0];
    f32 f210;
    char pad214[0x220 - 0x214];
    vu0_v4 v220;
    void *w230;
    s16 h234;
    char pad236[0x240 - 0x236];
    struct TyhrranoidThreeEyedMoby *w240;
    char pad244[0x250 - 0x244];
    s32 w250;
    char pad254[0x25E - 0x254];
    u8 b25E;
    u8 b25F;
    char pad260[0x2E0 - 0x260];
    s32 w2E0;
    f32 f2E4;
    s32 w2E8;
    f32 f2EC;
    s32 w2F0;
    s16 h2F4;
    char pad2F6[2];
    s32 w2F8;
    struct TyhrranoidThreeEyedMoby *gun;
    s32 w300;
    s32 w304;
    char pad308[0x30C - 0x308];
    s32 w30C;
    long d310;
    s32 w318;
    char pad31C[0x320 - 0x31C];
    vu0_v4 v320;
    vu0_v4 v330;
    char pad340[0x360 - 0x340];
    s32 w360;
    s32 w364;
    char pad368[0x36C - 0x368];
    f32 f36C;
    char pad370[0x374 - 0x370];
    s32 w374;
    char pad378[0x380 - 0x378];
    s32 w380;
    char pad384[0x390 - 0x384];
    u8 x390[0x490 - 0x390];
    vu0_v4 v490;
    s32 w4A0;
    s32 w4A4;
    char pad4A8[0x4B0 - 0x4A8];
    struct TyhrranoidThreeEyedMoby *attached[8];
    s32 w4D0;
    s32 w4D4;
    s32 w4D8;
    s32 w4DC;
    s32 w4E0;
    s32 w4E4;
    char pad4E8[0x4EC - 0x4E8];
    s32 w4EC;
    s32 w4F0;
    char pad4F4[0x4FC - 0x4F4];
    s32 w4FC;
    s32 w500;
    char pad504[0x50C - 0x504];
    s32 w50C;
    s32 w510;
    s32 w514;
    s32 w518;
} TyhrranoidThreeEyedVars;

extern s32 tyhrranoid_three_eyed_init(TyhrranoidThreeEyedMoby *);
extern void moby_sounds_stop(TyhrranoidThreeEyedMoby *, s32);
extern void moby_update_bounds(TyhrranoidThreeEyedMoby *);
extern void damage_queue_add(TyhrranoidThreeEyedMoby *, TyhrranoidThreeEyedMoby *, s32, void *, void *, f32);
extern s32 point_in_shape_group(void *, s32);
extern s32 moby_class_change(TyhrranoidThreeEyedMoby *, s32, s32);
extern s32 challenge_mode_active(void);
extern s32 tyhrranoid_three_eyed_perceive(TyhrranoidThreeEyedMoby *);
extern void tyhrranoid_three_eyed_remove_00360D80(TyhrranoidThreeEyedMoby *, s32);
extern s32 moby_state_table_run(TyhrranoidThreeEyedMoby *, void *);
extern void tyhrranoid_three_eyed_end_frame(TyhrranoidThreeEyedMoby *);
extern s32 game_mode_current;
extern vu0_v4 zero_vector __attribute__((section(".sdata")));
extern vu0_v4 camera_position;
extern u8 tyhrranoid_three_eyed_state_table[] __attribute__((section(".sdata")));
extern s32 D_L04_001DD7A4;
__asm__(".extern D_L04_001DD7A4, 4");
extern f32 challenge_health_scale_alt;
__asm__(".extern D_L04_001DA8B0, 4");
extern f32 challenge_damage_scale_alt;
__asm__(".extern D_L04_001DA8B8, 4");
extern f32 challenge_health_scales[];
extern f32 challenge_damage_scales[];
extern s32 level_current;
extern u8 D_0014275C[];
extern u8 annihilation_alt_scale_flag[];

/* Update of the Three-Eyed Tyhrranoid: runs the setup, hides it and its gun while the mode word
   `game_mode_current` is 2 or (level 13) the point at `camera_position` is outside its shape group,
   swaps in a stronger or alternate model on some levels, then runs perception and the state
   table. */
void tyhrranoid_three_eyed_update(TyhrranoidThreeEyedMoby *moby) {
    TyhrranoidThreeEyedVars *pvars = moby->pv;

    if (moby->state == 0 && tyhrranoid_three_eyed_init(moby) == 0) {
        return;
    }
    if (game_mode_current == 2) {
        if (((u8)moby->flags ^ 1) & 1) {
            moby->w98 = 0;
            moby->flags = (moby->flags | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            pvars->gun->flags |= 0x41;
            pvars->gun->flags &= 0xEFFF;
            pvars->gun->w98 = 0;
            moby_sounds_stop(pvars->gun, 1);
            pvars->w514 = 1;
        }
        return;
    }
    if (pvars->w514 != 0) {
        moby->flags &= 0xFFBE;
        moby->flags |= moby->cls->h44 & 0x1000;
        moby->w98 = moby->cls->w10;
        pvars->gun->flags &= 0xFFBE;
        pvars->gun->flags |= pvars->gun->cls->h44 & 0x1000;
        pvars->gun->w98 = pvars->gun->cls->w10;
        pvars->w514 = 0;
    }
    if (moby->b95 != 5 && pvars->health <= 0.0f) {
        vu0_v4 push;

        moby->w98 = moby->cls->w10;
        moby_update_bounds(moby);
        push = zero_vector;
        damage_queue_add(moby, moby, 0x10000, &moby->pos, &zero_vector, 100.0f);
    }
    if (pvars->w4EC != -1 && moby->b95 != 7 && moby->state != 0 && level_current == 0xD) {
        if (point_in_shape_group(&camera_position, pvars->w4EC) == 0) {
            moby->w98 = 0;
            moby->flags = (moby->flags | 0x41) & 0xEFFF;
            moby_sounds_stop(moby, 1);
            return;
        }
        moby->flags &= 0xFFBE;
        moby->flags |= moby->cls->h44 & 0x1000;
        moby->w98 = moby->cls->w10;
    }
    if (moby->flags & 1) {
        if (pvars->gun != 0) {
            pvars->gun->flags |= 1;
        }
    } else {
        if (pvars->gun != 0) {
            pvars->gun->flags &= 0xFFFE;
        }
    }
    if ((D_L04_001DD7A4 != 0 || D_0014275C[0] != 0 || level_current == 0x16) && pvars->w4FC == 0) {
        if (level_current != 0x16) {
            moby_class_change(moby, 0x1BA2, 0x16E5);
            if (level_current == 0x10 || level_current == 4 || level_current == 9) {
                pvars->max_health = 0x2D;
                pvars->shot_damage = 0x23;
                if (challenge_mode_active() != 0) {
                    pvars->max_health = pvars->max_health * ((level_current == 7 && annihilation_alt_scale_flag[0] != 0) ? challenge_health_scale_alt : challenge_health_scales[level_current]);
                    pvars->shot_damage = pvars->shot_damage * ((level_current == 7 && annihilation_alt_scale_flag[0] != 0) ? challenge_damage_scale_alt : challenge_damage_scales[level_current]);
                }
                pvars->b45 = pvars->shot_damage;
                pvars->b46 = pvars->shot_damage;
                pvars->health = pvars->max_health;
            }
        } else {
            moby_class_change(moby, 0x1F05, 0x16E5);
        }
        moby->hAA = 0x16E5;
        pvars->w4FC = 1;
    } else if (D_0014275C[0] == 0 && pvars->w518 == 0 && (level_current == 0xD || level_current == 0x10 || level_current == 0xC)) {
        pvars->w518 = 1;
        moby_class_change(moby, 0x1F04, 0x16E5);
        moby->hAA = 0x16E5;
    }
    if (tyhrranoid_three_eyed_perceive(moby) != 0) {
        tyhrranoid_three_eyed_remove_00360D80(moby, 1);
        return;
    }
    if (moby_state_table_run(moby, tyhrranoid_three_eyed_state_table) != 0) {
        tyhrranoid_three_eyed_end_frame(moby);
    }
}
/* localdecomp:end func_L04_00360D80 */

/* localdecomp:start func_L04_00361208 */
typedef struct {
    void (*fn0)(TyhrranoidThreeEyedMoby *);
} TyhrranoidHandoffInterface;

typedef struct {
    char pad0[0x10];
    vu0_v4 v10;
    char pad20[0x30 - 0x20];
    vu0_v4 v30;
    char pad40[0x78 - 0x40];
    f32 f78;
    char pad7C[0x80 - 0x7C];
} TyhrranoidPostCuboid;

extern s32 moby_class_change(TyhrranoidThreeEyedMoby *, s32, s32);
extern void moby_sounds_stop(TyhrranoidThreeEyedMoby *, s32);
extern s32 rand_below(s32);
extern void vec_set_length(void *, void *, f32);
extern void walker_set_params(TyhrranoidThreeEyedMoby *, f32, f32, f32, f32);
extern TyhrranoidThreeEyedMoby *moby_spawn(s32, s32);
extern void moby_follow_parent(TyhrranoidThreeEyedMoby *, TyhrranoidThreeEyedMoby *);
extern TyhrranoidHandoffInterface *class_vtable_get_kind0_00361208(s32, s32);
extern void moby_anim_blend(TyhrranoidThreeEyedMoby *, s32, s32, s32);
extern void moby_remove(void *);
extern void moby_set_state(TyhrranoidThreeEyedMoby *, s32, s32);
extern void tyhrranoid_three_eyed_go_dormant_00361208(TyhrranoidThreeEyedMoby *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 skill_point_13_kill_count_marcadia;
__asm__(".extern D_L04_001DD6C8, 4");
extern TyhrranoidThreeEyedMoby *moby_array;
extern TyhrranoidThreeEyedMoby *moby_array_end;
extern TyhrranoidPostCuboid *cuboid_table;
extern vu0_v4 coll_hit_position;
extern s32 level_current;

/* Sets up a Three-Eyed Tyhrranoid: collects the class 0x1BAF mobys as attachments, sets its
   tunables, spawns its gun and picks the starting state. Returns 0 when it instead hands the
   moby to the class 0x19E1 routine, so the update must stop. */
s32 tyhrranoid_three_eyed_init(TyhrranoidThreeEyedMoby *moby) {
    TyhrranoidThreeEyedVars *pvars = moby->pv;
    TyhrranoidThreeEyedMoby **slots;
    void *bc;
    s32 part_count = 0;
    s32 i;
    TyhrranoidThreeEyedMoby *other;
    TyhrranoidPostCuboid *cuboid;
    TyhrranoidHandoffInterface *iface;
    vu0_v4 from;
    vu0_v4 to;

    skill_point_13_kill_count_marcadia = 0;
    pvars->w50C = 0;
    if (pvars->w4E4 != 0) {
        pvars->w4A4 = 1;
    }
    pvars->w4D8 = 0;
    slots = pvars->attached;
    pvars->b3F = 0;
    bc = pvars->x390;
    for (i = 7; i >= 0; i--) {
        pvars->attached[i] = 0;
    }
    if (moby->hAA == 0x1BA2) {
        pvars->w364 = moby->hAA;
        moby_class_change(moby, 0x1BA2, 0x16E5);
    } else {
        pvars->w364 = 0x16E5;
    }
    for (other = moby_array; other < moby_array_end; other++) {
        if (other->hAA == 0x1BAF) {
            slots[part_count] = other;
            other->w98 = 0;
            other->flags = (other->flags | 0x41) & 0xEFFF;
            moby_sounds_stop(other, 1);
            part_count++;
            if (part_count >= 8) {
                break;
            }
        }
    }
    if ((rand_below(2) != 0 || pvars->w4F0 != 0) && pvars->w4F0 != -1) {
        moby->flags |= 0x8000;
    }
    moby->f2C = moby->cls->f24;
    pvars->v490 = moby->pos;
    if (pvars->w304 != -1) {
        cuboid = &cuboid_table[pvars->w304];
        pvars->v320 = cuboid->v30;
        vec_set_length(&pvars->v330, &cuboid->v10, 1.0f);
        pvars->f36C = cuboid->f78;
    } else {
        pvars->v320 = moby->pos;
        pvars->v330 = moby->vD0;
        pvars->f36C = moby->fF8;
    }
    if (pvars->w30C != -1) {
        pvars->w318 = 1;
    }
    if (pvars->w4E4 != 0) {
        pvars->w318 = 1;
    }
    pvars->b170 = 0x19;
    pvars->b1A8 = 5;
    pvars->b171 = 0xF;
    pvars->b1D8 = 0;
    pvars->b1DB = 0x14;
    pvars->b172 = 0x11;
    pvars->b1CE = 6;
    pvars->b1CF = 0xC;
    pvars->b176 = 0x12;
    pvars->b1CC = 0;
    pvars->b1CD = 0;
    pvars->b1D9 = 0;
    pvars->b1DA = 0;
    pvars->b1D7 = 1;
    pvars->b1A9 = 1;
    pvars->f17C = 0.3f;
    pvars->f180 = 0.020000001f;
    pvars->f184 = 0.010000001f;
    pvars->f188 = 0.014f;
    pvars->f18C = 0.00080000004f;
    pvars->f190 = 2.5f;
    pvars->f194 = 0.75f;
    pvars->f19C = 0.35f;
    if (level_current == 0xC) {
        pvars->h1AA = 0x280B;
    }
    pvars->f1A0 = moby->pos.z - 10.0f;
    if (pvars->w250 != 0) {
        pvars->f210 = 1.0f;
    }
    if (level_current == 0xC) {
        pvars->f210 = 0.5f;
    }
    pvars->w1DC = pvars->w4DC;
    if (level_current == 0xD) {
        pvars->f1A0 = moby->pos.z - 30.0f;
    }
    pvars->pBC = bc;
    pvars->f70 = 0.7f;
    pvars->f74 = 0.3f;
    pvars->f78 = 1.0f;
    pvars->f7C = 2.0f;
    pvars->f80 = 1.4835298f;
    pvars->fA0 = 0.34906584f;
    pvars->f9C = 0.008f;
    walker_set_params(moby, 0.0064000003f, 0.120000005f, 0.010053097f, 0.25132743f);
    pvars->b58 = 0x14;
    pvars->b5A = 0xE;
    if (pvars->w4E4 != 0) {
        pvars->f78 = 0.7f;
        pvars->f7C = 0.7f;
        pvars->wA8 |= 4;
        moby->flags |= 0x100;
        pvars->f80 = 12.566371f;
        pvars->w318 = 1;
        pvars->wA8 |= 1;
    }
    if (pvars->max_health == 0) {
        pvars->max_health = 0x14;
        pvars->health = 20.0f;
    }
    pvars->f40 = 1.2f;
    pvars->b38 = 1;
    pvars->b39 = 1;
    if (pvars->w4E0 == 0) {
        pvars->gun = moby_spawn(0x194E, 0x80);
        if (pvars->gun != 0) {
            moby_follow_parent(pvars->gun, moby);
            pvars->gun->h32 = moby->h32;
            pvars->w240 = pvars->gun;
        }
    }
    pvars->b3E = 1;
    pvars->b5E = 0;
    pvars->infected = 0;
    pvars->w2F0 = 0;
    pvars->h2F4 = 0;
    pvars->w2F8 = 0;
    pvars->w360 = 0;
    if (pvars->w250 > 0) {
        iface = class_vtable_get_kind0_00361208(0x19E1, 0x6C);
        pvars->w250 = -1;
        if (moby->b43 != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
        pvars->b25E = 0x1C;
        pvars->b25F = 9;
        iface->fn0(moby);
        if (pvars->gun != 0) {
            moby_remove(pvars->gun);
            pvars->gun = 0;
            pvars->w240 = 0;
        }
        return 0;
    }
    if (pvars->w374 != 0) {
        if (pvars->w380 != 0) {
            pvars->v320 = moby->pos;
        }
        moby_set_state(moby, 0x1A, 7);
        moby->w98 = 0;
        moby->flags = (moby->flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        if (pvars->gun != 0) {
            pvars->gun->flags |= 0x41;
            pvars->gun->flags &= 0xEFFF;
            pvars->gun->w98 = 0;
            moby_sounds_stop(pvars->gun, 1);
        }
    } else if (pvars->w4E0 != 0) {
        tyhrranoid_three_eyed_go_dormant_00361208(moby);
    } else {
        moby_set_state(moby, 1, 1);
        if (moby->b43 != 0) {
            moby_anim_blend(moby, 0, 0, 0);
        }
        if (pvars->w4A0 != 0 && moby->b43 != 4) {
            moby_anim_blend(moby, 4, 0, 0);
        }
        if (pvars->d310 != -1) {
            moby_set_state(moby, 5, 6);
        }
        if (pvars->w300 != -1) {
            moby_set_state(moby, 2, -1);
        } else if (pvars->w318 == 0) {
            moby_set_state(moby, 4, -1);
        }
    }
    if (level_current == 0x10 && pvars->w4E4 != 0) {
        vec_set_length(&from, &moby->vE0, 2.0f);
        vec_set_length(&from, &moby->vE0, -1.0f);
        if (coll_line(&from, &to, 0, moby, 0) != 0) {
            moby->pos = coll_hit_position;
        }
    }
    return 1;
}
/* localdecomp:end func_L04_00361208 */

/* localdecomp:start func_L04_00361948 */
extern void moby_joint_matrix(void *, s32, void *);
extern void moby_play_sound();
extern u8 *muzzle_flash_spawn(void *, void *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern void vec3_lerp(void *, void *, void *, f32);
extern void moby_point_position(void *, s32, void *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void bolt_projectile_spawn(void *, void *, void *, s32, f32);
extern s32 level_current;
extern f32 tyhrranoid_three_eyed_shot_speed;
__asm__(".extern D_L04_001DD6E4, 4");

/* Fires one shot of the volley: muzzle flash, then a projectile whose direction blends from the
   aim point towards the gun's forward by n / dd, if nothing blocks the barrel. Infected ones
   fire with the extra damage flag 0x10000. */
void tyhrranoid_three_eyed_volley_fire(u8 *moby, u8 *pvars, s32 shot, s32 shot_count) {
    vu0_v4 to_aim;
    vu0_v4 forward;
    vu0_v4 velocity;
    vu0_v4 muzzle[4];
    vu0_v4 a;
    vu0_v4 b;

    moby_joint_matrix(*(void **)(pvars + 0x2FC), 0, muzzle);
    moby_play_sound(0, 0, moby);
    a = muzzle[3];
    b = muzzle[0];
    muzzle_flash_spawn(moby, &a, &b, 0.649999976f);
    vec_sub_ba(&to_aim, pvars + 0x220, &muzzle[3]);
    vec_set_length(&to_aim, &to_aim, tyhrranoid_three_eyed_shot_speed * 0.0200000014f);
    if (*(s32 *)(pvars + 0x4E4) == 0) {
        if (angle_between(*(f32 *)(moby + 0xF8), fast_atan2(*(f32 *)(pvars + 0x220) - *(f32 *)(moby + 0x10), *(f32 *)(pvars + 0x224) - *(f32 *)(moby + 0x14))) > 1.04719758f) {
            vec_set_length(&to_aim, &muzzle[0], tyhrranoid_three_eyed_shot_speed * 0.0200000014f);
        }
    }
    vec_set_length(&forward, &muzzle[0], tyhrranoid_three_eyed_shot_speed * 0.0200000014f);
    vec3_lerp(&velocity, &to_aim, &forward, (f32)shot / (f32)shot_count);
    if (level_current == 0xD) {
        if (velocity.z < -0.17453292f) {
            velocity.z = -0.17453292f;
        }
    }
    moby_point_position(*(void **)(pvars + 0x2FC), 0, &b);
    moby_point_position(moby, 0, &a);
    if (coll_line(&a, &b, 0x10, moby, 0) == 0) {
        if (pvars[0x5F] != 0) {
            bolt_projectile_spawn(moby, &velocity, &muzzle[3], 0x10001, pvars[0x44]);
        } else {
            bolt_projectile_spawn(moby, &velocity, &muzzle[3], 1, pvars[0x44]);
        }
    }
}
/* localdecomp:end func_L04_00361948 */

/* localdecomp:start func_L04_00361BD0 */
extern void vec_set_length(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 vec3_dot(void *, void *);
extern f32 angle_sub(f32, f32);
extern f32 angle_add(f32, f32);
extern s32 walker_step_with_params(void *, void *, s32, f32, f32, f32, f32);
extern s32 walker_turn_towards(void *, f32);
extern f32 tyhrranoid_three_eyed_yaw_limit_degrees;
__asm__(".extern D_L04_001DD6E0, 4");
extern f32 tyhrranoid_three_eyed_post_step_distance;
__asm__(".extern D_L04_001DD6CC, 4");

/* Moves the Tyhrranoid towards the point t along its post direction and turns its yaw towards a
   heading swung from the post yaw by the angle to the aim point, clamped to `tyhrranoid_three_eyed_yaw_limit_degrees`
   degrees. */
void tyhrranoid_three_eyed_guard_move(u8 *moby, u8 *pvars, f32 distance) {
    vu0_v4 point;
    vu0_v4 to_aim;
    f32 swing;
    f32 max_swing;

    vec_set_length(&point, pvars + 0x330, tyhrranoid_three_eyed_post_step_distance * distance);
    vec_add_ab(&point, &point, pvars + 0x320);
    vec_sub_ab(&to_aim, pvars + 0x220, &point);
    swing = 3.1415927f - angle_between(*(f32 *)(pvars + 0x36C), fast_atan2(to_aim.x, to_aim.y));
    max_swing = tyhrranoid_three_eyed_yaw_limit_degrees * 0.017453292f;
    if (max_swing < swing) {
        swing = max_swing;
    }
    if (0.0f < vec3_dot(pvars + 0x330, &to_aim)) {
        swing = angle_sub(*(f32 *)(pvars + 0x36C), swing);
    } else {
        swing = angle_add(*(f32 *)(pvars + 0x36C), swing);
    }
    walker_step_with_params(moby, &point, 0x10, fast_atan2(point.x - *(f32 *)(moby + 0x10), point.y - *(f32 *)(moby + 0x14)), -1.0f, -1.0f, -1.0f);
    walker_turn_towards(moby, swing);
}
/* localdecomp:end func_L04_00361BD0 */

/* localdecomp:start func_L04_00361D20 */
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 tyhrranoid_three_eyed_yaw_limit_degrees;
__asm__(".extern D_L04_001DD6E0, 4");

/* Returns 1 when pvar +0x308 is set, the Tyhrranoid is not infected, and the aim point lies
   within `tyhrranoid_three_eyed_yaw_limit_degrees` degrees of directly behind the post yaw. */
s32 tyhrranoid_three_eyed_target_behind_post(void *moby, u8 *pvars) {
    vu0_v4 to_aim;
    if (*(s32 *)(pvars + 0x308) == 0) {
        return 0;
    }
    if (pvars[0x5F] != 0) {
        return 0;
    }
    vec_sub_ba(&to_aim, pvars + 0x220, pvars + 0x320);
    if (3.1415927f - angle_between(*(f32 *)(pvars + 0x36C), fast_atan2(to_aim.x, to_aim.y)) < tyhrranoid_three_eyed_yaw_limit_degrees * 0.017453292f) {
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L04_00361D20 */

/* localdecomp:start func_L04_00361DB8 */
/* Always returns 0; it tests the state (+0x20) and animation (+0x95) but both paths give 0. */
s32 tyhrranoid_three_eyed_can_react_stub(u8 *moby) {
    u8 sequence;
    if ((u32)(moby[0x20] - 0x12) >= 7) {
        sequence = moby[0x95];
        if (sequence != 5 && sequence != 8 && sequence != 7) {
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L04_00361DB8 */

/* localdecomp:start func_L04_00361DF8 */
typedef struct {
    char pad0[0x80];
    vu0_v4 pos;
    char pad90[0xD0 - 0x90];
    vu0_v4 vD0;
    char padE0[0x25C0 - 0xE0];
    void *moby;
} TyhrranoidHeroRecord;

typedef struct {
    char pad0[0x6C];
    f32 f6C;
    char pad70[0xF0 - 0x70];
} TyhrranoidWeaponRow;

extern void moby_update_bounds(TyhrranoidThreeEyedMoby *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(TyhrranoidThreeEyedMoby *);
extern s32 tyhrranoid_three_eyed_can_react_stub_00361DF8(TyhrranoidThreeEyedMoby *, TyhrranoidThreeEyedVars *);
extern void moby_set_state(TyhrranoidThreeEyedMoby *, s32, s32);
extern void moby_anim_blend(TyhrranoidThreeEyedMoby *, s32, s32, s32);
extern f32 vec_distance_xy(void *, void *);
extern void moby_attach_to_joint(TyhrranoidThreeEyedMoby *, TyhrranoidThreeEyedMoby *, s32, s32);
extern s32 func_L01_00452FB0(TyhrranoidThreeEyedMoby *, void *, s32, s32, s32);
extern void moby_play_sound(s32, s32, TyhrranoidThreeEyedMoby *);
extern void alert_group_e81e0(s32, s32);
extern void tyhrranoid_l04_group_alert(TyhrranoidThreeEyedMoby *);
extern s32 enemy_infection_update(TyhrranoidThreeEyedMoby *, void *, s32);
extern void skill_point_award(s32);
extern void tyhrranoid_three_eyed_die(TyhrranoidThreeEyedMoby *);
extern void enemy_roster_add(TyhrranoidThreeEyedMoby *, s32);
extern void enemy_find_target(TyhrranoidThreeEyedMoby *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 point_in_shape_group(void *, s32);
extern vu0_v4 camera_transform_marcadia;
extern TyhrranoidThreeEyedMoby *D_L04_001E0E78;
extern TyhrranoidWeaponRow weapon_table_marcadia[];
extern u8 nitro_weapon_row[];
extern s32 skill_point_23_kill_count_marcadia;
extern s32 frame_counter;
extern s32 level_current;
extern TyhrranoidHeroRecord hero;

/* Perception and damage for the Three-Eyed Tyhrranoid: handles hits, infection and death, keeps
   the gun on its joint and looks for targets every 8th frame. Returns 1 when it has died and
   must be removed. */
s32 tyhrranoid_three_eyed_perceive(TyhrranoidThreeEyedMoby *moby) {
    TyhrranoidThreeEyedVars *pvars = moby->pv;
    s32 i;
    s32 old_health;
    s32 reaction;
    u8 t;

    if (0.0f < pvars->health) {
        for (i = 0; i < 8; i++) {
            if (pvars->attached[i] != 0) {
                pvars->attached[i]->w98 = pvars->attached[i]->cls->w10;
                moby_update_bounds(pvars->attached[i]);
            }
        }
    }
    if (moby->b31 != 0 && vec_distance_squared(&camera_transform_marcadia, &moby->pos) < 576.0f) {
        moby_ground_probe(moby);
        moby->b6F = 0x16;
    }
    if (pvars->b3E == 2) {
        tyhrranoid_three_eyed_die(moby);
        return 1;
    }
    if (pvars->b61 == 0x3F && tyhrranoid_three_eyed_can_react_stub_00361DF8(moby, pvars) != 0) {
        moby_set_state(moby, 0x1D, -1);
        if (moby->b43 != 0x14) {
            moby_anim_blend(moby, 0x14, 1, 2);
        }
    }
    if (D_L04_001E0E78 != 0 && tyhrranoid_three_eyed_can_react_stub_00361DF8(moby, pvars) != 0 &&
        vec_distance_xy(&moby->pos, &D_L04_001E0E78->pos) < 6.0f &&
        pvars->health <= (weapon_table_marcadia + nitro_weapon_row[0])->f6C) {
        moby_set_state(moby, 0x1D, -1);
        if (moby->b43 != 0x14) {
            moby_anim_blend(moby, 0x14, 1, 2);
        }
    }
    if (pvars->gun != 0) {
        moby_attach_to_joint(moby, pvars->gun, 0, 0);
    }
    old_health = pvars->health;
    if (pvars->w4E4 != 0) {
        reaction = func_L01_00452FB0(moby, pvars->x160, 0, 0, 1);
        if (reaction != 0) {
            if (reaction >= 2) {
                moby_play_sound(5, 0, moby);
            }
            for (i = 0; i < 8; i++) {
                if (pvars->attached[i] != 0) {
                    pvars->attached[i]->w98 = 0;
                    moby_update_bounds(pvars->attached[i]);
                }
            }
            if (moby->b21 != 0xFF) {
                alert_group_e81e0(moby->b21, 0);
            }
            tyhrranoid_l04_group_alert(moby);
        }
    } else if (func_L01_00452FB0(moby, pvars->x160, 0, 0, 0) != 0) {
        moby_play_sound(5, 0, moby);
        for (i = 0; i < 8; i++) {
            if (pvars->attached[i] != 0) {
                pvars->attached[i]->w98 = 0;
                moby_update_bounds(pvars->attached[i]);
            }
        }
        if (moby->b21 != 0xFF) {
            alert_group_e81e0(moby->b21, 0);
        }
        tyhrranoid_l04_group_alert(moby);
    }
    if (pvars->health < (f32)old_health) {
        pvars->w2F8 = 1;
        tyhrranoid_l04_group_alert(moby);
    }
    enemy_infection_update(moby, &pvars->health, 0);
    if (pvars->infected != 0 && level_current == 0x16 && pvars->w50C == 0) {
        pvars->w50C = 1;
        if (++skill_point_23_kill_count_marcadia >= 15) {
            skill_point_award(0x17);
        }
    }
    if (pvars->b5E != 0) {
        tyhrranoid_three_eyed_die(moby);
        return 1;
    }
    if (((*(unsigned long *)&moby->b30 & 0x104100000000L) != 0x4100000000L || moby->w98 != 0) && 0.0f < pvars->health) {
        if (pvars->infected != 0) {
            enemy_roster_add(moby, 5);
        } else if (level_current != 9 || moby->hB2 == 0xCA || moby->b95 == 3 || moby->b95 == 5) {
            enemy_roster_add(moby, 3);
        }
    }
    if ((moby->hB2 + 8) % 8 == frame_counter % 8) {
        if (pvars->infected != 0) {
            if (moby->b95 == 1) {
                enemy_find_target(moby, pvars->w2E0, 0, 0, 0, 0, 3, 0, 0, 0, pvars->f2E4, 10.0f, 1.0f);
            } else {
                enemy_find_target(moby, pvars->w2E8, 0, 0, 0, 0, 3, 0, 0, 0, pvars->f2EC, 10.0f, 1.0f);
            }
        } else if (moby->b95 == 1 || moby->b95 == 8) {
            enemy_find_target(moby, pvars->w2E0, 0, 0, 0, 0, 1, pvars->w500 != 0, 0, pvars->w510 != 0, pvars->f2E4, 10.0f, 1.0f);
        } else {
            enemy_find_target(moby, pvars->w2E8, 0, 0, 0, 0, 1, pvars->w500 != 0, 0, pvars->w510 != 0, pvars->f2EC, 10.0f, 1.0f);
        }
    }
    if (pvars->w4D0 != -1 && pvars->w4D4 != -1 && (pvars->h234 != 1 || level_current == 0x1D)) {
        t = moby->b95;
        if (t == 1 || t == 4 || t == 2 || (level_current == 0x1D && t == 3)) {
            if (point_in_shape_group(&hero.pos, pvars->w4D0) != 0) {
                pvars->w4D8 = 1;
                pvars->w230 = hero.moby;
                pvars->v220 = hero.vD0;
            } else {
                pvars->w4D8 = 0;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L04_00361DF8 */

/* localdecomp:start func_L04_00362490 */
typedef struct {
    void (*fn0)(void *);
    void (*fn4)(void *);
} Iface;

typedef struct {
    char pad0[0x240];
    s32 unk240;
    char pad244[0x250 - 0x244];
    s32 unk250;
    char pad254[0x2FC - 0x254];
    void *unk2FC;
    char pad300[0x4E0 - 0x300];
    s32 unk4E0;
} Vars;

typedef struct {
    char pad0[0x68];
    Vars *vars;
} Moby;

extern void moby_remove(void *);
extern Iface *class_vtable_get_kind0(s32, s32);
extern void tyhrranoid_three_eyed_go_dormant(Moby *);

/* Removes a dead Tyhrranoid and its gun. Depending on its pvars it instead goes through the
   class 0x19E1 routine (with a second call when arg1 is set) or through `tyhrranoid_three_eyed_go_dormant`. */
void tyhrranoid_three_eyed_remove(Moby *moby, s32 extra) {
    Vars *pvars = moby->vars;
    Iface *iface;

    if (pvars->unk2FC != 0) {
        moby_remove(pvars->unk2FC);
        pvars->unk2FC = 0;
        pvars->unk240 = 0;
    }
    if (pvars->unk250 != 0) {
        iface = class_vtable_get_kind0(6625, 108);
        iface->fn0(moby);
        if (extra != 0) {
            iface->fn4(moby);
        }
    } else if (pvars->unk4E0 != 0) {
        tyhrranoid_three_eyed_go_dormant(moby);
    } else {
        moby_remove(moby);
    }
}
/* localdecomp:end func_L04_00362490 */
