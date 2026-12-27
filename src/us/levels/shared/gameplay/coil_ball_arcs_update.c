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
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
extern u8 *coil_arcs_us;

/* localdecomp:start func_L01_0030C880 */
typedef struct {
    f32 v[4];
    s32 w16;
    f32 f20;
    s32 w24;
    s32 w28;
    f32 f32_;
    s32 w36;
    f32 f40;
    f32 f44;
} S_0030CD20_CB20;
#include "vu0.h"
extern u8 item_weapon_rows_us[];
extern u8 weapon_table_l01_us[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x70];
    /* 0x70 */ f32 damage;
} CoilBallArcsUpdateRec;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ f32 unk_10;
} CoilBallArcsUpdateState;


/* Updates a Plasma Coil ball's arcs: wobbles their control offsets, moves the far end towards the
   target, damages the target when the arc arrives and frees the arc after its linger time. */
void coil_ball_arcs_update_us(struct Moby *obj) {
    extern f32 angle_add_us(f32, f32);
    extern f32 fast_cos_us(f32);
    extern f32 fast_sin_us(f32);
    extern u8 *moby_damage_record_us(void *);
    extern void moby_gravity_up(void *, void *, s32);
    extern void vec_scale_us(f32 *, f32 *, f32);
    extern void vec3_lerp_us(void *, void *, void *, f32);
    extern s32 timer_tick_us(void *);
    extern void vec_set_length_us(S_0030CD20_CB20 *, S_0030CD20_CB20 *, f32);
    extern void damage_info_fill(void *, void *, s32, f32, void *);
    extern void damage_queue(void *, void *);
    extern void coil_ball_burst_us(void *, s32, s32);
    extern void weapon_acid_mod_us(void *, s32, void *);
    vu0_v4 delta;
    Query hit;
    struct CoilBallVars *vars=obj->pvar;
    CoilArcMotion *a;
    s32 i;
    CoilBallArcsUpdateRec *rec;
    for (i=0;i<12;i++) {
        a=(CoilArcMotion *)(i*160+(s32)coil_arcs_us);
        if (a->owner != obj) continue;
        a->start=obj->position;
        if (a->remaining) {
            a->phase0[0]=angle_add_us(a->phase0[0],a->step0[0]*100.0f);
            a->phase0[1]=angle_add_us(a->phase0[1],a->step0[1]*100.0f);
            a->phase0[2]=angle_add_us(a->phase0[2],a->step0[2]*100.0f);
            a->phase1[0]=angle_add_us(a->phase1[0],a->step1[0]*100.0f);
            a->phase1[1]=angle_add_us(a->phase1[1],a->step1[1]*100.0f);
            a->phase1[2]=angle_add_us(a->phase1[2],a->step1[2]*100.0f);
        } else {
            a->phase0[0]=angle_add_us(a->phase0[0],a->step0[0]);
            a->phase0[1]=angle_add_us(a->phase0[1],a->step0[1]);
            a->phase0[2]=angle_add_us(a->phase0[2],a->step0[2]);
            a->phase1[0]=angle_add_us(a->phase1[0],a->step1[0]);
            a->phase1[1]=angle_add_us(a->phase1[1],a->step1[1]);
            a->phase1[2]=angle_add_us(a->phase1[2],a->step1[2]);
        }
        a->a.x=fast_cos_us(a->phase0[0])*a->size0[0];
        a->a.y=fast_sin_us(a->phase0[1])*a->size0[1];
        a->a.z=-fast_sin_us(a->phase0[2])*a->size0[2];
        a->b.x=fast_cos_us(a->phase1[0])*a->size1[0];
        a->b.y=fast_sin_us(a->phase1[1])*a->size1[1];
        a->b.z=-fast_sin_us(a->phase1[2])*a->size1[2];
        if (a->target) {
            CoilBallArcsUpdateState *state=moby_damage_record_us(a->target);
            if (state) {
                moby_gravity_up(a->target,&delta,1);
                vec_scale_us((f32 *)&delta,(f32 *)&delta,state->unk_10);
                vec_add_ab(&a->end,&delta,a->target+0x10);
            } else {
                a->end=((struct Moby *)a->target)->position;
            }
            vec3_lerp_us(&a->end,&a->start,&a->end,1.0f-(f32)a->remaining/(f32)a->duration);
        }
        if (timer_tick_us(&a->remaining)) {
            if (((struct Moby *)a->target)->collision && !a->done) {
                vec_sub_ab(&delta,&a->end,&a->start);
                vec_set_length_us((S_0030CD20_CB20 *)&delta,(S_0030CD20_CB20 *)&delta,0.0333333351f);
                rec=weapon_table_l01_us+item_weapon_rows_us[0x10]*240;
                damage_info_fill(&hit,obj,0x410000,rec->damage,&delta);
                hit.unk_18=1;
                hit.unk_19=3;
                hit.oclass=(u16)obj->oclass;
                damage_queue(a->target,&hit);
                a->done=1;
                coil_ball_burst_us(&a->end,10,1);
                weapon_acid_mod_us(a->target,0x10,(void *)obj->parent);
            }
            if (timer_tick_us(&a->timer)) {
                a->owner=0;
                --vars->timer;
            }
        }
    }
}
/* localdecomp:end func_L01_0030C880 */
