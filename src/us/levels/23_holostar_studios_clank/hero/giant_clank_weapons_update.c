#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/hero_types.h"

extern struct Hero hero_us;

/* localdecomp:start func_L23_004BF210 */
extern struct Pad *hero_pad_us;
extern s32 giant_clank_arm_sequence;
__asm__(".extern D_L23_001DBDAC, 4");
extern f32 giant_clank_size_scale_us;
__asm__(".extern D_L23_001DBD0C, 4");
extern struct Moby *holostar_boss_moby;
extern s32 func_L01_004606E8(s32, s32, s32, s32);
extern s32 charge_shot_exists(void *);
extern void func_L01_005110E8(void *, s32, f32, f32, f32);
extern void charge_shot_hold(void *, GiantClankWeaponsUpdateView, s32);
extern f32 approach_float_us(f32 *, f32, f32);
extern void func_L01_00439D70(void *, void *);
extern u8 *func_L01_00439CB8(void *, s32, s32, s32);
extern void func_L01_0043A1E8(void *, u8 *, s32, s32, s32, s32);
extern void func_L01_00439E10(void *, void *);
extern s32 text_fit_scale_forward_us(void *);
extern void moby_point_position_us(void *, s32, void *);
extern void func_L01_00450E48(void *, void *, f32, f32, f32);
extern f32 vec3_scale_in_place_us(f32, f32);
extern f32 angle_between_us(f32, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern u8 *auto_l23_aim_find_target(void *, GiantClankWeaponsUpdateView *, GiantClankWeaponsUpdateView *, f32, f32, void *, void *, void *);
extern s32 func_L01_004F4E70(s32, s32);
extern u8 *giant_clank_projectile_spawn_us(void *src, GiantClankWeaponsUpdateView *pos, s32 arg);

/* Handles the weapons of body kind 2 (probably Giant Clank): triangle fires a special attack with
   a cooldown, and holding circle raises an arm animation layer and fires two shots at the
   auto-aim target every few frames. */
void giant_clank_weapons_update_us(void)
{
    GiantClankWeaponsUpdateView buf;
    GiantClankWeaponsUpdateView q;
    s32 a[3];
    s32 far;
    s32 i;
    f32 ang;

    if (hero_us.land_lockout != 0 || hero_us.state == 0x74) {
        return;
    }
    if (hero_us.state == 1 && (*(GiantClankHeroState *)&hero_us).charge_shot_timer == 0 && func_L01_004606E8(0x10, 7, 0, 0) != 0 && charge_shot_exists(hero_us.body_moby) == 0) {
        (*(GiantClankHeroState *)&hero_us).charge_shot_timer = 0xB4;
        func_L01_005110E8(&buf, 1, 2.0f, -2.1f, 8.7f);
        charge_shot_hold(hero_us.body_moby, buf, 1);
    }
    far = 1;
    if (hero_us.state == 0x61 || hero_us.state == 0x62) {
        far = 0;
    }
    if ((*(GiantClankHeroState *)&hero_us).unk_1A8C != 0) {
        if ((*(GiantClankHeroState *)&hero_us).unk_1A80 != 0) {
            if ((*(GiantClankHeroState *)&hero_us).unk_1A80->unk_05 & 2) {
                (*(GiantClankHeroState *)&hero_us).unk_1A90 = 1;
            }
            if ((*(GiantClankHeroState *)&hero_us).unk_1A90 != 0) {
                if ((*(GiantClankHeroState *)&hero_us).unk_1A80->unk_08 == 0.0f) {
                    func_L01_00439D70(hero_us.body_moby, &hero_us.unk_1A80);
                    (*(GiantClankHeroState *)&hero_us).unk_1A8C = 0;
                    return;
                }
                approach_float_us(&(*(GiantClankHeroState *)&hero_us).unk_1A80->unk_08, 0.0f, 0.07f);
            }
        } else {
            (*(GiantClankHeroState *)&hero_us).unk_1A8C = 0;
        }
        if ((*(GiantClankHeroState *)&hero_us).unk_1A8C != 0) {
            if (!(hero_pad_us->held & 0x20) || !far) {
                if ((*(GiantClankHeroState *)&hero_us).unk_1A80 != 0) {
                    if ((*(GiantClankHeroState *)&hero_us).unk_1A80->unk_05 & 2) {
                        (*(GiantClankHeroState *)&hero_us).unk_1A90 = 1;
                    }
                    if ((*(GiantClankHeroState *)&hero_us).unk_1A90 != 0) {
                        if ((*(GiantClankHeroState *)&hero_us).unk_1A80->unk_08 == 0.0f) {
                            func_L01_00439D70(hero_us.body_moby, &hero_us.unk_1A80);
                            (*(GiantClankHeroState *)&hero_us).unk_1A8C = 0;
                            return;
                        }
                        approach_float_us(&(*(GiantClankHeroState *)&hero_us).unk_1A80->unk_08, 0.0f, 0.07f);
                    }
                } else {
                    (*(GiantClankHeroState *)&hero_us).unk_1A8C = 0;
                }
            } else {
                (*(GiantClankHeroState *)&hero_us).unk_1A90 = 0;
            }
            if ((*(GiantClankHeroState *)&hero_us).unk_1A8C != 0) {
                goto active;
            }
        }
    }
    if (far && func_L01_004606E8(0x20, 8, 0, 0) != 0) {
        u8 *t = func_L01_00439CB8(hero_us.body_moby, 2, giant_clank_arm_sequence, 0xFC0);
        (*(GiantClankHeroState *)&hero_us).unk_1A90 = 0;
        (*(GiantClankHeroState *)&hero_us).unk_1A80 = (GiantClankArmLayer *)t;
        if (t != 0) {
            (*(GiantClankHeroState *)&hero_us).unk_1A8C = 1;
            func_L01_0043A1E8(hero_us.body_moby, t, 0xD, 0, 9, 1);
        }
    }
    if ((*(GiantClankHeroState *)&hero_us).unk_1A8C == 0) {
        return;
    }
active:
    if ((*(GiantClankHeroState *)&hero_us).unk_1A80 == 0 || (*(GiantClankHeroState *)&hero_us).unk_1A90 != 0) {
        return;
    }
    approach_float_us(&(*(GiantClankHeroState *)&hero_us).unk_1A80->unk_08, 1.0f, 0.13f);
    (*(GiantClankHeroState *)&hero_us).unk_1A80->unk_28 = 2.0f;
    func_L01_00439E10(hero_us.body_moby, (*(GiantClankHeroState *)&hero_us).unk_1A80);
    text_fit_scale_forward_us(&hero_us.unk_1A94);
    if ((*(GiantClankHeroState *)&hero_us).unk_1A80->unk_21 != 4 || (*(GiantClankHeroState *)&hero_us).unk_1A94 != 0) {
        return;
    }
    (*(GiantClankHeroState *)&hero_us).unk_1A94 = 5;
    for (i = 0; i < 2; i++) {
        u8 *t = 0;
        moby_point_position_us(hero_us.body_moby, i + 3, &buf);
        func_L01_00450E48(hero_us.body_moby, &buf, giant_clank_size_scale_us * 1.4f, 0.0f, 0.0f);
        if (holostar_boss_moby != 0) {
            ang = vec3_scale_in_place_us(holostar_boss_moby->position.x - hero_us.pos.x, holostar_boss_moby->position.y - hero_us.pos.y);
            if (angle_between_us(hero_us.rot.z, ang) < DEG_TO_RAD(55.0f) && vec_distance_xy_us(&hero_us.pos, &holostar_boss_moby->position) < 50.0f) {
                t = (u8 *)holostar_boss_moby;
            }
        }
        if (t == 0) {
            q = *(GiantClankWeaponsUpdateView *)&hero_us.facing_dir;
            t = auto_l23_aim_find_target((struct Moby *)hero_us.body_moby, &buf, &q, DEG_TO_RAD(20.0f), 10000.0f, &a[0], &a[1], &a[2]);
        }
        func_L01_004F4E70(5, 0);
        giant_clank_projectile_spawn_us((struct Moby *)hero_us.body_moby, &buf, (s32)t);
    }
}
/* localdecomp:end func_L23_004BF210 */
