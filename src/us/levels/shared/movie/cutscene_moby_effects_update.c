#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L06_00407DD0 (src/levels/shared/L06_00407DD0.c): 0.0733038 -> 0.0610865; 0.0383972 -> 0.0319977; 0.0453786 -> 0.0378155; 0.132645 -> 0.110538 */
/* localdecomp:start func_L06_00405228 */
typedef struct {
    u8 pad0[0x44];
    s16 count;
    u8 pad46[0x1A0 - 0x46];
    u8 *mobys[1];
} CutsceneSceneMobys;

extern CutsceneSceneMobys D_L06_001E5A40_00405228;
extern u8 *D_L06_002380B0_00405228[];
extern f32 D_L06_001D6A90_00405228;
__asm__(".extern D_L06_001D6A90_00405228, 4");
extern f32 D_L06_001D6A94_00405228;
__asm__(".extern D_L06_001D6A94_00405228, 16");
extern f32 D_L06_001D6A98_00405228;
__asm__(".extern D_L06_001D6A98_00405228, 16");
extern void cutscene_joint_scale_by_class(void);
extern void func_003A04A0(void *, s32);
extern void func_003A26D0(void *);
extern void draw_callback_add(void *, void *);
extern void draw_callback2_add(void *, void *);
extern void moby_joint2_glow_draw(void *);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);

void cutscene_moby_effects_update_us(void) {
    s32 i;
    u8 *m;
    s16 id;
    s32 j;

    cutscene_joint_scale_by_class();
    for (i = 0; i < D_L06_001E5A40_00405228.count; i++) {
        m = D_L06_001E5A40_00405228.mobys[i];
        if (m != 0 && *(s16 *)(m + 0xAA) == 0xE29) {
            *(u16 *)(m + 0x34) |= 0x800;
        }
        if (*(s16 *)(m + 0xAA) == 0xD54) {
            m[0x63] = 0;
            for (j = 0; D_L06_002380B0_00405228[j] != 0; j++) {
                if (D_L06_002380B0_00405228[j][0x63] != 0) {
                    D_L06_002380B0_00405228[j][0x63] = 1;
                }
            }
            func_003A04A0(m, 0);
            draw_callback_add(func_003A26D0, m);
        }
        if (m != 0) {
            id = *(s16 *)(m + 0xAA);
            if (id == 0xFA0) {
                if (*(u8 **)(m + 0x68) != 0) {
                    moby_colour_pulse(m, *(u8 **)(m + 0x68) + 0xC, 0x80AAAAD2, 0x80396464, 0.061086528f);
                }
            } else if (id == 0x1DEE || id == 0x19BC) {
                moby_colour_pulse(m, &D_L06_001D6A90_00405228, 0x80505080, 0x80404038, 0.031997703f);
            } else if (id == 0x1977) {
                moby_colour_pulse(m, &D_L06_001D6A94_00405228, 0x8080AAAA, 0x80464646, 0.0378154702f);
            } else if (id == 0x1766) {
                moby_colour_pulse(m, &D_L06_001D6A98_00405228, 0x80AAAAFF, 0x80646496, 0.110537529f);
            } else if (id == 0x195B || id == 0x1B58 || id == 0x195C || id == 0x175A) {
                draw_callback2_add(moby_joint2_glow_draw, m);
            }
        }
    }
}
/* localdecomp:end func_L06_00405228 */
