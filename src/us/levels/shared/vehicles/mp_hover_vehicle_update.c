#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_vehicles.h"
#include "structs/moby.h"
#include "structs/shared_vehicles_records.h"

/* localdecomp:start func_L39_0052FE70 */
#include "vu0.h"


extern f32 vec_length_us(void *);
extern void vec_scale_us(void *, void *, f32);
extern f32 angle_between_us(f32, f32);
extern void StepAngleTowardTarget(void *, s32, f32, f32);
extern f32 angle_spring(void *, f32, void *, f32, f32, f32, s32);
extern void vehicle_type0_drive_us(struct Moby *);

/* Moves and turns a moby toward a target held in its vars: steps its position toward the target's
 * or a fixed point by a speed set by distance, and eases its heading toward the target's angle. */
void vehicle_type0_drive_remote_us(struct Moby *a0) {
    vu0_v4 v;
    struct VehicleType0Vars *g;
    struct VehicleType0DriveHandling *s;
    struct VehicleType0Record2 *c;
    struct VehicleRecord *t;
    f32 len;
    f32 sc;
    f32 k;
    f32 ang;

    g = a0->pvar;
    s = g->unk_720;
    c = g->vehicle;
    if (s == 0) {
        return;
    }
    if (a0->class_byte == 0xB && (g->unk_710 & 8)) {
        return;
    }
    if (!(c->unk_2F8 & 2)) {
        t = c->driver;
        if (t != 0 && t->unk_1A14 == 0 && (((struct VehicleType0DriveRemoteRecord *)t->unk_2558)->unk_1AC & 4)) {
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
            ang = angle_between_us(a0->rotation.z, c->target);
            k = 10.0f;
            if (DEG_TO_RAD(45.0f) < ang) {
                k = 120.0f;
            }
            StepAngleTowardTarget(&a0->rotation.z, 0, c->target, k * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
        }
    }
    if (c->unk_2F8 & 2) {
        a0->position = c->position;
        angle_spring(&a0->rotation, c->rate_200, g->unk_650, s->target, s->unk_20, s->unk_04 * NTSC_FRAME_TIME, 0);
        angle_spring(&a0->rotation.y, c->rate_204, g->unk_654, s->target, s->unk_20, s->unk_04 * NTSC_FRAME_TIME, 0);
        angle_spring(&a0->rotation.z, c->target, g->unk_658, s->target, s->unk_20, s->unk_04 * NTSC_FRAME_TIME, 0);
    } else {
        vehicle_type0_drive_us(a0);
    }
}
/* localdecomp:end func_L39_0052FE70 */
