#include "common.h"
#include "names/us/levels/level_02.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L02_00326430 (src/levels/shared/L02_00326430.c): 0.02 -> 0.0166667 */
typedef struct {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1[0x60 - 0x1C];
    f32 f60;
    f32 f64;
    f32 f68;
} TitaniumBoltSpinVars;
typedef struct {
    u8 pad0[0x24];
    f32 f24;
} TitaniumBoltClass;
typedef struct {
    u8 pad0[0x18];
    f32 f18;
    u8 pad1[0x20 - 0x1C];
    u8 b20;
    u8 pad2[0x24 - 0x21];
    TitaniumBoltClass *cls;
    u8 pad3[0x2C - 0x28];
    f32 f2C;
    u8 pad4[0x68 - 0x30];
    TitaniumBoltSpinVars *st;
    u8 pad5[0xF0 - 0x6C];
    f32 fF0;
    f32 fF4;
    f32 fF8;
    f32 fFC;
} TitaniumBoltMoby;

/* localdecomp:start func_L02_00325BB8 */
extern void titanium_bolt_spawn_sparkles_us(TitaniumBoltMoby *a0);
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
extern float func_0038D0B0(float);
extern float func_0038DAB8(float, float);
extern int func_00382468(int);
extern void titanium_bolt_glow_draw_us(TitaniumBoltMoby *);

/* Updates an object's scale from its class, and while its flag byte is 1 raises its height by a
 * sine bob and eases its rotation fields toward targets, then calls its helpers (and
 * `titanium_bolt_spawn_sparkles_us` if a global check returns 0). */
void titanium_bolt_animate_us(TitaniumBoltMoby *a0)
{
    TitaniumBoltSpinVars *s1 = a0->st;
    float f;
    a0->f2C = a0->cls->f24 * titanium_bolt_scale_us;
    if (a0->b20 == 1) {
        f = func_0038D0B0(a0->fFC);
        a0->f18 = s1->f18 + titanium_bolt_hover_height_us + titanium_bolt_bob_amplitude_us * f;
        a0->fF0 = func_0038DAB8(a0->fF0, s1->f68);
        a0->fF4 = func_0038DAB8(a0->fF4, s1->f64);
        a0->fF8 = func_0038DAB8(a0->fF8, s1->f60);
        a0->fFC = func_0038DAB8(a0->fFC, titanium_bolt_bob_speed_us * 0.017453292f * 0.0166666675f);
    }
    titanium_bolt_glow_draw_us(a0);
    if (func_00382468(titanium_bolt_sparkle_odds_us) == 0)
        titanium_bolt_spawn_sparkles_us(a0);
}
/* localdecomp:end func_L02_00325BB8 */
