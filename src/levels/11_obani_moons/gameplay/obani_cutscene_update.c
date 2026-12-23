#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_11.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L11_003FCE88 */
typedef struct { u8 pad0[0x44]; s16 count; u8 pad46[0x1A0 - 0x46]; u8 *mobys[1]; } ObaniCutsceneScene;
extern ObaniCutsceneScene cutscene_scene;
extern u8 *D_L11_00238130[];
extern s32 level_current;
__asm__(".extern D_L11_001D6A90, 4");
extern f32 obani_pulse_phase_class_1dee;
extern f32 obani_pulse_phase_class_1977;
extern f32 obani_pulse_phase_class_1766;
extern void cutscene_joint_scale_by_class(void);
extern void update_ship_moby(void *, s32);
extern void draw_ship_glass(void *);
extern void draw_callback3_add(void *, void *);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);
extern void draw_callback2_add(void *, void *);
extern void moby_joint2_glow_draw(void *);
extern void obani_cutscene_pulse_domes_draw(void);

/* Per-frame hook of the playing cutscene: applies the class joint scales, updates and draws the
   player's ship, pulses the color of some classes and queues glow callbacks for others. On level
   11 it also queues the spreading dome effect. */
void obani_cutscene_update(void)
{
    s32 i;
    u8 *moby;
    s16 oclass;
    s32 j;

    cutscene_joint_scale_by_class();
    for (i = 0; i < cutscene_scene.count; i++) {
        moby = cutscene_scene.mobys[i];
        if (moby != 0 && *(s16 *)(moby + 0xAA) == 0xE29) {
            *(u16 *)(moby + 0x34) |= 0x800;
        }
        if (*(s16 *)(moby + 0xAA) == 0xD54) {
            moby[0x63] = 0;
            for (j = 0; D_L11_00238130[j] != 0; j++) {
                if (D_L11_00238130[j][0x63] != 0) {
                    D_L11_00238130[j][0x63] = 1;
                }
            }
            update_ship_moby(moby, 0);
            draw_callback3_add(draw_ship_glass, moby);
        }
        if (moby != 0) {
            oclass = *(s16 *)(moby + 0xAA);
            if (oclass == 0xFA0) {
                if (*(u8 **)(moby + 0x68) != 0) {
                    moby_colour_pulse(moby, *(u8 **)(moby + 0x68) + 0xC, 0x80AAAAD2, 0x80396464, 0.07330383f);
                }
            } else if (oclass == 0x1DEE || oclass == 0x19BC) {
                moby_colour_pulse(moby, &obani_pulse_phase_class_1dee, 0x80505080, 0x80404038, 0.038397245f);
            } else if (oclass == 0x1977) {
                moby_colour_pulse(moby, &obani_pulse_phase_class_1977, 0x8080AAAA, 0x80464646, 0.045378566f);
            } else if (oclass == 0x1766) {
                moby_colour_pulse(moby, &obani_pulse_phase_class_1766, 0x80AAAAFF, 0x80646496, 0.13264504f);
            } else if (oclass == 0x195B || oclass == 0x1B58 || oclass == 0x195C || oclass == 0x175A) {
                draw_callback2_add(moby_joint2_glow_draw, moby);
            }
        }
    }
    if (level_current == 11) {
        draw_callback2_add(obani_cutscene_pulse_domes_draw, 0);
    }
}
/* localdecomp:end func_L11_003FCE88 */
