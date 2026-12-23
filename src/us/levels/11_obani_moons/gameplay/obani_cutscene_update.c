#include "common.h"
#include "names/us/levels/level_11.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L11_003FCE88 (src/levels/11_obani_moons/L11_003FCE88.c): 0.0733038 -> 0.0610865; 0.0383972 -> 0.0319977; 0.0453786 -> 0.0378155; 0.132645 -> 0.110538 */
/* localdecomp:start func_L11_003F9FA0 */
typedef struct { u8 pad0[0x44]; s16 count; u8 pad46[0x1A0 - 0x46]; u8 *mobys[1]; } ObaniCutsceneScene;
extern ObaniCutsceneScene D_L11_001E5AC0_003F9FA0;
extern u8 *D_L11_00238130_003F9FA0[];
extern s32 level_current_us;
__asm__(".extern D_L11_001D6A90_003F9FA0, 4");
extern f32 D_L11_001D6A90_003F9FA0;
extern f32 D_L11_001D6A94_003F9FA0;
extern f32 D_L11_001D6A98_003F9FA0;
extern void cutscene_joint_scale_by_class(void);
extern void func_003A58C0(void *, s32);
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
    u8 *m;
    s16 id;
    s32 j;

    cutscene_joint_scale_by_class();
    for (i = 0; i < D_L11_001E5AC0_003F9FA0.count; i++) {
        m = D_L11_001E5AC0_003F9FA0.mobys[i];
        if (m != 0 && *(s16 *)(m + 0xAA) == 0xE29) {
            *(u16 *)(m + 0x34) |= 0x800;
        }
        if (*(s16 *)(m + 0xAA) == 0xD54) {
            m[0x63] = 0;
            for (j = 0; D_L11_00238130_003F9FA0[j] != 0; j++) {
                if (D_L11_00238130_003F9FA0[j][0x63] != 0) {
                    D_L11_00238130_003F9FA0[j][0x63] = 1;
                }
            }
            func_003A58C0(m, 0);
            draw_callback3_add(func_003A7AF8, m);
        }
        if (m != 0) {
            id = *(s16 *)(m + 0xAA);
            if (id == 0xFA0) {
                if (*(u8 **)(m + 0x68) != 0) {
                    moby_colour_pulse(m, *(u8 **)(m + 0x68) + 0xC, 0x80AAAAD2, 0x80396464, 0.061086528f);
                }
            } else if (id == 0x1DEE || id == 0x19BC) {
                moby_colour_pulse(m, &D_L11_001D6A90_003F9FA0, 0x80505080, 0x80404038, 0.031997703f);
            } else if (id == 0x1977) {
                moby_colour_pulse(m, &D_L11_001D6A94_003F9FA0, 0x8080AAAA, 0x80464646, 0.0378154702f);
            } else if (id == 0x1766) {
                moby_colour_pulse(m, &D_L11_001D6A98_003F9FA0, 0x80AAAAFF, 0x80646496, 0.110537529f);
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
