#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/charge_orb_arcs_draw.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x18];
    f32 f18;
} SkillPointCrate;
typedef void (*Fn_33CA98)(u8 *);

/* localdecomp:start func_L01_003405B8 */
typedef struct {
    u8 pad[0x50];
} ChargeOrbArcSlot;
extern ChargeOrbArcSlot charge_orb_arcs[];
extern s16 charge_orb_arc_countdowns[] __attribute__((section(".sdata")));
extern s16 charge_orb_arc_alphas[] __attribute__((section(".sdata")));
extern f32 charge_orb_arcs_fade[] __attribute__((section(".sdata")));
extern f32 charge_orb_arc_core_half_width;
extern f32 charge_orb_arc_glow_half_width;
__asm__(".extern D_L01_001DD140, 4");
__asm__(".extern D_L01_001DD144, 4");
extern void ribbon_glow_draw(void *, s32, s32, s32, f32, f32, f32);

/* Draws each active lightning arc as a glowing ribbon, its opacity scaled by the arcs' shared
   fade. */
void charge_orb_arcs_draw(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (charge_orb_arc_countdowns[i] != 0) {
            s32 alpha = charge_orb_arc_alphas[i];
            alpha = alpha * charge_orb_arcs_fade[0];
            ribbon_glow_draw(&charge_orb_arcs[i], alpha, alpha, 5, charge_orb_arc_core_half_width, charge_orb_arc_glow_half_width, 0.2f);
        }
    }
}
/* localdecomp:end func_L01_003405B8 */
