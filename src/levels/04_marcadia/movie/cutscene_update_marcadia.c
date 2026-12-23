#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L04_00434098 */
typedef struct { u8 pad0[0x30]; s32 f30; u8 pad34[0x44 - 0x34]; s16 count; u8 pad46[0x1A0 - 0x46]; u8 *mobys[1]; } PlayingSceneViewUs;
extern PlayingSceneViewUs marcadia_playing_scene;
extern u8 *ship_part_mobys_marcadia[];
extern s32 level_current;
__asm__(".extern D_L04_001D6A90, 4");
extern f32 marcadia_pulse_phase_class_1dee;
extern f32 marcadia_pulse_phase_class_1977;
extern f32 marcadia_pulse_phase_class_1766;
extern void cutscene_joint_scale_by_class(void);
extern void update_ship_moby(void *, s32);
extern void draw_ship_glass(void *);
extern void draw_callback_add(void *, void *);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);
extern void draw_callback2_add(void *, void *);
extern void moby_joint2_glow_draw(void *);
extern void moby_group_share_lighting(void);

/* Per-frame update of the Marcadia cutscenes: sets up color pulses, draw callbacks and other
   fix-ups for the playing scene's mobys by class, and runs an extra effect during scene 5 on
   level 4. */
void cutscene_update_marcadia(void)
{
    s32 i;
    u8 *moby;
    s16 oclass;
    s32 j;

    cutscene_joint_scale_by_class();
    for (i = 0; i < marcadia_playing_scene.count; i++) {
        moby = marcadia_playing_scene.mobys[i];
        if (moby != 0 && *(s16 *)(moby + 0xAA) == 0xE29) {
            *(u16 *)(moby + 0x34) |= 0x800;
        }
        if (*(s16 *)(moby + 0xAA) == 0xD54) {
            moby[0x63] = 0;
            for (j = 0; ship_part_mobys_marcadia[j] != 0; j++) {
                if (ship_part_mobys_marcadia[j][0x63] != 0) {
                    ship_part_mobys_marcadia[j][0x63] = 1;
                }
            }
            update_ship_moby(moby, 0);
            draw_callback_add(draw_ship_glass, moby);
        }
        if (moby != 0) {
            oclass = *(s16 *)(moby + 0xAA);
            if (oclass == 0xFA0) {
                if (*(u8 **)(moby + 0x68) != 0) {
                    moby_colour_pulse(moby, *(u8 **)(moby + 0x68) + 0xC, 0x80AAAAD2, 0x80396464, 0.07330383f);
                }
            } else if (oclass == 0x1DEE || oclass == 0x19BC) {
                moby_colour_pulse(moby, &marcadia_pulse_phase_class_1dee, 0x80505080, 0x80404038, 0.038397245f);
            } else if (oclass == 0x1977) {
                moby_colour_pulse(moby, &marcadia_pulse_phase_class_1977, 0x8080AAAA, 0x80464646, 0.045378566f);
            } else if (oclass == 0x1766) {
                moby_colour_pulse(moby, &marcadia_pulse_phase_class_1766, 0x80AAAAFF, 0x80646496, 0.13264504f);
            } else if (oclass == 0x195B || oclass == 0x1B58 || oclass == 0x195C || oclass == 0x175A) {
                draw_callback2_add(moby_joint2_glow_draw, moby);
            }
        }
    }
    if (level_current == 4 && marcadia_playing_scene.f30 == 5) {
        moby_group_share_lighting();
    }
}
/* localdecomp:end func_L04_00434098 */
