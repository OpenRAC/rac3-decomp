#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "common.h"
#include "vu0.h"
#include "vu0.h"
extern u8 plasma_coil_weapon_row_us __attribute__((section(".data")));
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/weapon.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L01_00309480 */
extern StormTargetFilter storm_ball_target_filter_us;
extern struct WeaponRow weapon_table_l01_us[];
extern s32 storm_ball_count_us;
__asm__(".extern D_L01_001DC670, 4");

/*
 * Plasma Storm ball update: flies it while damaging what it meets and sending arcs to up to 15
 * nearby targets; when its time runs out it shrinks for 40 frames, then waits for its arcs to
 * finish and removes itself, its light and its effects.
 */
void storm_ball_update_us(struct Moby *obj) {
    extern u8 *storm_ball_move_us(struct Moby *);
    extern void vec_set_length_us(void *, void *, f32);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern void damage_queue(void *, void *);
    extern void weapon_acid_mod_us(void *, s32, s32);
    extern u8 *gun_aim_target(void *, void *, f32, f32, f32, f32, void *, void *, s32, void *, f32, s32, void *, s32, s32, s32);
    extern s32 target_claimed_free(struct Moby *,u8 *);
    extern void target_claim(struct Moby *,u8 *,s32);
    extern void coil_arc_add_us(struct Moby *,u8 *,s32);
    extern s32 timer_tick_us(void *);
    extern f32 rand_range_us(f32,f32);
    extern u8 *particle_spawn_sparkle(void *,s32,f32,f32,u32,s32,s32,void *,f32,s32);
    extern void gravity_up(void *,void *);
    extern void coil_arc_sparks_us(f32 *,f32 *,s32,u32);
    extern void projectile_curve_release(s32);
    extern void target_claims_release(struct Moby *);
    extern void light_remove(s32);
    extern void moby_remove_us(void *);
    extern void coil_arcs_update_us(struct Moby *);
    extern void storm_bolts_update(struct Moby *);
    extern void storm_ball_draw(u8 *);
    extern void draw_callback_add(void *, void *);
    StormTargetFilter filter=storm_ball_target_filter_us;
    u8 *targets[15];
    vu0_v4 direction;
    Query query;
    s32 hit_count;
    struct StormVars *state=obj->pvar;
    u8 *target;
    s32 i;
    u8 **hit;
    switch(obj->state) {
    case 0: case 1:
        state->radius+=(0.6f-state->radius)*0.125f;
        target=storm_ball_move_us(obj);
        if(target) {
            direction=state->velocity;
            vec_set_length_us(&direction,&direction,0.0333333351f);
            damage_info_fill(&query,obj,0x410000,((struct WeaponRow *)((s32)weapon_table_l01_us+plasma_coil_weapon_row_us*0xF0))->damage,&direction);
            query.unk_18=1;query.unk_19=3;
            query.oclass=obj->oclass;
            damage_queue(target,&query);
            weapon_acid_mod_us(target,0xA0,(s32)obj->parent);
        }
        hit=targets;
        gun_aim_target(&obj->position,obj->matrix,6.2831855f,6.2831855f,15.0f,0.0f,&hit_count,hit,15,0,0.0f,0,&filter,1,-1,0);
        for(i=0;i<hit_count;i++,hit++) {
            if(state->timer2<15 && target_claimed_free(obj,*hit)) {
                target_claim(obj,*hit,120);
                coil_arc_add_us(obj,*hit,10);
                moby_play_sound_us(0,0,obj);
            }
        }
        if(timer_tick_us(&state->timer)) { obj->state=2; state->timer=40; }
        break;
    case 2:
        storm_ball_move_us(obj);
        {
            f32 part = (f32)state->timer / 40.0f;
            state->radius = part * 0.59000003338f + 0.01f;
        }
        obj->position.x+=rand_range_us(-0.1f,0.1f);
        obj->position.y+=rand_range_us(-0.1f,0.1f);
        obj->position.z+=rand_range_us(-0.1f,0.1f);
        qzero(&direction);
        particle_spawn_sparkle(&obj->position,60,0.15f,1.5f,0x4FFF0000,0,2,&direction,0.00138888892f,1);
        particle_spawn_sparkle(&obj->position,60,0.125f,1.25f,0x7FFFFFFF,0,2,&direction,0.00138888892f,1);
        if(timer_tick_us(&state->timer)) obj->state=3;
        break;
    case 3:
        if(state->timer2==0 && state->bolt_count==0) {
            gravity_up(&obj->position,&query);
            coil_arc_sparks_us(&obj->position.x,(f32 *)&query,6,0x72FF);
            coil_arc_sparks_us(&obj->position.x,(f32 *)&query,6,0xFF0000);
            projectile_curve_release(state->curve);
            target_claims_release(obj);
            { s32 light=state->light;
            storm_ball_count_us--;
            if(light!=-1) light_remove(light); }
            moby_remove_us(obj);
            return;
        }
        break;
    }
    coil_arcs_update_us(obj);
    storm_bolts_update(obj);
    draw_callback_add(storm_ball_draw,obj);
}
/* localdecomp:end func_L01_00309480 */
