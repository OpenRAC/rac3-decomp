#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_enemies.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "common.h"
#include "structs/globals_enemies.h"
#include "structs/hero.h"

typedef struct {
    void (*unk_00)(void *);
    void (*unk_04)(void *);
    u8 pad8[8];
    void (*unk_10)(u8 *);
} RiderCarrierUpdateSaucerHandlerVtable;
typedef struct {
    u8 pad[0x30];
    u8 unk_30;
    u8 pad2[3];
    u16 unk_34;
    u8 pad3[0x98 - 0x36];
    int unk_98;
} S_3A9AC0m;


#include "vu0.h"
extern s32 timer_tick_us(s32 *);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(S_3A9AC0m *, int, int);
extern s32 moby_substate_entered(struct Moby *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern u8 zero_vector_us_l01[] __attribute__((section(".sdata")));
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
extern void mat3_from_euler_vu0_us(void *, void *);
#include "vu0.h"
#include "structs/enemies_types.h"


/* localdecomp:start func_L01_003A8ED0 */
extern void rider_carrier_init_us(struct Moby *, struct RiderCarrierVars *);
extern s32 rig_update_body(struct Moby *, struct RiderCarrierVars *);
extern void rig_fire_muzzles(struct Moby *, struct RiderCarrierVars *);
extern void moby_set_substate(struct Moby *, s32);
extern s32 rider_carrier_start_condition(s32, struct RiderCarrierVars *);
extern void rider_carrier_attach_from_group(struct Moby *, CarrierGroupVars *);
extern void rider_carrier_next_waypoint(struct Moby *, struct RiderCarrierVars *);
extern s32 sound_slot_active_for_moby(void *, s32);
extern s32 rider_carrier_move_us(struct Moby *, struct RiderCarrierVars *);
extern void rig_pulse_start(struct Moby *, struct RiderCarrierVars *);
extern s32 rig_request_group_item(struct Moby *, struct RiderCarrierVars *);
extern void rig_deploy_member(struct Moby *, struct RiderCarrierVars *, s32);
extern void rig_setup(struct Moby *, s32);
extern void rider_carrier_hover_us();
extern f32 angle_add_us(f32, f32);
extern void rig_update_lean_and_jets_us(struct Moby *, struct RiderCarrierVars *, void *);
extern void rig_pulse_update_us(struct Moby *, struct RiderCarrierVars *);
extern void rig_aim_joints_us(struct Moby *, struct RiderCarrierVars *);
extern void rider_carrier_place_rider(struct Moby *, CarrierRiderVars *);
extern u8 *moby_get_walker(u8 *);

typedef struct {
    /* 0x00 */ u8 pad_00[0xA0];
    /* 0xA0 */ vu0_q unk_A0;
} RiderCarrierUpdateOut;

/* Update of a carrier that flies between cuboid waypoints with a rider moby on it: handles
   triggers, waits, attacks and path movement, applies the hover motion and keeps the rider in
   place. */
void rider_carrier_update_us(struct Moby *m) {
    vu0_q saved[2];
    f32 dz, rx, ry;
    struct RiderCarrierVars *v = m->pvar;
    CarrierWaypointTimers *w = (CarrierWaypointTimers *)v;
    struct RigSettings *cfg2;
    RiderCarrierUpdateOut *out;
    u8 *rot;
    s32 r;
    if (m->state == 0) { rider_carrier_init_us(m, v); return; }
    if (rig_update_body(m, v)) return;
    saved[0] = *(vu0_q *)&m->position; saved[1] = *(vu0_q *)&m->rotation;
    m->position = v->unk_80;
    m->rotation = v->unk_90;
    switch (m->behavior) {
    case 0: case 4: break;
    case 1:
        if (moby_substate_entered(m)) {
            moby_anim_blend_us(&v->owner->bsphere, ((struct RigPulseStartSettings *)v->settings)->unk_68, 0, 10);
            v->owner->anim_speed = 1.0f;
        }
        break;
    case 2:
        if (moby_substate_entered(m)) {
            moby_anim_blend_us(&v->owner->bsphere, ((struct RigPulseStartSettings *)v->settings)->unk_6C, ((struct RigPulseStartSettings *)v->settings)->unk_78, 5);
            v->owner->anim_speed = ((struct RigPulseStartSettings *)v->settings)->anim_speed;
        }
        rig_fire_muzzles(m, v); break;
    case 3:
        if (moby_substate_entered(m)) {
            moby_anim_blend_us(&v->owner->bsphere, ((struct RigPulseStartSettings *)v->settings)->unk_70, 0, 10);
            v->owner->anim_speed = 1.0f;
            if (((struct RigPulseStartSettings *)v->settings)->unk_74 >= 0) moby_play_sound_us(((struct RigPulseStartSettings *)v->settings)->unk_74, 0, &v->owner->bsphere);
        }
        if (v->owner->anim_flags & 2) {
            moby_set_substate(m, 1);
            moby_anim_blend_us(&v->owner->bsphere, ((struct RigPulseStartSettings *)v->settings)->unk_68, 0, 0);
        }
        break;
    }
    switch (m->state) {
    case 1:
        if (!rider_carrier_start_condition((s32)m, v)) return;
        rider_carrier_attach_from_group(m, (CarrierGroupVars *)v);
        moby_set_state((S_3A9AC0m *)m, 1, 1);
        v->x_d0_c = -1;
        rider_carrier_next_waypoint(m, v);
        break;
    case 2:
        if (rider_carrier_start_condition((s32)m, v) && timer_tick_us(&v->unk_CF4)) {
            v->x_d0_c = -1;
            rider_carrier_next_waypoint(m, v);
            *(s32 *)&v->distance = 0;
        }
        break;
    case 3:
        /*SND3*/if (((struct RigPulseStartSettings *)v->settings)->unk_64 >= 0 && !sound_slot_active_for_moby(&v->owner->bsphere, v->unk_D1C)) {
            v->unk_D1C = ((s32 (*)(s32, s32, void *))moby_play_sound_us)(((struct RigPulseStartSettings *)v->settings)->unk_64, 4, &v->owner->bsphere);
        }
        r = rider_carrier_move_us(m, v);
        if (r && w->unk_C90[w->unk_D0C] == -1) {
            /*C3A*/if (w->unk_CB0[w->unk_D0C] <= 0) {
                rider_carrier_next_waypoint(m, v);
            } else {
                moby_set_state((S_3A9AC0m *)m, 4, -1);
                v->unk_CF4 = w->unk_CB0[w->unk_D0C];
            }/*C3B*/
        } else if (r == 2) {
            cfg2 = v->settings;
            rig_pulse_start(m, v);
            moby_set_state((S_3A9AC0m *)m, 4, -1);
            v->unk_CF4 = w->unk_CB0[w->unk_D0C];
            v->unk_CF8 = v->unk_6C % cfg2->unk_34;
        }
        break;
    case 4:
        /*SND4*/if (((struct RigPulseStartSettings *)v->settings)->unk_64 >= 0 && !sound_slot_active_for_moby(&v->owner->bsphere, v->unk_D1C)) {
            v->unk_D1C = ((s32 (*)(s32, s32, void *))moby_play_sound_us)(((struct RigPulseStartSettings *)v->settings)->unk_64, 4, &v->owner->bsphere);
        }
        /*C4A*/if (timer_tick_us(&v->unk_CF4)) {
            s32 n;
            if (w->unk_C90[w->unk_D0C] != -1 && (n = rig_request_group_item(m, v))) {
                rig_deploy_member(m, v, n);
                if (rig_request_group_item(m, v)) v->unk_CF4 = w->unk_CC0[w->unk_D0C];
                else v->unk_CF4 = w->unk_CD0[w->unk_D0C];
            } else rider_carrier_next_waypoint(m, v);
        }/*C4B*/
        break;
    case 5:
        /*SND5*/if (((struct RigPulseStartSettings *)v->settings)->unk_64 >= 0 && !sound_slot_active_for_moby(&v->owner->bsphere, v->unk_D1C)) {
            v->unk_D1C = ((s32 (*)(s32, s32, void *))moby_play_sound_us)(((struct RigPulseStartSettings *)v->settings)->unk_64, 4, &v->owner->bsphere);
        }
        /*C5A*/if (rider_carrier_move_us(m, v) && v->unk_C5C) { rig_setup(m, 1); return; }/*C5B*/
        break;
    case 6: break;
    }
    v->unk_80 = m->position;
    rot = &m->rotation;
    *(vu0_q *)&v->unk_90 = *(vu0_q *)rot;
    rider_carrier_hover_us(m, v, &dz, &rx, &ry);
    m->position.z += dz;
    m->rotation.x = angle_add_us(m->rotation.x, rx);
    m->rotation.y = angle_add_us(m->rotation.y, ry);
    mat3_from_euler_vu0_us(m->matrix, rot);
    rig_update_lean_and_jets_us(m, v, saved);
    rig_pulse_update_us(m, v);
    rig_aim_joints_us(m, v);
    if ((u8 *)&v->owner->bsphere) {
        if (m->state != 1) rider_carrier_place_rider(m, (CarrierRiderVars *)v);
        out = moby_get_walker(&v->owner->bsphere);
        __asm__("lqc2 $vf1,%1\n\tlqc2 $vf2,%2\n\tvsub.xyz $vf1,$vf1,$vf2\n\tsqc2 $vf1,%0"
          : "=m"(*(struct BillboardQuadCorners *)&out->unk_A0)
          : "m"(*(struct BillboardQuadCorners *)&m->position), "m"(*(struct BillboardQuadCorners *)&saved[0]) : "vf1", "vf2");
    }
}
/* localdecomp:end func_L01_003A8ED0 */
