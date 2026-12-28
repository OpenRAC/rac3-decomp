#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"


/* localdecomp:start func_L02_00325BB8 */
extern void titanium_bolt_spawn_sparkles_us(struct Moby *a0);
extern float titanium_bolt_scale_us;
extern float titanium_bolt_hover_height_us;
extern float titanium_bolt_bob_amplitude_us;
extern float titanium_bolt_bob_speed_us;
extern int titanium_bolt_sparkle_odds_us;
__asm__(".extern D_L02_001DC930, 4");
__asm__(".extern D_L02_001DC934, 4");
__asm__(".extern D_L02_001DC938, 4");
__asm__(".extern D_L02_001DC948, 4");
__asm__(".extern D_L02_001DC95C, 4");
extern float fast_sin_us(float);
extern float angle_add_us(float, float);
extern int func_00382468(int);
extern void titanium_bolt_glow_draw_us(struct Moby *);

/* Updates an object's scale from its class, and while its flag byte is 1 raises its height by a
 * sine bob and eases its rotation fields toward targets, then calls its helpers (and
 * `titanium_bolt_spawn_sparkles_us` if a global check returns 0). */
void titanium_bolt_animate_us(struct Moby *a0)
{
    TitaniumBoltSpinVars *s1 = a0->pvar;
    float f;
    a0->scale = ((TitaniumBoltClass *)a0->pclass)->unk_24 * titanium_bolt_scale_us;
    if (a0->state == 1) {
        f = fast_sin_us(a0->rotation.w);
        a0->position.z = s1->base_z + titanium_bolt_hover_height_us + titanium_bolt_bob_amplitude_us * f;
        a0->rotation.x = angle_add_us(a0->rotation.x, s1->angle3);
        a0->rotation.y = angle_add_us(a0->rotation.y, s1->angle2);
        a0->rotation.z = angle_add_us(a0->rotation.z, s1->angle);
        a0->rotation.w = angle_add_us(a0->rotation.w, titanium_bolt_bob_speed_us * DEG_TO_RAD(1.0f) * NTSC_FRAME_TIME);
    }
    titanium_bolt_glow_draw_us(a0);
    if (func_00382468(titanium_bolt_sparkle_odds_us) == 0)
        titanium_bolt_spawn_sparkles_us(a0);
}
/* localdecomp:end func_L02_00325BB8 */
