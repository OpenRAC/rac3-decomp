#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"
#include "structs/vehicles_types.h"
/* localdecomp:start func_L39_00542B88 */
#include "vu0.h"


extern f32 vec_length_us(void *);
extern void vec_scale_us(void *, void *, f32);
extern f32 angle_between_us(f32, f32);
extern void StepAngleTowardTarget(void *, s32, f32, f32);
extern f32 angle_spring(void *, f32, void *, f32, f32, f32, s32);
extern void hover_vehicle_move(struct Moby *);
extern void hover_vehicle_collide_move_us(struct Moby *);
extern void vehicle_check_fallen_us(void *, f32);


/*
 * Moves a moby toward its target object (a parent record): eases its position and turns its
 * heading with StepAngleTowardTarget, and when the linked flag 2 is set, instead tracks the offset
 * and springs its three rotation angles.
 */
void hover_vehicle_sync_us(struct Moby *a0) {
    vu0_v4 v;
    struct HoverVehicle3Vars *g;
    struct HoverVehicleSyncRecord *c;
    struct HoverVehicleSyncDriver *t;
    f32 len;
    f32 sc;
    f32 k;
    f32 ang;

    g = a0->pvar;
    c = g->vehicle;
    if (!(c->unk_2F8 & 2)) {
        t = c->driver;
        if (t != 0 && t->unk_1A14 == 0 && (((HoverVehicleSyncDriverUnk2558 *)t->unk_2558)->unk_1AC & 4)) {
            vec_sub_ab(&v, &t->unk_4D30, &a0->position);
            len = vec_length_us(&v);
            sc = 0.0f;
            if (len < 1.5f) {
                sc = 1.0f;
            } else if (len < 3.0f) {
                sc = 1.75f;
            } else if (len < 5.0f) {
                sc = 2.5f;
            }
            if (0.0f < sc) {
                vec_scale_us(&v, &v, sc / 10.0f);
            }
            vec_add_ab(&a0->position, &a0->position, &v);
            g->position_z=a0->position.z;
            ang = angle_between_us(a0->rotation.z, c->target);
            k = 10.0f;
            if (DEG_TO_RAD(45.0f) < ang) {
                k = 120.0f;
            }
            StepAngleTowardTarget(&a0->rotation.z, 0, t->target, k * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
        } else {
            vec_sub_ba(&v, &c->unk_1F0, &a0->position);
            vec_scale_us(&v, &v, 0.1f);
            vec_add_ab(&a0->position, &a0->position, &v);
            g->position_z=a0->position.z;
            ang = angle_between_us(a0->rotation.z, c->target);
            k = 10.0f;
            if (DEG_TO_RAD(45.0f) < ang) {
                k = 120.0f;
            }
            StepAngleTowardTarget(&a0->rotation.z, 0, c->target, k * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
        }
    }
    if (c->unk_2F8 & 2) {
        vec_sub_ab(&g->unk_290,&c->unk_B0,&a0->position);
        c->unk_270=g->unk_290;
        c->length=vec_length_us(&g->unk_290);
        if (c->length<0.0016666668234393f) c->length=0.0f;
        hover_vehicle_collide_move_us(a0);
        vehicle_check_fallen_us(c,50.0f);
        angle_spring(&a0->rotation,c->rate_200,c->direction,(DEG_TO_RAD(420.0f) * NTSC_FRAME_TIME_SQUARED),0.009999999776482582f,DEG_TO_RAD(600.0f) * NTSC_FRAME_TIME,0);
        angle_spring(&a0->rotation.y,c->rate_204,c->direction2,(DEG_TO_RAD(420.0f) * NTSC_FRAME_TIME_SQUARED),0.009999999776482582f,DEG_TO_RAD(600.0f) * NTSC_FRAME_TIME,0);
        angle_spring(&a0->rotation.z,c->target,c->direction3,(DEG_TO_RAD(420.0f) * NTSC_FRAME_TIME_SQUARED),0.009999999776482582f,DEG_TO_RAD(600.0f) * NTSC_FRAME_TIME,0);
    } else {
        hover_vehicle_move(a0);
    }
}
/* localdecomp:end func_L39_00542B88 */
