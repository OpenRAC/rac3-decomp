#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_13.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `moby_bank_with_velocity` in src/levels/shared/enemies/tyhrranoid_hover.c.
 * Constants changed from PAL to NTSC-U: 0.02 -> 0.0166667.
 */
#include "vu0.h"
extern f32 D_L13_001DE6DC_003AD0C8, D_L13_001DE6E0_003AD0C8, tyhrranoid_bank_ease_us;
extern void moby_bank_with_velocity_us(struct Moby *, u8 *, f32);

/* localdecomp:start func_L13_003AD0C8 */
__asm__(".extern D_L13_001DE718, 4");
__asm__(".extern D_L13_001DE71C, 4");
__asm__(".extern D_L13_001DE714, 4");
__asm__(".extern D_L13_001DE690_003AD0C8, 4");
extern f32 tyhrranoid_bank_turn_gain_us;
extern f32 tyhrranoid_bank_ease_us;
extern f32 tyhrranoid_bank_max_angle_us;
extern f32 D_L13_001DE690_003AD0C8;
extern f32 vec3_dot_us(void *, void *);

/* Tilts a flying moby: roll follows the sideways velocity and the turn rate, pitch follows the
   forward velocity, both eased. */
void moby_bank_with_velocity_us(struct Moby *self, u8 *a1, f32 f) {
    f32 g;
    f32 h;
    f32 t;
    f32 u;

    f32 q0 = self->rotation.x;
    g = -(tyhrranoid_bank_max_angle_us * DEG_TO_RAD(1.0f));
    self->rotation.x = q0 - f * tyhrranoid_bank_turn_gain_us * tyhrranoid_bank_ease_us;
    t = (vec3_dot_us(a1, &self->matrix[1]) / (D_L13_001DE690_003AD0C8 * NTSC_FRAME_TIME) < 1.0f)
            ? g * (vec3_dot_us(a1, &self->matrix[1]) / (D_L13_001DE690_003AD0C8 * NTSC_FRAME_TIME))
            : g;
    h = tyhrranoid_bank_max_angle_us * DEG_TO_RAD(1.0f);
    self->rotation.x = self->rotation.x * (1.0f - tyhrranoid_bank_ease_us) + t * tyhrranoid_bank_ease_us;
    u = (vec3_dot_us(a1, self->matrix) / (D_L13_001DE690_003AD0C8 * NTSC_FRAME_TIME) < 1.0f)
            ? h * (vec3_dot_us(a1, self->matrix) / (D_L13_001DE690_003AD0C8 * NTSC_FRAME_TIME))
            : h;
    self->rotation.y = self->rotation.y * (1.0f - tyhrranoid_bank_ease_us) + u * tyhrranoid_bank_ease_us;
}
/* localdecomp:end func_L13_003AD0C8 */
