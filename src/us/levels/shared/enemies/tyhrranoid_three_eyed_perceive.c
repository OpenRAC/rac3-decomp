#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "structs/shared_enemies_records.h"
#include "structs/weapon.h"


extern void moby_update_bounds_us(void *);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void tyhrranoid_three_eyed_die(void *);
extern s32 tyhrranoid_three_eyed_can_react_stub(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern f32 vec_distance_xy_us(void *, void *);
extern void moby_attach_to_joint(void *, void *, s32, s32);
extern s32 enemy_take_hit_us(void *, void *, s32, s32, s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void alert_group_e81e0(s32, s32);
extern void tyhrranoid_l04_group_alert(void *);
extern s32 enemy_infection_update_us(void *, void *, s32);
extern void skill_point_award(s32);
extern void enemy_roster_add(void *, s32);
extern s32 enemy_find_target(void *, s32, s32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 point_in_shape_group(void *, s32);

/* localdecomp:start func_L04_00360DF0 */
extern u8 camera_transform_marcadia_us[];
extern u8 *D_001E0EF8_sda;
extern s32 D_001D545C_sda_00360DF0;
extern s32 D_001D67C4_sda;
extern s32 D_001DF9C0_sda;
extern u8 nitro_weapon_row_us[];
__asm__(".extern D_00142637, 16");
extern struct WeaponRow weapon_table_marcadia_us[];
extern struct Hero hero_us;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
} TyhrranoidThreeEyedPerceiveRecordUnk24;


/* Per-frame update of an enemy: syncs its eight child mobys, runs the hero-contact check, handles
 * death and removal, damage and animation blending, counts kills toward an unlock, and sets the lit
 * effect. Returns 1 when done, else 0. */
s32 tyhrranoid_three_eyed_perceive_us(struct Moby *a0) {
    struct TyhrranoidThreeEyedVars *pv = a0->pvar;
    u8 **pp;
    s32 i;
    s32 ival;
    f32 fl;
    s32 r;
    s32 x;
    s32 tix;
    struct WeaponRow *row;
    s32 cnt;
    u8 *hp;
    struct TyhrranoidThreeEyedPerceiveHero *hero;

    if (pv->damage.health > 0.0f) {
        pp = (u8 **)&pv->unk_4A8[8];
        for (i = 0; i < 8; i++) {
            if (pp[i] != 0) {
                ((struct TyhrranoidThreeEyedPerceiveRecord *)pp[i])->unk_98 = ((TyhrranoidThreeEyedPerceiveRecordUnk24 *)((struct TyhrranoidThreeEyedPerceiveRecord *)pp[i])->unk_24)->unk_10;
                moby_update_bounds_us(pp[i]);
            }
        }
    }
    if (a0->in_view != 0) {
        if (vec_distance_squared(camera_transform_marcadia_us, &a0->position) < 576.0f) {
            moby_ground_probe(a0);
            a0->shadow_range = 0x16;
        }
    }
    if (pv->damage.life_state == 2) {
        tyhrranoid_three_eyed_die(a0);
        return 1;
    }
    if (pv->damage.unk_31[0] == 0x3F) {
        if (tyhrranoid_three_eyed_can_react_stub(a0, pv) != 0) {
            moby_set_state(a0, 0x1D, -1);
            if (a0->cur_seq != 0x14) {
                moby_anim_blend_us(a0, 0x14, 1, 3);
            }
        }
    }
    if (D_001E0EF8_sda != 0) {
        if (tyhrranoid_three_eyed_can_react_stub(a0, pv) != 0) {
            if (vec_distance_xy_us(&a0->position, D_001E0EF8_sda + 0x10) < 6.0f) {
                tix = nitro_weapon_row_us[0];
                row = weapon_table_marcadia_us + tix;
                if (pv->damage.health <= row->damage) {
                    moby_set_state(a0, 0x1D, -1);
                    if (a0->cur_seq != 0x14) {
                        moby_anim_blend_us(a0, 0x14, 1, 3);
                    }
                }
            }
        }
    }
    if (pv->gun != 0) {
        moby_attach_to_joint(a0, pv->gun, 0, 0);
    }
    hp = (u8 *)(s32)pv->damage.health;
    if (pv->unk_4E4 != 0) {
        fl = (f32)(s32)hp;
        r = enemy_take_hit_us(a0, pv->unk_160, 0, 0, 1);
        if (r != 0) {
            if (r >= 2) {
                moby_play_sound_us(5, 0, a0);
            }
            pp = (u8 **)&pv->unk_4A8[8];
            for (i = 0; i < 8; i++) {
                if (pp[i] != 0) {
                    ((struct TyhrranoidThreeEyedPerceiveRecord *)pp[i])->unk_98 = 0;
                    moby_update_bounds_us(pp[i]);
                }
            }
            if (a0->group != 0xFF) {
                alert_group_e81e0(a0->group, 0);
            }
            tyhrranoid_l04_group_alert(a0);
        }
    } else {
        fl = (f32)(s32)hp;
        r = enemy_take_hit_us(a0, pv->unk_160, 0, 0, 0);
        if (r != 0) {
            moby_play_sound_us(5, 0, a0);
            pp = (u8 **)&pv->unk_4A8[8];
            for (i = 0; i < 8; i++) {
                if (pp[i] != 0) {
                    ((struct TyhrranoidThreeEyedPerceiveRecord *)pp[i])->unk_98 = 0;
                    moby_update_bounds_us(pp[i]);
                }
            }
            if (a0->group != 0xFF) {
                alert_group_e81e0(a0->group, 0);
            }
            tyhrranoid_l04_group_alert(a0);
        }
    }
    if (pv->damage.health < fl) {
        pv->unk_2F8 = 1;
        tyhrranoid_l04_group_alert(a0);
    }
    enemy_infection_update_us(a0, &pv->damage, 0);
    if (pv->damage.infected != 0) {
        if (D_001D545C_sda_00360DF0 == 0x16) {
            if (pv->unk_50C == 0) {
                cnt = D_001D67C4_sda;
                pv->unk_50C = 1;
                cnt = cnt + 1;
                D_001D67C4_sda = cnt;
                if (cnt >= 15) {
                    skill_point_award(0x17);
                }
            }
        }
    }
    if (pv->damage.swallowed != 0) {
        tyhrranoid_three_eyed_die(a0);
        return 1;
    }
    if (!((*(unsigned long *)&a0->update_dist & 0x104100000000UL) == 0x4100000000UL && a0->collision == 0)) {
        if (pv->damage.health > 0.0f) {
            if (pv->damage.infected != 0) {
                enemy_roster_add(a0, 5);
            } else if (D_001D545C_sda_00360DF0 != 9 || (s16)a0->uid == 0xCA || a0->behavior == 3 || a0->behavior == 5) {
                enemy_roster_add(a0, 3);
            }
        }
    }
    x = D_001DF9C0_sda;
    if (((s16)a0->uid + 8) % 8 == x % 8) {
        if (pv->damage.infected != 0) {
            if (a0->behavior == 1) {
                enemy_find_target(a0, pv->unk_2E0, 0, 0, 0, 0, 3, 0, 0, 0, pv->unk_2E4, 10.0f, 1.0f);
            } else {
                enemy_find_target(a0, pv->unk_2E8, 0, 0, 0, 0, 3, 0, 0, 0, pv->unk_2EC, 10.0f, 1.0f);
            }
        } else if (a0->behavior == 1 || a0->behavior == 8) {
            enemy_find_target(a0, pv->unk_2E0, 0, 0, 0, 0, 1, pv->unk_500 != 0, 0, pv->unk_510 != 0, pv->unk_2E4, 10.0f, 1.0f);
        } else {
            enemy_find_target(a0, pv->unk_2E8, 0, 0, 0, 0, 1, pv->unk_500 != 0, 0, pv->unk_510 != 0, pv->unk_2EC, 10.0f, 1.0f);
        }
    }
    if (pv->area_index == -1) {
        return 0;
    }
    if (pv->area_index_4D4 == -1) {
        return 0;
    }
    if (pv->target_info.valid == 1) {
        if (D_001D545C_sda_00360DF0 != 0x1D) {
            goto fail;
        }
    }
    if (a0->behavior != 1 && a0->behavior != 4 && a0->behavior != 2) {
        if (D_001D545C_sda_00360DF0 != 0x1D) {
            return 0;
        }
        if (a0->behavior != 3) {
            return 0;
        }
    }
    hp = &hero_us.pos;
    if (point_in_shape_group(hp, pv->area_index) != 0) {
        hero = hp - 0x80;
        pv->unk_4D8 = 1;
        pv->target_info.target = hero->unk_25C0;
        pv->target_info.position = hero->body_center;
    } else {
        pv->unk_4D8 = 0;
    }
fail:
    return 0;
}
/* localdecomp:end func_L04_00360DF0 */
