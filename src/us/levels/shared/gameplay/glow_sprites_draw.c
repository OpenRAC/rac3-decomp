#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_003DEC20 (src/levels/shared/L01_003D9510.c). */
#include "common.h"
#include "structs/weapon.h"

/* localdecomp:start func_L01_003DCFD0 */
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40_003DCFD0;
typedef struct { f32 phase[4], step[4]; s32 timer[4]; f32 size[4]; } GlowSpritesVars;
void glow_sprites_draw(u8 *obj) {
    extern void func_00388830(void *, void *, f32);
    extern s32 func_00388398(void *);
    extern s32 func_003894A0(s32, s32, f32);
    extern void particle_spawn_still(void *, s32, s32, s32, s32, s32, s32, s32, f32);
    vu0_v4 pos, delta;
    GlowSpritesVars *vars = *(GlowSpritesVars **)(obj + 0x68);
    s32 i;
    s32 color;
    vec_sub_ab(&pos,&D_L01_001E2A40_003DCFD0,obj+0x10);
    func_00388830(&pos,&pos,-0.3f);
    func_00388830(&delta,&pos,0.1f);
    vec_add_ba(&pos,&pos,obj+0x10);
    for (i = 0; i < 4; i++) {
        vars->phase[i] += vars->step[i];
        if (vars->phase[i] >= 255.0f) vars->phase[i] -= 255.0f;
        else if (vars->phase[i] <= 0.0f) vars->phase[i] += 255.0f;
        if (func_00388398(&vars->timer[i])) vars->timer[i] = 255;
        color = func_003894A0(0x4040FFFF, 0x1040FFFF, fabs_asm(0.5f - (f32)(255 - vars->timer[i]) / 255.0f));
        particle_spawn_still(&pos, color, ((s32)vars->phase[i]) & 255, 53, 1, 2, 0, 0, vars->size[i]);
        vec_add_ab(&pos, &pos, &delta);
    }
}
/* localdecomp:end func_L01_003DCFD0 */
