#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/pad.h"
#include "structs/moby.h"
#include "structs/weapon.h"
#include "structs/render_types.h"

/* localdecomp:start func_L01_0033CCA8 */
#include "vu0.h"


typedef struct {
    vu0_q unk_00;
    void *unk_10;
    s32 unk_14;
    u8 unk_18;
    u8 unk_19;
    u16 unk_1A;
    f32 damage;
    s32 unk_20;
    u8 pad24[0xC];
} ArcWeaponDamage;


extern LockOnDrawSpritesPalView D_L01_00278C40_0033CCA8[];
extern vu0_v4 D_L01_001E1920 __attribute__((section(".sdata")));
extern u8 arc_weapon_muzzle_position_us;
extern vu0_v4 D_L01_001E2A40_0033CCA8;
extern struct Hero hero_us;
extern struct Pad *hero_pad_us;
__asm__(".extern D_001D52FC, 16");
extern s32 arc_weapon_timer_us;
__asm__(".extern D_L01_001DD01C, 4");
extern u8 D_001425D2[];
extern struct WeaponRow weapon_table_l01_us[];
extern void moby_point_position_us(void *, s32, void *);
extern void hero_change_state_us(s32, s32);
extern f32 vec_distance_us(void *, void *);
extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
extern void hero_fire_anim_us(s32);
extern s32 timer_tick_us(void *);
extern void set_vector_length_xy_us(void *, void *, f32);
extern void damage_queue(void *, void *);
extern void weapon_arc_start_us(void *, void *, s32);
extern void weapon_arcs_update(void *);
extern void func_L01_004026A0_0033CCA8(void *, void *);
extern void arc_weapon_muzzle_draw_us(void *);

/* Per-frame update of the moby for weapon item 18. Draws a reticle on the hero's target; on the
   fire button waits a short delay, queues the weapon row's damage on the target and starts three
   energy arcs to it, then waits out a cooldown. */
void arc_weapon_update_us(struct Moby *o) {
    vu0_v4 v0;
    vu0_v4 v10;
    vu0_v4 v20;
    ArcWeaponDamage s;
    s32 i;
    f32 d;

    *(vu0_q *)&v0 = 0;
    if (o->state == 0) {
        for (i = 2; i >= 0; i--) {
            D_L01_00278C40_0033CCA8[i].unk_8C = 0;
        }
        o->state = 1;
    }
    moby_point_position_us(o, 1, &D_L01_001E1920);
    moby_point_position_us(o, 0, &arc_weapon_muzzle_position_us);
    if (hero_us.state == 1) {
        hero_change_state_us(0x1D, 1);
    }
    moby_point_position_us(o, 0, &v10);
    switch (o->state) {
    case 0:
        o->state = 1;
        /* fall through */
    case 1:
        if (hero_us.no_firing == 0) {
            if (hero_us.arc_target != 0) {
                d = vec_distance_us(&D_L01_001E2A40_0033CCA8, &hero_us.arc_target->position) / 50.0f;
                v20 = hero_us.arc_target->position;
                reticle_marker_add(0, o, 0xFF0FFF0F, &v20, 0x26, -1, 4, fabs_asm(0.9f - d * 0.65f), 0.0f, 90.0f, 0.5f,
                                  0.5f, 40.0f, 40.0f);
                __asm__("lqc2 $vf2, %2\n\tlqc2 $vf1, %1\n\tvsub.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0"
                        : "=m"(v0) : "m"(hero_us.arc_target->position), "m"(v10) : "vf1", "vf2");
            }
            if ((hero_pad_us->pressed & hero_us.item_slots[0].fire_button) != 0 && hero_us.arc_target != 0) {
                if (hero_us.ground_frames != 0) {
                    arc_weapon_timer_us = 12;
                } else {
                    arc_weapon_timer_us = 4;
                }
                o->state = 2;
                hero_fire_anim_us(-1);
            }
        }
        break;
    case 2:
        if (timer_tick_us(&arc_weapon_timer_us) != 0) {
            s.unk_14 = 0x10000;
            s.unk_20 = 1;
            *(vu0_q *)&s = *(vu0_q *)&v0;
            s.damage = (weapon_table_l01_us + D_001425D2[0])->damage;
            s.unk_10 = o;
            hero_us.anim_rate = 0.0f;
            set_vector_length_xy_us(&s, &s, 1.0f);
            ((vu0_v4 *) &s)->z = 1.0f;
            ((vu0_v4 *) &s)->w = 5627.9248f;
            s.unk_19 = 2;
            s.unk_1A = *(u16 *)&o->oclass;
            s.unk_18 = 3;
            damage_queue(hero_us.arc_target, &s);
            o->state = 3;
            if (hero_us.ground_frames != 0) {
                arc_weapon_timer_us = 15;
                weapon_arc_start_us(o, hero_us.arc_target, 7);
                weapon_arc_start_us(o, hero_us.arc_target, 7);
                weapon_arc_start_us(o, hero_us.arc_target, 7);
            } else {
                arc_weapon_timer_us = 3;
                weapon_arc_start_us(o, hero_us.arc_target, 3);
                weapon_arc_start_us(o, hero_us.arc_target, 3);
                weapon_arc_start_us(o, hero_us.arc_target, 3);
            }
            hero_us.arc_target = 0;
        }
        break;
    case 3:
        if (timer_tick_us(&arc_weapon_timer_us) != 0) {
            hero_us.anim_rate = 1.0f;
            arc_weapon_timer_us = 7;
            o->state = 4;
        }
        break;
    case 4:
        if (timer_tick_us(&arc_weapon_timer_us) != 0) {
            o->state = 1;
        }
        break;
    }
    weapon_arcs_update(o);
    func_L01_004026A0_0033CCA8(arc_weapon_muzzle_draw_us, o);
}
/* localdecomp:end func_L01_0033CCA8 */
