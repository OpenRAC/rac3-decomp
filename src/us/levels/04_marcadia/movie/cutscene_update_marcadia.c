#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_movie.h"
#include "structs/cutscene.h"

/*
 * NTSC-U version of `cutscene_update_marcadia`. Constants changed from PAL to NTSC-U: 0.0733038 ->
 * 0.0610865; 0.0383972 -> 0.0319977; 0.0453786 -> 0.0378155; 0.132645 -> 0.110538.
 */
/* localdecomp:start func_L04_00430F70 */
extern CutscenePlayback playing_scene_marcadia_us;
extern u8 *ship_part_mobys_marcadia_us[];
extern s32 level_current_us;
__asm__(".extern D_L04_001D6A90_00430F70, 4");
extern f32 D_L04_001D6A90_00430F70;
extern f32 D_L04_001D6A94_00430F70;
extern f32 D_L04_001D6A98_00430F70;
extern void cutscene_joint_scale_by_class(void);
extern void update_ship_moby_us(void *, s32);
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
    struct Moby *m;
    s16 id;
    s32 j;

    cutscene_joint_scale_by_class();
    for (i = 0; i < playing_scene_marcadia_us.actor_count; i++) {
        m = playing_scene_marcadia_us.actors[i];
        if (m != 0 && m->oclass == 0xE29) {
            m->mode_flags |= 0x800;
        }
        if (m->oclass == 0xD54) {
            m->metal_dist = 0;
            for (j = 0; ship_part_mobys_marcadia_us[j] != 0; j++) {
                if (ship_part_mobys_marcadia_us[j][0x63] != 0) {
                    ship_part_mobys_marcadia_us[j][0x63] = 1;
                }
            }
            update_ship_moby_us(m, 0);
            draw_callback_add(func_003A26D0, m);
        }
        if (m != 0) {
            id = m->oclass;
            if (id == 0xFA0) {
                if (m->pvar != 0) {
                    moby_colour_pulse(m, (u8 *)m->pvar + 0xC, 0x80AAAAD2, 0x80396464, DEG_TO_RAD(210.0f) * NTSC_FRAME_TIME);
                }
            } else if (id == 0x1DEE || id == 0x19BC) {
                moby_colour_pulse(m, &D_L04_001D6A90_00430F70, 0x80505080, 0x80404038, DEG_TO_RAD(110.0f) * NTSC_FRAME_TIME);
            } else if (id == 0x1977) {
                moby_colour_pulse(m, &D_L04_001D6A94_00430F70, 0x8080AAAA, 0x80464646, DEG_TO_RAD(130.0f) * NTSC_FRAME_TIME);
            } else if (id == 0x1766) {
                moby_colour_pulse(m, &D_L04_001D6A98_00430F70, 0x80AAAAFF, 0x80646496, DEG_TO_RAD(380.0f) * NTSC_FRAME_TIME);
            } else if (id == 0x195B || id == 0x1B58 || id == 0x195C || id == 0x175A) {
                draw_callback2_add(moby_joint2_glow_draw, m);
            }
        }
    }
    if (level_current_us == 4 && playing_scene_marcadia_us.slot == 5) {
        moby_group_share_lighting();
    }
}
/* localdecomp:end func_L04_00430F70 */
