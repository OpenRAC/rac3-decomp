#include "common.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L04_00434098 (src/levels/04_marcadia/L04_00434098.c): 0.0733038 -> 0.0610865; 0.0383972 -> 0.0319977; 0.0453786 -> 0.0378155; 0.132645 -> 0.110538 */
/* localdecomp:start func_L04_00430F70 */
typedef struct { u8 pad0[0x30]; s32 f30; u8 pad34[0x44 - 0x34]; s16 count; u8 pad46[0x1A0 - 0x46]; u8 *mobys[1]; } PlayingSceneViewUs;
extern PlayingSceneViewUs playing_scene_marcadia_us;
extern u8 *ship_part_mobys_marcadia_us[];
extern s32 level_current_us;
__asm__(".extern D_L04_001D6A90_00430F70, 4");
extern f32 D_L04_001D6A90_00430F70;
extern f32 D_L04_001D6A94_00430F70;
extern f32 D_L04_001D6A98_00430F70;
extern void cutscene_joint_scale_by_class(void);
extern void func_003A04A0(void *, s32);
extern void func_003A26D0(void *);
extern void draw_callback_add(void *, void *);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);
extern void draw_callback2_add(void *, void *);
extern void moby_joint2_glow_draw(void *);
extern void moby_group_share_lighting(void);

/* Level setup loop over the mobys: flags class 0xE29 mobys, resets class 0xD54 children and hooks
 * draw callbacks, and attaches colored glow effects to mobys of several classes (0xFA0, 0x1DEE,
 * 0x19BC, 0x1977, 0x1766, 0x195B...). */
void cutscene_update_marcadia_us(void)
{
    s32 i;
    u8 *m;
    s16 id;
    s32 j;

    cutscene_joint_scale_by_class();
    for (i = 0; i < playing_scene_marcadia_us.count; i++) {
        m = playing_scene_marcadia_us.mobys[i];
        if (m != 0 && *(s16 *)(m + 0xAA) == 0xE29) {
            *(u16 *)(m + 0x34) |= 0x800;
        }
        if (*(s16 *)(m + 0xAA) == 0xD54) {
            m[0x63] = 0;
            for (j = 0; ship_part_mobys_marcadia_us[j] != 0; j++) {
                if (ship_part_mobys_marcadia_us[j][0x63] != 0) {
                    ship_part_mobys_marcadia_us[j][0x63] = 1;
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
                moby_colour_pulse(m, &D_L04_001D6A90_00430F70, 0x80505080, 0x80404038, 0.031997703f);
            } else if (id == 0x1977) {
                moby_colour_pulse(m, &D_L04_001D6A94_00430F70, 0x8080AAAA, 0x80464646, 0.0378154702f);
            } else if (id == 0x1766) {
                moby_colour_pulse(m, &D_L04_001D6A98_00430F70, 0x80AAAAFF, 0x80646496, 0.110537529f);
            } else if (id == 0x195B || id == 0x1B58 || id == 0x195C || id == 0x175A) {
                draw_callback2_add(moby_joint2_glow_draw, m);
            }
        }
    }
    if (level_current_us == 4 && playing_scene_marcadia_us.f30 == 5) {
        moby_group_share_lighting();
    }
}
/* localdecomp:end func_L04_00430F70 */
