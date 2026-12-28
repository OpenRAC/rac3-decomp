#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003BB5D8 */
extern f32 vec3_dot_us(void *, void *);

/*
 * Damps and updates the moby's two rotation fields from how far the vector vec lies along its
 * axes, with a 0.97 smoothing and a limit of 20 degrees.
 */
void arena_hover_enemy_bank_us(struct Moby *obj, void *vec, f32 f)
{
    f32 d;

    f = f * 0.2f * 0.97f;
    obj->rotation.x = obj->rotation.x - f;
    d = (2.0f * vec3_dot_us(vec, &obj->matrix[1]) < 1.0f ? 2.0f * vec3_dot_us(vec, &obj->matrix[1]) : 1.0f) * -DEG_TO_RAD(20.0f);
    obj->rotation.x = obj->rotation.x * 0.97f + d * (1.0f - 0.97f);
    d = (2.0f * vec3_dot_us(vec, obj->matrix) < 1.0f ? 2.0f * vec3_dot_us(vec, obj->matrix) : 1.0f) * DEG_TO_RAD(20.0f);
    obj->rotation.y = obj->rotation.y * 0.97f + d * (1.0f - 0.97f);
}
/* localdecomp:end func_L07_003BB5D8 */
