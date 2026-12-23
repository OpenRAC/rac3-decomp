#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* declared by functions of L39_00543238.c, which this file was cut from */
typedef struct { u8 p0[0x1AC]; s32 w1AC; } Z_00543278;
extern f32 vec_length(void *);
extern void vehicle_check_fallen(void *, f32);

/* localdecomp:start func_L39_00543410 */
#include "vu0.h"

typedef int Q_00530490 __attribute__((mode(TI)));

extern f32 vec_length(void *);
extern void vec_scale(void *, void *, f32);
extern f32 angle_between(f32, f32);
extern void StepAngleTowardTarget(void *, s32, f32, f32);
extern f32 angle_spring(void *, f32, void *, f32, f32, f32, s32);
extern void hover_vehicle_move(u8 *);
extern void hover_vehicle_collide_move(u8 *);
extern void vehicle_check_fallen(void *, f32);

/* Moves a vehicle toward where its record says it should be. With flag 2 at +0x2F8 clear it
   eases position and heading toward the stored ones (or the driver's, when flagged 4) and then
   runs the normal movement; with it set, it steers by the offset to the point at +0xB0 and
   springs all three angles toward the stored ones. */
void hover_vehicle_sync(u8 *moby) {
    vu0_v4 offset;
    u8 *pvars;
    u8 *vehicle;
    u8 *driver;
    f32 distance;
    f32 step;
    f32 turn_rate;
    f32 angle_error;

    pvars = *(u8 **)(moby + 0x68);
    vehicle = *(u8 **)(pvars + 0x384);
    if (!(*(s32 *)(vehicle + 0x2F8) & 2)) {
        driver = *(u8 **)(vehicle + 0x2D8);
        if (driver != 0 && driver[0x1A14] == 0 && (*(s32 *)(*(u8 **)(driver + 0x2558) + 0x1AC) & 4)) {
            vec_sub_ab(&offset, driver + 0x4D30, moby + 0x10);
            distance = vec_length(&offset);
            step = 0.0f;
            if (distance < 1.5f) {
                step = 1.0f;
            } else if (distance < 3.0f) {
                step = 1.75f;
            } else if (distance < 5.0f) {
                step = 2.5f;
            }
            if (0.0f < step) {
                vec_scale(&offset, &offset, step / 10.0f);
            }
            vec_add_ab(moby + 0x10, moby + 0x10, &offset);
            *(f32 *)(pvars+0x368)=*(f32 *)(moby+0x18);
            angle_error = angle_between(*(f32 *)(moby + 0xF8), *(f32 *)(vehicle + 0x208));
            turn_rate = 10.0f;
            if (0.7853982f < angle_error) {
                turn_rate = 120.0f;
            }
            StepAngleTowardTarget(moby + 0xF8, 0, *(f32 *)(driver + 0x4D68), turn_rate * 0.017453292f * 0.020000001f);
        } else {
            vec_sub_ba(&offset, vehicle + 0x1F0, moby + 0x10);
            vec_scale(&offset, &offset, 0.1f);
            vec_add_ab(moby + 0x10, moby + 0x10, &offset);
            *(f32 *)(pvars+0x368)=*(f32 *)(moby+0x18);
            angle_error = angle_between(*(f32 *)(moby + 0xF8), *(f32 *)(vehicle + 0x208));
            turn_rate = 10.0f;
            if (0.7853982f < angle_error) {
                turn_rate = 120.0f;
            }
            StepAngleTowardTarget(moby + 0xF8, 0, *(f32 *)(vehicle + 0x208), turn_rate * 0.017453292f * 0.020000001f);
        }
    }
    if (*(s32 *)(vehicle + 0x2F8) & 2) {
        vec_sub_ab(pvars+0x290,vehicle+0xB0,moby+0x10);
        *(Q_00530490 *)(vehicle+0x270)=*(Q_00530490 *)(pvars+0x290);
        *(f32 *)(vehicle+0x310)=vec_length(pvars+0x290);
        if (*(f32 *)(vehicle+0x310)<0.002f) *(f32 *)(vehicle+0x310)=0.0f;
        hover_vehicle_collide_move(moby);
        vehicle_check_fallen(vehicle,50.0f);
        angle_spring(moby+0xF0,*(f32 *)(vehicle+0x200),vehicle+0x280,0.0029321532f,0.014400001f,0.20943952f,0);
        angle_spring(moby+0xF4,*(f32 *)(vehicle+0x204),vehicle+0x284,0.0029321532f,0.014400001f,0.20943952f,0);
        angle_spring(moby+0xF8,*(f32 *)(vehicle+0x208),vehicle+0x288,0.0029321532f,0.014400001f,0.20943952f,0);
    } else {
        hover_vehicle_move(moby);
    }
}
/* localdecomp:end func_L39_00543410 */
