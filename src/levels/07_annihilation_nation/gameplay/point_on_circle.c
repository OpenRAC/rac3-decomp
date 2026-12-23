#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"

typedef struct { f32 f0; s16 h4; } EnemyDamageRecord;

typedef struct ArenaAnnouncerVars {
    u8 pad[0xA4];
    u16 flags;
} ArenaAnnouncerVars;


/* localdecomp:start func_L07_003BB2A8 */
extern f32 fast_cos(f32 a);
extern f32 fast_sin(f32 a);

/* Writes the point at the given angle and radius around in, in the horizontal plane, to out. */
void point_on_circle(f32 *out, f32 *centre, f32 angle, f32 radius) {
    out[0] = centre[0] + radius * fast_cos(angle);
    out[1] = centre[1] + radius * fast_sin(angle);
    out[2] = centre[2];
    out[3] = 0.0f;
}
/* localdecomp:end func_L07_003BB2A8 */

/* localdecomp:start func_L07_003BB328 */
/* Adds a full turn to a negative angle in radians. */
float angle_make_positive(float angle) {
    if (angle < 0.0f) return angle + 6.2831855f;
    return angle;
}
/* localdecomp:end func_L07_003BB328 */
