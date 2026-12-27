#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/enemy.h"
extern struct StormArcs storm_arcs_us[30];
#include "vu0.h"
#include "structs/globals_gameplay.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L01_0030A3D0 */
extern struct WeaponRow weapon_table_l01_us[];
extern struct ItemWeaponRows item_weapon_rows_us;
/* Updates a storm ball's arcs: wobbles their control offsets (100 times faster while still
   traveling), moves the far end towards the target, damages the target when the arc arrives and
   frees the arc after its linger time. */
void coil_arcs_update_us(struct Moby *object) {
    extern f32 angle_add_us(f32, f32);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern struct DamageRecord *moby_damage_record_us(void *);
    extern void moby_gravity_up(u8 *, f32 *, s32);
    extern void vec_scale_us(f32 *, f32 *, f32);
    extern void vec3_lerp_us(void *, void *, void *, f32);
    extern s32 timer_tick_us(void *);
    extern void vec_set_length_us(void *, void *, f32);
    extern void damage_info_fill(void *, struct Moby *, s32, f32, void *);
    extern void damage_queue(u8 *, void *);
    extern void weapon_acid_mod_us(u8 *, s32, s32);
    extern s32 moby_play_sound_us(s32, s32, void *);
    extern void coil_arc_sparks_us(void *, void *, s32, s32);
    vu0_v4 delta;
    Query packet;
    struct StormVars *state = object->pvar;
    s32 i;
    StormArc *e;
    struct DamageRecord *info;
    for (i = 0; i < 30; i++) {
        e = (StormArc *)(i * sizeof(StormArc) + (u32)storm_arcs_us);
        if (e->owner != object) continue;
        e->start = object->position;
        if (e->timer) {
            e->phase[0] = angle_add_us(e->phase[0], e->rate[0] * 100.0f);
            e->phase[1] = angle_add_us(e->phase[1], e->rate[1] * 100.0f);
            e->phase[2] = angle_add_us(e->phase[2], e->rate[2] * 100.0f);
            e->phase2[0] = angle_add_us(e->phase2[0], e->rate2[0] * 100.0f);
            e->phase2[1] = angle_add_us(e->phase2[1], e->rate2[1] * 100.0f);
            e->phase2[2] = angle_add_us(e->phase2[2], e->rate2[2] * 100.0f);
        } else {
            e->phase[0] = angle_add_us(e->phase[0], e->rate[0]);
            e->phase[1] = angle_add_us(e->phase[1], e->rate[1]);
            e->phase[2] = angle_add_us(e->phase[2], e->rate[2]);
            e->phase2[0] = angle_add_us(e->phase2[0], e->rate2[0]);
            e->phase2[1] = angle_add_us(e->phase2[1], e->rate2[1]);
            e->phase2[2] = angle_add_us(e->phase2[2], e->rate2[2]);
        }
        e->first.x = fast_cos_us(e->phase[0]) * e->scale[0];
        e->first.y = fast_sin_us(e->phase[1]) * e->scale[1];
        e->first.z = -fast_sin_us(e->phase[2]) * e->scale[2];
        e->second.x = fast_cos_us(e->phase2[0]) * e->scale2[0];
        e->second.y = fast_sin_us(e->phase2[1]) * e->scale2[1];
        e->second.z = -fast_sin_us(e->phase2[2]) * e->scale2[2];
        if (e->target) {
            info = moby_damage_record_us(e->target);
            if (info != 0) {
                moby_gravity_up(e->target, (f32 *)&delta, 1);
                vec_scale_us((f32 *)&delta, (f32 *)&delta, info->aim_height);
                vec_add_ab(&e->end, &delta, e->target + 0x10);
            } else {
                e->end = ((struct Moby *)e->target)->position;
            }
            vec3_lerp_us(&e->end, &e->start, &e->end, 1.0f - (f32)e->timer / (f32)e->duration);
        }
        if (timer_tick_us(&e->timer)) {
            if (((struct Moby *)e->target)->collision && !e->done) {
                vec_sub_ab(&delta, &e->end, &e->start);
                vec_set_length_us(&delta, &delta, 0.0333333351f);
                damage_info_fill(&packet, object, 0x410000, ((struct WeaponRow *)(item_weapon_rows_us.weapon * sizeof(struct WeaponRow) + (u32)weapon_table_l01_us))->damage_more[0], &delta);
                packet.unk_18 = 1;
                packet.unk_19 = 3;
                packet.oclass = (u16)object->oclass;
                damage_queue(e->target, &packet);
                weapon_acid_mod_us(e->target, 160, (s32)object->parent);
                moby_play_sound_us(1, 0, object);
                vec_set_length_us(&delta, &delta, -1.0f);
                coil_arc_sparks_us(&e->end, &delta, 9, 0xFF0000);
                e->done = 1;
            }
            if (timer_tick_us(&e->delay)) {
                e->owner = 0;
                (state->timer2)--;
            }
        }
    }
}
/* localdecomp:end func_L01_0030A3D0 */
