#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_22.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

#include "vu0.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L22_00426C00 */
extern MylonSceneUpdatePlayingScene D_L22_001E6E40_00426C00;
extern u8 *D_L22_00239AB0_00426C00[];
__asm__(".extern D_L22_001D6A90_00426C00, 4");
extern f32 D_L22_001D6A90_00426C00;
extern f32 D_L22_001D6A94_00426C00;
extern f32 D_L22_001D6A98_00426C00;
extern s32 level_current_us;
extern void cutscene_joint_scale_by_class(void);
extern void update_ship_moby_us(struct Moby *, s32);
extern void func_003A26D0(void);
extern void draw_callback_add(void *, void *);
extern void moby_colour_pulse(struct Moby *, f32 *, s32, s32, f32);
extern void moby_joint2_glow_draw(void);
extern void draw_callback2_add(void *, void *);
extern void scene_moby_burst_spawn_us(s32, vu0_v4 *, s32, s32, s32, s32, u32, u32, u32, f32, f32);

/* Level setup: walks the level's moby list and, by each moby's class, sets flags, registers draw
 * callbacks or applies a light colour and radius to it with `moby_colour_pulse`. */
void mylon_scene_update_us(void) {
    s32 i;
    struct Moby *m;
    s32 j;
    s16 t;
    vu0_v4 v;

    cutscene_joint_scale_by_class();
    for (i = 0; i < D_L22_001E6E40_00426C00.count; i++) {
        m = D_L22_001E6E40_00426C00.mobys[i];
        if (m != 0 && m->oclass == 0xE29) m->mode_flags |= 0x800;
        if (m->oclass == 0xD54) {
            m->metal_dist = 0;
            for (j = 0; D_L22_00239AB0_00426C00[j] != 0; j++) {
                if (D_L22_00239AB0_00426C00[j][0x63] != 0) D_L22_00239AB0_00426C00[j][0x63] = 1;
            }
            update_ship_moby_us(m, 0);
            draw_callback_add(func_003A26D0, m);
        }
        if (m == 0) continue;
        t = m->oclass;
        if (t == 0xFA0) {
            if (m->pvar != 0) {
                moby_colour_pulse(m, (f32 *)((u8 *)m->pvar + 0xC), 0x80AAAAD2, 0x80396464, DEG_TO_RAD(210.0f) * NTSC_FRAME_TIME);
            }
        } else if (t == 0x1DEE || t == 0x19BC) {
            moby_colour_pulse(m, &D_L22_001D6A90_00426C00, 0x80505080, 0x80404038, DEG_TO_RAD(110.0f) * NTSC_FRAME_TIME);
        } else if (t == 0x1977) {
            moby_colour_pulse(m, &D_L22_001D6A94_00426C00, 0x8080AAAA, 0x80464646, DEG_TO_RAD(130.0f) * NTSC_FRAME_TIME);
        } else if (t == 0x1766) {
            moby_colour_pulse(m, &D_L22_001D6A98_00426C00, 0x80AAAAFF, 0x80646496, DEG_TO_RAD(380.0f) * NTSC_FRAME_TIME);
        } else if (t == 0x195B || t == 0x1B58 || t == 0x195C || t == 0x175A) {
            draw_callback2_add(moby_joint2_glow_draw, m);
        }
    }
    if (level_current_us == 0x16 && D_L22_001E6E40_00426C00.unk_30 == 0x3200000000UL) {
        vu0_v4 *p = &v; /* retail keeps &v in a saved register */
        qzero(&v);
        v.z += 2.0f;
        scene_moby_burst_spawn_us(2, p, 0x14, 2, 0x64, 0x32, 0x60204080, 0x80204080, 0x80204080, 1.0f, 1.0f);
        qzero(&v);
        v.z += 1.0f;
        scene_moby_burst_spawn_us(3, p, 0x14, 2, 0x64, 0x32, 0x60204080, 0x80204080, 0x80204080, 1.0f, 1.0f);
    }
}
/* localdecomp:end func_L22_00426C00 */
