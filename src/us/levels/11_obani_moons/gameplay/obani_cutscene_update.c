#include "common.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/*
 * NTSC-U version of `obani_cutscene_update`. Constants changed from PAL to NTSC-U: 0.0733038 ->
 * 0.0610865; 0.0383972 -> 0.0319977; 0.0453786 -> 0.0378155; 0.132645 -> 0.110538.
 */
/* localdecomp:start func_L11_003F9FA0 */
extern ObaniCutsceneScene D_L11_001E5AC0_003F9FA0;
extern u8 *D_L11_00238130_003F9FA0[];
extern s32 level_current_us;
__asm__(".extern D_L11_001D6A90_003F9FA0, 4");
extern f32 D_L11_001D6A90_003F9FA0;
extern f32 D_L11_001D6A94_003F9FA0;
extern f32 D_L11_001D6A98_003F9FA0;
extern void cutscene_joint_scale_by_class(void);
extern void lerp_float4_destroy_us(void *, s32);
extern void func_003A7AF8(void *);
extern void draw_callback3_add(void *, void *);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);
extern void draw_callback2_add(void *, void *);
extern void moby_joint2_glow_draw(void *);
extern void obani_cutscene_pulse_domes_draw(void);

/* Level setup pass: walks the level's mobys and, by class id, sets a flag, hides or links some, and
 * registers draw callbacks and glow effects for others. */
void obani_cutscene_update_us(void)
{
    s32 i;
    struct Moby *m;
    s16 id;
    s32 j;

    cutscene_joint_scale_by_class();
    for (i = 0; i < D_L11_001E5AC0_003F9FA0.count; i++) {
        m = D_L11_001E5AC0_003F9FA0.mobys[i];
        if (m != 0 && m->oclass == 0xE29) {
            m->mode_flags |= 0x800;
        }
        if (m->oclass == 0xD54) {
            m->metal_dist = 0;
            for (j = 0; D_L11_00238130_003F9FA0[j] != 0; j++) {
                if (D_L11_00238130_003F9FA0[j][0x63] != 0) {
                    D_L11_00238130_003F9FA0[j][0x63] = 1;
                }
            }
            lerp_float4_destroy_us(m, 0);
            draw_callback3_add(func_003A7AF8, m);
        }
        if (m != 0) {
            id = m->oclass;
            if (id == 0xFA0) {
                if (m->pvar != 0) {
                    moby_colour_pulse(m, (u8 *)m->pvar + 0xC, 0x80AAAAD2, 0x80396464, DEG_TO_RAD(210.0f) * NTSC_FRAME_TIME);
                }
            } else if (id == 0x1DEE || id == 0x19BC) {
                moby_colour_pulse(m, &D_L11_001D6A90_003F9FA0, 0x80505080, 0x80404038, DEG_TO_RAD(110.0f) * NTSC_FRAME_TIME);
            } else if (id == 0x1977) {
                moby_colour_pulse(m, &D_L11_001D6A94_003F9FA0, 0x8080AAAA, 0x80464646, DEG_TO_RAD(130.0f) * NTSC_FRAME_TIME);
            } else if (id == 0x1766) {
                moby_colour_pulse(m, &D_L11_001D6A98_003F9FA0, 0x80AAAAFF, 0x80646496, DEG_TO_RAD(380.0f) * NTSC_FRAME_TIME);
            } else if (id == 0x195B || id == 0x1B58 || id == 0x195C || id == 0x175A) {
                draw_callback2_add(moby_joint2_glow_draw, m);
            }
        }
    }
    if (level_current_us == 11) {
        draw_callback2_add(obani_cutscene_pulse_domes_draw, 0);
    }
}
/* localdecomp:end func_L11_003F9FA0 */
