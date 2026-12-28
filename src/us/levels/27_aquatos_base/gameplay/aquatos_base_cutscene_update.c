#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_27.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `aquatos_base_cutscene_update`. Constants changed from PAL to NTSC-U:
 * 0.0733038 -> 0.0610865; 0.0383972 -> 0.0319977; 0.0453786 -> 0.0378155; 0.132645 -> 0.110538;
 * 104 -> 125.
 */
/* localdecomp:start func_L27_003FA300 */
typedef struct {
    /* 0x000 */ u8 unk_00[0x30];
    /* 0x030 */ s32 unk_30;
    /* 0x034 */ s32 unk_34;
    /* 0x038 */ u8 unk_38[0xC];
    /* 0x044 */ s16 count;
    /* 0x046 */ u8 unk_46[0x15A];
    /* 0x1A0 */ u8 *mobys[2];
    /* 0x1A8 */ u8 *unk_1A8;
} AquatosBasePlayingScene;
extern AquatosBasePlayingScene D_L27_001E59C0_003FA300;
extern u8 *D_L27_00238030_003FA300[];
__asm__(".extern D_L27_001D6AE0_003FA300, 4");
extern f32 D_L27_001D6AE0_003FA300;
extern f32 D_L27_001D6AE4_003FA300;
extern f32 D_L27_001D6AE8_003FA300;
extern s32 level_current_us;
extern void cutscene_joint_scale_by_class(void);
extern void update_ship_moby_us(struct Moby *, s32);
extern void func_003A26D0(void);
extern void draw_callback_add(void *, void *);
extern void moby_colour_pulse(struct Moby *, f32 *, s32, s32, f32);
extern void moby_joint2_glow_draw(void);
extern void draw_callback2_add(void *, void *);
extern void cutscene_actor_spiral_burst_us(s32, s32, s32);
extern void joint_smoke_puffs_spawn(void *arg0, s32 arg1);

/* Level setup pass over the level's moby list: sets flags on certain classes, attaches draw
 * callbacks and colour/light settings by class, and on level 0x1B starts a sound or triggers
 * `joint_smoke_puffs_spawn` on a moby depending on a counter. */
void aquatos_base_cutscene_update_us(void) {
    s32 i;
    struct Moby *m;
    s32 j;
    s16 t;

    cutscene_joint_scale_by_class();
    for (i = 0; i < D_L27_001E59C0_003FA300.count; i++) {
        m = D_L27_001E59C0_003FA300.mobys[i];
        if (m != 0 && m->oclass == 0xE29) m->mode_flags |= 0x800;
        if (m->oclass == 0xD54) {
            m->metal_dist = 0;
            for (j = 0; D_L27_00238030_003FA300[j] != 0; j++) {
                if (D_L27_00238030_003FA300[j][0x63] != 0) D_L27_00238030_003FA300[j][0x63] = 1;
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
            moby_colour_pulse(m, &D_L27_001D6AE0_003FA300, 0x80505080, 0x80404038, DEG_TO_RAD(110.0f) * NTSC_FRAME_TIME);
        } else if (t == 0x1977) {
            moby_colour_pulse(m, &D_L27_001D6AE4_003FA300, 0x8080AAAA, 0x80464646, DEG_TO_RAD(130.0f) * NTSC_FRAME_TIME);
        } else if (t == 0x1766) {
            moby_colour_pulse(m, &D_L27_001D6AE8_003FA300, 0x80AAAAFF, 0x80646496, DEG_TO_RAD(380.0f) * NTSC_FRAME_TIME);
        } else if (t == 0x195B || t == 0x1B58 || t == 0x195C || t == 0x175A) {
            draw_callback2_add(moby_joint2_glow_draw, m);
        }
    }
    if (level_current_us == 0x1B) {
        if (D_L27_001E59C0_003FA300.unk_30 == 0) {
            cutscene_actor_spiral_burst_us(0x2B2, 0, 2);
        } else if (D_L27_001E59C0_003FA300.unk_30 == 2 && D_L27_001E59C0_003FA300.unk_34 >= 0x7D) {
            u8 *n = D_L27_001E59C0_003FA300.unk_1A8;
            if (n != 0) {
                joint_smoke_puffs_spawn(n, 0);
                joint_smoke_puffs_spawn(n, 1);
            }
        }
    }
}
/* localdecomp:end func_L27_003FA300 */
