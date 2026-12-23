#include "common.h"
#include "names/us/levels/level_27.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L27_003FCDE0 (src/levels/27_aquatos_base/L27_003FCDE0.c): 0.0733038 -> 0.0610865; 0.0383972 -> 0.0319977; 0.0453786 -> 0.0378155; 0.132645 -> 0.110538; 104 -> 125 */
/* localdecomp:start func_L27_003FA300 */
typedef struct { u8 p0[0x30]; s32 f30; s32 f34; u8 p38[0xC]; s16 count; u8 p46[0x15A]; u8 *mobys[2]; u8 *f1A8; } AquatosBasePlayingScene;
extern AquatosBasePlayingScene D_L27_001E59C0_003FA300;
extern u8 *D_L27_00238030_003FA300[];
__asm__(".extern D_L27_001D6AE0_003FA300, 4");
extern f32 D_L27_001D6AE0_003FA300;
extern f32 D_L27_001D6AE4_003FA300;
extern f32 D_L27_001D6AE8_003FA300;
extern s32 level_current_us;
extern void cutscene_joint_scale_by_class(void);
extern void func_003A04A0(u8 *, s32);
extern void func_003A26D0(void);
extern void draw_callback_add(void *, void *);
extern void moby_colour_pulse(u8 *, f32 *, s32, s32, f32);
extern void moby_joint2_glow_draw(void);
extern void draw_callback2_add(void *, void *);
extern void cutscene_actor_spiral_burst_us(s32, s32, s32);
extern void joint_smoke_puffs_spawn(void *arg0, s32 arg1);

/* Level setup pass over the level's moby list: sets flags on certain classes, attaches draw
 * callbacks and colour/light settings by class, and on level 0x1B starts a sound or triggers
 * `joint_smoke_puffs_spawn` on a moby depending on a counter. */
void aquatos_base_cutscene_update_us(void) {
    s32 i;
    u8 *m;
    s32 j;
    s16 t;

    cutscene_joint_scale_by_class();
    for (i = 0; i < D_L27_001E59C0_003FA300.count; i++) {
        m = D_L27_001E59C0_003FA300.mobys[i];
        if (m != 0 && *(s16 *)(m + 0xAA) == 0xE29) *(u16 *)(m + 0x34) |= 0x800;
        if (*(s16 *)(m + 0xAA) == 0xD54) {
            m[0x63] = 0;
            for (j = 0; D_L27_00238030_003FA300[j] != 0; j++) {
                if (D_L27_00238030_003FA300[j][0x63] != 0) D_L27_00238030_003FA300[j][0x63] = 1;
            }
            func_003A04A0(m, 0);
            draw_callback_add(func_003A26D0, m);
        }
        if (m == 0) continue;
        t = *(s16 *)(m + 0xAA);
        if (t == 0xFA0) {
            if (*(u8 **)(m + 0x68) != 0) {
                moby_colour_pulse(m, (f32 *)(*(u8 **)(m + 0x68) + 0xC), 0x80AAAAD2, 0x80396464, 0.061086528f);
            }
        } else if (t == 0x1DEE || t == 0x19BC) {
            moby_colour_pulse(m, &D_L27_001D6AE0_003FA300, 0x80505080, 0x80404038, 0.031997703f);
        } else if (t == 0x1977) {
            moby_colour_pulse(m, &D_L27_001D6AE4_003FA300, 0x8080AAAA, 0x80464646, 0.0378154702f);
        } else if (t == 0x1766) {
            moby_colour_pulse(m, &D_L27_001D6AE8_003FA300, 0x80AAAAFF, 0x80646496, 0.110537529f);
        } else if (t == 0x195B || t == 0x1B58 || t == 0x195C || t == 0x175A) {
            draw_callback2_add(moby_joint2_glow_draw, m);
        }
    }
    if (level_current_us == 0x1B) {
        if (D_L27_001E59C0_003FA300.f30 == 0) {
            cutscene_actor_spiral_burst_us(0x2B2, 0, 2);
        } else if (D_L27_001E59C0_003FA300.f30 == 2 && D_L27_001E59C0_003FA300.f34 >= 0x7D) {
            u8 *n = D_L27_001E59C0_003FA300.f1A8;
            if (n != 0) {
                joint_smoke_puffs_spawn(n, 0);
                joint_smoke_puffs_spawn(n, 1);
            }
        }
    }
}
/* localdecomp:end func_L27_003FA300 */
