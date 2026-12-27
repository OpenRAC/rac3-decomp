#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/weapon.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L01_003DCFD0 */
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_003DCFD0;
/* Draws the four glow sprites just in front of the moby, on the side of the camera, advancing
   each one's phase and color cycle. */
void glow_sprites_draw_us(struct Moby *obj) {
    extern void vec_set_length_us(void *, void *, f32);
    extern s32 timer_tick_us(void *);
    extern s32 colour_lerp_us(s32, s32, f32);
    extern void particle_spawn_still_us(void *, s32, s32, s32, s32, s32, s32, s32, f32);
    vu0_v4 pos, delta;
    GravityTurnsCheckGlowSpritesVars *vars = obj->pvar;
    s32 i;
    s32 color;
    vec_sub_ab(&pos,&D_L01_001E2A40_003DCFD0,(u8 *)obj+0x10);
    vec_set_length_us(&pos,&pos,-0.3f);
    vec_set_length_us(&delta,&pos,0.1f);
    vec_add_ba(&pos,&pos,(u8 *)obj+0x10);
    for (i = 0; i < 4; i++) {
        vars->phase[i] += vars->step[i];
        if (vars->phase[i] >= 255.0f) vars->phase[i] -= 255.0f;
        else if (vars->phase[i] <= 0.0f) vars->phase[i] += 255.0f;
        if (timer_tick_us(&vars->timer[i])) vars->timer[i] = 255;
        color = colour_lerp_us(0x4040FFFF, 0x1040FFFF, fabs_asm(0.5f - (f32)(255 - vars->timer[i]) / 255.0f));
        particle_spawn_still_us(&pos, color, ((s32)vars->phase[i]) & 255, 53, 1, 2, 0, 0, vars->size[i]);
        vec_add_ab(&pos, &pos, &delta);
    }
}
/* localdecomp:end func_L01_003DCFD0 */
