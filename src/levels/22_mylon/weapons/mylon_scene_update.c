#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_22.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L22_00429B20 */
extern MylonSceneUpdatePlayingScene mylon_playing_scene;
extern u8 *D_L22_00239AB0[];
__asm__(".extern D_L22_001D6A90, 4");
extern f32 mylon_pulse_phase_class_1dee;
extern f32 mylon_pulse_phase_class_1977;
extern f32 mylon_pulse_phase_class_1766;
extern s32 level_current;
extern void cutscene_joint_scale_by_class(void);
extern void update_ship_moby(struct Moby *, s32);
extern void draw_ship_glass(void);
extern void draw_callback_add(void *, void *);
extern void moby_colour_pulse(struct Moby *, f32 *, s32, s32, f32);
extern void moby_joint2_glow_draw(void);
extern void draw_callback2_add(void *, void *);
extern void scene_moby_burst_spawn(s32, vu0_v4 *, s32, s32, s32, s32, u32, u32, u32, f32, f32);

/* Per-frame effects for the mobys of the record at `mylon_playing_scene` (probably the playing
   cutscene's actors): updates the ship and registers its reflection, pulses the colors of some
   classes, registers glow draws for others, and on level 22 spawns two particle bursts while the
   record's +0x30 value is 0x2900000000. */
void mylon_scene_update(void) {
    s32 i;
    struct Moby *moby;
    s32 j;
    s16 moby_class;
    vu0_v4 burst_offset;

    cutscene_joint_scale_by_class();
    for (i = 0; i < mylon_playing_scene.count; i++) {
        moby = mylon_playing_scene.mobys[i];
        if (moby != 0 && moby->oclass == 0xE29) moby->mode_flags |= 0x800;
        if (moby->oclass == 0xD54) {
            moby->metal_dist = 0;
            for (j = 0; D_L22_00239AB0[j] != 0; j++) {
                if (D_L22_00239AB0[j][0x63] != 0) D_L22_00239AB0[j][0x63] = 1;
            }
            update_ship_moby(moby, 0);
            draw_callback_add(draw_ship_glass, moby);
        }
        if (moby == 0) continue;
        moby_class = moby->oclass;
        if (moby_class == 0xFA0) {
            if (moby->pvar != 0) {
                moby_colour_pulse(moby, (f32 *)((u8 *)moby->pvar + 0xC), 0x80AAAAD2, 0x80396464, 0.07330383f);
            }
        } else if (moby_class == 0x1DEE || moby_class == 0x19BC) {
            moby_colour_pulse(moby, &mylon_pulse_phase_class_1dee, 0x80505080, 0x80404038, 0.038397245f);
        } else if (moby_class == 0x1977) {
            moby_colour_pulse(moby, &mylon_pulse_phase_class_1977, 0x8080AAAA, 0x80464646, 0.045378566f);
        } else if (moby_class == 0x1766) {
            moby_colour_pulse(moby, &mylon_pulse_phase_class_1766, 0x80AAAAFF, 0x80646496, 0.13264504f);
        } else if (moby_class == 0x195B || moby_class == 0x1B58 || moby_class == 0x195C || moby_class == 0x175A) {
            draw_callback2_add(moby_joint2_glow_draw, moby);
        }
    }
    if (level_current == 0x16 && mylon_playing_scene.unk_30 == 0x2900000000UL) {
        vu0_v4 *burst_offset_ptr = &burst_offset; /* retail keeps &v in a saved register */
        qzero(&burst_offset);
        burst_offset.z += 2.0f;
        scene_moby_burst_spawn(2, burst_offset_ptr, 0x14, 2, 0x64, 0x32, 0x60204080, 0x80204080, 0x80204080, 1.0f, 1.0f);
        qzero(&burst_offset);
        burst_offset.z += 1.0f;
        scene_moby_burst_spawn(3, burst_offset_ptr, 0x14, 2, 0x64, 0x32, 0x60204080, 0x80204080, 0x80204080, 1.0f, 1.0f);
    }
}
/* localdecomp:end func_L22_00429B20 */
