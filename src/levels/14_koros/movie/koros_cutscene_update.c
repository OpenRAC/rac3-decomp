#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_14.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L14_0040F408 */
#include "vu0.h"

typedef struct {
    u8 p0[0x30];
    s32 scene;
    s32 frame;
    u8 p38[0xC];
    s16 count;
    u8 p46[0x15A];
    u8 *mobys[5];
} KorosCutscenePlayback;

extern KorosCutscenePlayback cutscene_playback_koros;
extern u8 *D_L14_00239530[];
extern f32 koros_colour_pulse_phase_a;
__asm__(".extern D_L14_001D6A90, 4");
extern f32 koros_colour_pulse_phase_b;
extern f32 koros_colour_pulse_phase_c;
extern s32 koros_spark_emitter_start_frames[] __attribute__((section(".sdata")));
extern f32 koros_spark_emitter_yaws[] __attribute__((section(".sdata")));
extern f32 koros_spark_emitter_tilts[] __attribute__((section(".sdata")));
__asm__(".extern D_L14_001D6B88, 8");
__asm__(".extern D_L14_001D6B98, 8");
__asm__(".extern D_L14_001D6BA8, 8");
extern f32 D_L14_001DF058;
extern s32 level_current;

extern void cutscene_joint_scale_by_class(void);
extern void update_ship_moby(void *, s32);
extern void draw_callback_add(void *, void *);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);
extern void draw_callback2_add(void *, void *);
extern u8 *cutscene_find_moby_by_class(s32);
extern void koros_cutscene_sparks_reset(void);
extern void koros_cutscene_spark_add(u8 *, s32, s32, s32, f32, f32);
extern void koros_cutscene_piece_break_off(u8 *, s32);
extern void draw_ship_glass(void *);
extern void moby_joint2_glow_draw(void *);
extern void koros_cutscene_glow_draw(void *);
extern void koros_cutscene_sparks_draw(void *);

/* from the NTSC-U draft of func_L14_0040C510 */
void koros_cutscene_update(void) {
    s32 i;
    u8 *moby;
    s32 j;
    s16 class_id;
    u8 *centerpiece;
    u8 *glow_target;
    s32 k;
    vu0_v4 rotation;

    cutscene_joint_scale_by_class();
    for (i = 0; i < cutscene_playback_koros.count; i++) {
        moby = cutscene_playback_koros.mobys[i];
        if (moby != 0 && *(s16 *)(moby + 0xAA) == 0xE29) *(u16 *)(moby + 0x34) |= 0x800;
        if (*(s16 *)(moby + 0xAA) == 0xD54) {
            moby[0x63] = 0;
            for (j = 0; D_L14_00239530[j] != 0; j++) {
                if (D_L14_00239530[j][0x63] != 0) D_L14_00239530[j][0x63] = 1;
            }
            update_ship_moby(moby, 0);
            draw_callback_add(draw_ship_glass, moby);
        }
        if (moby == 0) continue;
        class_id = *(s16 *)(moby + 0xAA);
        if (class_id == 0xFA0) {
            if (*(u8 **)(moby + 0x68) != 0) {
                moby_colour_pulse(moby, *(u8 **)(moby + 0x68) + 0xC, 0x80AAAAD2, 0x80396464, 0.0733038336f);
            }
        } else if (class_id == 0x1DEE || class_id == 0x19BC) {
            moby_colour_pulse(moby, &koros_colour_pulse_phase_a, 0x80505080, 0x80404038, 0.0383972451f);
        } else if (class_id == 0x1977) {
            moby_colour_pulse(moby, &koros_colour_pulse_phase_b, 0x8080AAAA, 0x80464646, 0.0453785658f);
        } else if (class_id == 0x1766) {
            moby_colour_pulse(moby, &koros_colour_pulse_phase_c, 0x80AAAAFF, 0x80646496, 0.132645041f);
        } else if (class_id == 0x195B || class_id == 0x1B58 || class_id == 0x195C || class_id == 0x175A) {
            draw_callback2_add(moby_joint2_glow_draw, moby);
        }
    }
    if (level_current == 0xE) {
        if (cutscene_playback_koros.scene == 0 && cutscene_playback_koros.frame < 0x5F) {
            glow_target = cutscene_find_moby_by_class(0x1C93);
            draw_callback2_add(koros_cutscene_glow_draw, glow_target);
        }
        if (cutscene_playback_koros.scene == 1) {
            *(vu0_q *)&rotation = 0;
            rotation.y = 0.20902063f;
            rotation.z = 2.05327511f;
            rotation.w = 1.0f;
            koros_cutscene_sparks_reset();
            centerpiece = cutscene_playback_koros.mobys[4];
            if (centerpiece != 0 && cutscene_playback_koros.frame >= 0x42F) {
                *(vu0_v4 *)(centerpiece + 0xF0) = rotation;
                draw_callback2_add(koros_cutscene_sparks_draw, 0);
                if (cutscene_playback_koros.frame < 0x47F) {
                    for (j = 0; j < 4; j++) {
                        if (!(cutscene_playback_koros.frame < (koros_spark_emitter_start_frames[j] * 5 + 2) / 6)) {
                            koros_cutscene_spark_add(centerpiece, koros_spark_emitter_start_frames[j], cutscene_playback_koros.frame & 1, j, koros_spark_emitter_yaws[j], koros_spark_emitter_tilts[j]);
                        }
                    }
                }
                koros_cutscene_piece_break_off(centerpiece, (s32)((f32)(cutscene_playback_koros.frame - 0x42F) / 54.0f * 14.0f));
                k = cutscene_playback_koros.frame - 0x46D;
                if ((u32)k < 0x12) {
                    if (D_L14_001DF058 < 1365.0f) {
                        D_L14_001DF058 = (f32)k * 0.25f;
                    } else {
                        D_L14_001DF058 = 1.0f;
                    }
                } else {
                    D_L14_001DF058 = 0;
                }
            }
        }
    }
}
/* localdecomp:end func_L14_0040F408 */
