#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_18.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/cutscene.h"

/*
 * NTSC-U version of `cutscene_update_aridia`. Constants changed from PAL to NTSC-U: 0.0733038 ->
 * 0.0610865; 0.0383972 -> 0.0319977; 0.0453786 -> 0.0378155; 0.132645 -> 0.110538; 99 -> 120; 138
 * -> 166.
 */
/* localdecomp:start func_L18_00433BC8 */
extern CutscenePlayback playing_scene_aridia_us;
extern struct Moby *ship_part_mobys_aridia_us[];
extern u8 D_L18_001D6AE0_00433BC8[4];
__asm__(".extern D_L18_001D6AE0_00433BC8, 4");
extern u8 D_L18_001D6AE4_00433BC8[4];
extern u8 D_L18_001D6AE8_00433BC8[4];
extern s32 level_current_us;
extern void cutscene_joint_scale_by_class(void);
extern void update_ship_moby_us(void *, s32);
extern void draw_callback_add(void *, void *);
extern void func_003A26D0(void *);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);
extern void draw_callback2_add(void *, void *);
extern void moby_joint2_glow_draw(void *);
extern void scene_moby_burst_spawn_us(s32, void *, s32, s32, s32, s32, s32, s32, f32, f32, s32);

/* Level setup loop over the mobys, same as the other level setups: flags class 0xE29, resets class
 * 0xD54 children, and attaches glow effects to several classes; also fires a `scene_moby_burst_spawn_us`
 * effect in level 0x12 at two timer values. */
void cutscene_update_aridia_us(void) {
    s32 i;
    cutscene_joint_scale_by_class();
    for (i = 0; i < playing_scene_aridia_us.actor_count; ) {
        s32 id = 0xD54;
        struct Moby *m = playing_scene_aridia_us.actors[i];
        s32 n;
        if (m != 0 && m->oclass == 0xE29) m->mode_flags |= 0x800;
        n = i + 1;
        if (m->oclass == id) {
            m->metal_dist = 0;
            {
                s32 k;
                for (k = 0; ship_part_mobys_aridia_us[k] != 0; k++) {
                    if (ship_part_mobys_aridia_us[k]->metal_dist != 0) ship_part_mobys_aridia_us[k]->metal_dist = 1;
                }
            }
            update_ship_moby_us(m, 0);
            draw_callback_add(func_003A26D0, m);
        }
        if (m != 0) {
            s32 h = m->oclass;
            if (h == 0xFA0) {
                if (m->pvar != 0) moby_colour_pulse(m, m->pvar + 0xC, 0x80AAAAD2, 0x80396464, DEG_TO_RAD(210.0f) * NTSC_FRAME_TIME);
            } else if (h == 0x1DEE || h == 0x19BC) {
                moby_colour_pulse(m, D_L18_001D6AE0_00433BC8, 0x80505080, 0x80404038, DEG_TO_RAD(110.0f) * NTSC_FRAME_TIME);
            } else if (h == 0x1977) {
                moby_colour_pulse(m, D_L18_001D6AE4_00433BC8, 0x8080AAAA, 0x80464646, DEG_TO_RAD(130.0f) * NTSC_FRAME_TIME);
            } else if (h == 0x1766) {
                moby_colour_pulse(m, D_L18_001D6AE8_00433BC8, 0x80AAAAFF, 0x80646496, DEG_TO_RAD(380.0f) * NTSC_FRAME_TIME);
            } else if (h == 0x195B || h == 0x1B58 || h == 0x195C || h == 0x175A) {
                draw_callback2_add(moby_joint2_glow_draw, m);
            }
        }
        i = n;
    }
    if (level_current_us == 0x12 && playing_scene_aridia_us.slot == 0 && (playing_scene_aridia_us.frame == 0x78 || playing_scene_aridia_us.frame == 0xA6)) {
        vu0_v4 v;
        *(vu0_q *)&v = 0;
        v.z = 1.0f;
        scene_moby_burst_spawn_us(1, &v, 0x19, 0x19, 0x96, 0x64, 0x50204080, 0x50204080, 1.0f, 1.0f, 0x50204080);
    }
}
/* localdecomp:end func_L18_00433BC8 */
