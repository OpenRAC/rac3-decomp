#include "common.h"
#include "names/us/levels/level_30.h"
#include "structs/moby.h"

/* localdecomp:start func_L30_003455A0 */
typedef struct {
    u8 reserved0[0x1C];
    f32 value1C;
    s32 value20;
} Inner;


/*
 * Copies the float of the state into the inner record's +0x1C and sets the inner record's +0x20 to
 * -1.
 */
void vidcomic_crusher_init_us(struct Moby *state) {
    Inner *inner = state->pvar;
    inner->value1C = state->position.z;
    inner->value20 = -1;
}
/* localdecomp:end func_L30_003455A0 */
