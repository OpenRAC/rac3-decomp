#include "common.h"
#include "names/us/levels/level_18.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L18_00436E90 (src/levels/18_aridia/L18_00436E90.c): 0.0733038 -> 0.0610865; 0.0383972 -> 0.0319977; 0.0453786 -> 0.0378155; 0.132645 -> 0.110538; 99 -> 120; 138 -> 166 */
/* localdecomp:start func_L18_00433BC8 */
typedef struct { u8 p0[0x34]; u16 h34; u8 p36[0x2D]; u8 b63; u8 p64[4]; u8 *p68; u8 p6C[0x3E]; s16 hAA; } AridiaCutsceneMoby;
typedef struct { u8 p0[0x30]; s32 w30; s32 w34; u8 p38[0xC]; s16 h44; u8 p46[0x15A]; AridiaCutsceneMoby *mobys[1]; } AridiaPlayingScene;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_436E90;
typedef int q_436E90 __attribute__((mode(TI)));
extern AridiaPlayingScene playing_scene_aridia_us;
extern AridiaCutsceneMoby *ship_part_mobys_aridia_us[];
extern u8 D_L18_001D6AE0_00433BC8[4];
__asm__(".extern D_L18_001D6AE0_00433BC8, 4");
extern u8 D_L18_001D6AE4_00433BC8[4];
extern u8 D_L18_001D6AE8_00433BC8[4];
extern s32 level_current_us;
extern void cutscene_joint_scale_by_class(void);
extern void func_003A04A0(void *, s32);
extern void draw_callback_add(void *, void *);
extern void func_003A26D0(void *);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);
extern void draw_callback2_add(void *, void *);
extern void moby_joint2_glow_draw(void *);
extern void scene_moby_burst_spawn_us(s32, void *, s32, s32, s32, s32, s32, s32, f32, f32, s32);

/* Level setup loop over the mobys, same as the other level setups: flags class 0xE29, resets class
 * 0xD54 children, and attaches glow effects to several classes; also fires a `scene_moby_burst_spawn_us`
 * effect in level 0x12 at two timer values. */
void cutscene_update_aridia(void) {
    s32 i;
    cutscene_joint_scale_by_class();
    for (i = 0; i < playing_scene_aridia_us.h44; ) {
        s32 id = 0xD54;
        AridiaCutsceneMoby *m = playing_scene_aridia_us.mobys[i];
        s32 n;
        if (m != 0 && m->hAA == 0xE29) m->h34 |= 0x800;
        n = i + 1;
        if (m->hAA == id) {
            m->b63 = 0;
            {
                s32 k;
                for (k = 0; ship_part_mobys_aridia_us[k] != 0; k++) {
                    if (ship_part_mobys_aridia_us[k]->b63 != 0) ship_part_mobys_aridia_us[k]->b63 = 1;
                }
            }
            func_003A04A0(m, 0);
            draw_callback_add(func_003A26D0, m);
        }
        if (m != 0) {
            s32 h = m->hAA;
            if (h == 0xFA0) {
                if (m->p68 != 0) moby_colour_pulse(m, m->p68 + 0xC, 0x80AAAAD2, 0x80396464, 0.061086528f);
            } else if (h == 0x1DEE || h == 0x19BC) {
                moby_colour_pulse(m, D_L18_001D6AE0_00433BC8, 0x80505080, 0x80404038, 0.031997703f);
            } else if (h == 0x1977) {
                moby_colour_pulse(m, D_L18_001D6AE4_00433BC8, 0x8080AAAA, 0x80464646, 0.0378154702f);
            } else if (h == 0x1766) {
                moby_colour_pulse(m, D_L18_001D6AE8_00433BC8, 0x80AAAAFF, 0x80646496, 0.110537529f);
            } else if (h == 0x195B || h == 0x1B58 || h == 0x195C || h == 0x175A) {
                draw_callback2_add(moby_joint2_glow_draw, m);
            }
        }
        i = n;
    }
    if (level_current_us == 0x12 && playing_scene_aridia_us.w30 == 0 && (playing_scene_aridia_us.w34 == 0x78 || playing_scene_aridia_us.w34 == 0xA6)) {
        V4_436E90 v;
        *(q_436E90 *)&v = 0;
        v.z = 1.0f;
        scene_moby_burst_spawn_us(1, &v, 0x19, 0x19, 0x96, 0x64, 0x50204080, 0x50204080, 1.0f, 1.0f, 0x50204080);
    }
}
/* localdecomp:end func_L18_00433BC8 */
