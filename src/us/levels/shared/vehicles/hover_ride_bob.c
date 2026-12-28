#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/shared_vehicles_records.h"

/* localdecomp:start func_L05_00329380 */
extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);
extern f32 fast_cos_us(f32);

/*
 * Advances three phase angles of an object with angle_add and writes three sinusoidal offsets to
 * the output pointers, a small wobble in one axis and a swirl in the other two.
 */
void hover_ride_bob_us(s32 a0, struct HoverRideBobRecord *obj, f32 *p1, f32 *p2, f32 *p3) {
    obj->angle = angle_add_us(obj->angle, DEG_TO_RAD(120.0f) * NTSC_FRAME_TIME);
    *p1 = fast_sin_us(obj->angle) * 0.2f;
    *p2 = fast_sin_us(obj->angle2) * DEG_TO_RAD(4.5f) * fast_sin_us(obj->angle3);
    *p3 = fast_sin_us(obj->angle2) * DEG_TO_RAD(4.5f) * fast_cos_us(obj->angle3);
    obj->angle2 = angle_add_us(obj->angle2, DEG_TO_RAD(70.0f) * NTSC_FRAME_TIME);
    obj->angle3 = angle_add_us(obj->angle3, DEG_TO_RAD(100.0f) * NTSC_FRAME_TIME);
}
/* localdecomp:end func_L05_00329380 */
