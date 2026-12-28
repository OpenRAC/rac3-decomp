#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003AD858 */
extern f32 vec3_dot_us(u8 *, u8 *);

/*
 * Damps and nudges the two rotation fields of an object toward targets scaled by dot products of
 * the vector a1 with the object's two axes.
 */
void hover_tilt_by_velocity_us(struct Moby *a0, u8 *a1, f32 f12) {
    u8 *e1;
    u8 *e2;
    f32 k;

    e1 = &a0->matrix[1];
    a0->rotation.x = a0->rotation.x - f12 * 6.0f * 0.03f;
    k = (2.0f * vec3_dot_us(a1, e1) < 1.0f ? 2.0f * vec3_dot_us(a1, e1) : 1.0f) * -DEG_TO_RAD(20.0f);
    a0->rotation.x = a0->rotation.x * 0.97f + k * 0.03f;
    e2 = a0->matrix;
    k = (2.0f * vec3_dot_us(a1, e2) < 1.0f ? 2.0f * vec3_dot_us(a1, e2) : 1.0f) * DEG_TO_RAD(20.0f);
    a0->rotation.y = a0->rotation.y * 0.97f + k * 0.03f;
}
/* localdecomp:end func_L07_003AD858 */
