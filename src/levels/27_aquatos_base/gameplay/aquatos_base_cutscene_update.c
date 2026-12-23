#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_27.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L27_003FCDE0 */
typedef struct { u8 p0[0x30]; s32 f30; s32 f34; u8 p38[0xC]; s16 count; u8 p46[0x15A]; u8 *mobys[2]; u8 *f1A8; } AquatosBasePlayingScene;
extern AquatosBasePlayingScene playing_scene_record_aquatos_base;
extern u8 *D_L27_00238030[];
__asm__(".extern D_L27_001D6AE0, 4");
extern f32 aquatos_base_pulse_phase_class_1dee;
extern f32 aquatos_base_pulse_phase_class_1977;
extern f32 aquatos_base_pulse_phase_class_1766;
extern s32 level_current;
extern void cutscene_joint_scale_by_class(void);
extern void update_ship_moby(u8 *, s32);
extern void draw_ship_glass(void);
extern void draw_callback_add(void *, void *);
extern void moby_colour_pulse(u8 *, f32 *, s32, s32, f32);
extern void moby_joint2_glow_draw(void);
extern void draw_callback2_add(void *, void *);
extern void cutscene_actor_spiral_burst(s32, s32, s32);
extern void joint_smoke_puffs_spawn(void *arg0, s32 arg1);

/* Per-frame effects for the mobys of the playing scene, chosen by class (pulsing colors, glows,
   the ship's update). On level 27 it also adds a particle burst in scene 0 and smoke from two
   joints of the third listed moby late in scene 2. */
void aquatos_base_cutscene_update(void) {
    s32 i;
    u8 *moby;
    s32 j;
    s16 moby_class;

    cutscene_joint_scale_by_class();
    for (i = 0; i < playing_scene_record_aquatos_base.count; i++) {
        moby = playing_scene_record_aquatos_base.mobys[i];
        if (moby != 0 && *(s16 *)(moby + 0xAA) == 0xE29) *(u16 *)(moby + 0x34) |= 0x800;
        if (*(s16 *)(moby + 0xAA) == 0xD54) {
            moby[0x63] = 0;
            for (j = 0; D_L27_00238030[j] != 0; j++) {
                if (D_L27_00238030[j][0x63] != 0) D_L27_00238030[j][0x63] = 1;
            }
            update_ship_moby(moby, 0);
            draw_callback_add(draw_ship_glass, moby);
        }
        if (moby == 0) continue;
        moby_class = *(s16 *)(moby + 0xAA);
        if (moby_class == 0xFA0) {
            if (*(u8 **)(moby + 0x68) != 0) {
                moby_colour_pulse(moby, (f32 *)(*(u8 **)(moby + 0x68) + 0xC), 0x80AAAAD2, 0x80396464, 0.07330383f);
            }
        } else if (moby_class == 0x1DEE || moby_class == 0x19BC) {
            moby_colour_pulse(moby, &aquatos_base_pulse_phase_class_1dee, 0x80505080, 0x80404038, 0.038397245f);
        } else if (moby_class == 0x1977) {
            moby_colour_pulse(moby, &aquatos_base_pulse_phase_class_1977, 0x8080AAAA, 0x80464646, 0.045378566f);
        } else if (moby_class == 0x1766) {
            moby_colour_pulse(moby, &aquatos_base_pulse_phase_class_1766, 0x80AAAAFF, 0x80646496, 0.13264504f);
        } else if (moby_class == 0x195B || moby_class == 0x1B58 || moby_class == 0x195C || moby_class == 0x175A) {
            draw_callback2_add(moby_joint2_glow_draw, moby);
        }
    }
    if (level_current == 0x1B) {
        if (playing_scene_record_aquatos_base.f30 == 0) {
            cutscene_actor_spiral_burst(0x2B2, 0, 2);
        } else if (playing_scene_record_aquatos_base.f30 == 2 && playing_scene_record_aquatos_base.f34 >= 0x68) {
            u8 *smoker = playing_scene_record_aquatos_base.f1A8;
            if (smoker != 0) {
                joint_smoke_puffs_spawn(smoker, 0);
                joint_smoke_puffs_spawn(smoker, 1);
            }
        }
    }
}
/* localdecomp:end func_L27_003FCDE0 */
