#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003E1260 */
extern f32 vec3_dot_us(void *, void *);

/*
 * Eases the angles of the object toward targets of -20 and +20 degrees, scaled by the distance of
 * point q from two offsets in the object, and stores 1.5 times the second target in the object's
 * state.
 */
void hover_drone_bank_us(struct Moby *p, u8 *q, f32 t) {
    f32 g;
    f32 h;
    struct HoverDroneVars *st;

    t = t * 6.0f * 0.029999971f;
    st = p->pvar;
    p->rotation.x = p->rotation.x - t;
    if (vec3_dot_us(q, &p->matrix[1]) / 0.16666667f < 1.0f) {
        g = (vec3_dot_us(q, &p->matrix[1]) / 0.16666667f) * -DEG_TO_RAD(20.0f);
    } else {
        g = -DEG_TO_RAD(20.0f);
    }
    p->rotation.x = p->rotation.x * 0.97f + g * 0.029999971f;
    if (vec3_dot_us(q, p->matrix) / 0.16666667f < 1.0f) {
        h = (vec3_dot_us(q, p->matrix) / 0.16666667f) * DEG_TO_RAD(20.0f);
    } else {
        h = DEG_TO_RAD(20.0f);
    }
    p->rotation.y = p->rotation.y * 0.97f + h * 0.029999971f;
    st->layer_1A0.target.y = h * 1.5f;
}
/* localdecomp:end func_L07_003E1260 */
