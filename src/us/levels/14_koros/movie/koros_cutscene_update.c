#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_14.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

/* localdecomp:start func_L14_0040C510 */
#include "vu0.h"

typedef struct {
    u8 unk_00[0x30];
    s32 unk_30;
    s32 unk_34;
    u8 unk_38[0xC];
    s16 count;
    u8 unk_46[0x15A];
    u8 *mobys[5];
} KorosCutscenePlayback;

extern KorosCutscenePlayback D_L14_001E6480_0040C510;
extern u8 *D_L14_00239530_0040C510[];
extern f32 D_L14_001D6A90_0040C510;
__asm__(".extern D_L14_001D6A90_0040C510, 4");
extern f32 D_L14_001D6A94_0040C510;
extern f32 D_L14_001D6A98_0040C510;
extern s32 D_L14_001D6B88_0040C510[] __attribute__((section(".sdata")));
extern f32 D_L14_001D6B98_0040C510[] __attribute__((section(".sdata")));
extern f32 D_L14_001D6BA8_0040C510[] __attribute__((section(".sdata")));
__asm__(".extern D_L14_001D6B88_0040C510, 8");
__asm__(".extern D_L14_001D6B98_0040C510, 8");
__asm__(".extern D_L14_001D6BA8_0040C510, 8");
extern f32 D_L14_001DF058_0040C510;
extern s32 level_current_us;

extern void cutscene_joint_scale_by_class(void);
extern void update_ship_moby_us(void *, s32);
extern void draw_callback_add(void *, void *);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);
extern void draw_callback2_add(void *, void *);
extern u8 *cutscene_find_moby_by_class(s32);
extern void koros_cutscene_sparks_reset(void);
extern void koros_cutscene_spark_add_us(u8 *, s32, s32, s32, f32, f32);
extern void koros_cutscene_piece_break_off(u8 *, s32);
extern void func_003A26D0(void *);
extern void moby_joint2_glow_draw(void *);
extern void koros_cutscene_glow_draw(void *);
extern void koros_cutscene_sparks_draw_us(void *);

/* from the NTSC-U draft of `koros_cutscene_update_us` */
void koros_cutscene_update_us(void) {
    s32 i;
    struct Moby *m;
    s32 j;
    s16 t;
    struct Moby *obj;
    u8 *e;
    s32 k;
    vu0_v4 v;

    cutscene_joint_scale_by_class();
    for (i = 0; i < D_L14_001E6480_0040C510.count; i++) {
        m = D_L14_001E6480_0040C510.mobys[i];
        if (m != 0 && m->oclass == 0xE29) m->mode_flags |= 0x800;
        if (m->oclass == 0xD54) {
            m->metal_dist = 0;
            for (j = 0; D_L14_00239530_0040C510[j] != 0; j++) {
                if (D_L14_00239530_0040C510[j][0x63] != 0) D_L14_00239530_0040C510[j][0x63] = 1;
            }
            update_ship_moby_us(m, 0);
            draw_callback_add(func_003A26D0, m);
        }
        if (m == 0) continue;
        t = m->oclass;
        if (t == 0xFA0) {
            if (m->pvar != 0) {
                moby_colour_pulse(m, (u8 *)m->pvar + 0xC, 0x80AAAAD2, 0x80396464, DEG_TO_RAD(210.0f) * NTSC_FRAME_TIME);
            }
        } else if (t == 0x1DEE || t == 0x19BC) {
            moby_colour_pulse(m, &D_L14_001D6A90_0040C510, 0x80505080, 0x80404038, DEG_TO_RAD(110.0f) * NTSC_FRAME_TIME);
        } else if (t == 0x1977) {
            moby_colour_pulse(m, &D_L14_001D6A94_0040C510, 0x8080AAAA, 0x80464646, DEG_TO_RAD(130.0f) * NTSC_FRAME_TIME);
        } else if (t == 0x1766) {
            moby_colour_pulse(m, &D_L14_001D6A98_0040C510, 0x80AAAAFF, 0x80646496, DEG_TO_RAD(380.0f) * NTSC_FRAME_TIME);
        } else if (t == 0x195B || t == 0x1B58 || t == 0x195C || t == 0x175A) {
            draw_callback2_add(moby_joint2_glow_draw, m);
        }
    }
    if (level_current_us == 0xE) {
        if (D_L14_001E6480_0040C510.unk_30 == 0 && D_L14_001E6480_0040C510.unk_34 < 0x72) {
            e = cutscene_find_moby_by_class(0x1C93);
            draw_callback2_add(koros_cutscene_glow_draw, e);
        }
        if (D_L14_001E6480_0040C510.unk_30 == 1) {
            *(vu0_q *)&v = 0;
            v.y = DEG_TO_RAD(11.976f);
            v.z = DEG_TO_RAD(117.644f);
            v.w = 1.0f;
            koros_cutscene_sparks_reset();
            obj = D_L14_001E6480_0040C510.mobys[4];
            if (obj != 0 && D_L14_001E6480_0040C510.unk_34 >= 0x505) {
                obj->rotation = v;
                draw_callback2_add(koros_cutscene_sparks_draw_us, 0);
                if (D_L14_001E6480_0040C510.unk_34 < 0x565) {
                    for (j = 0; j < 4; j++) {
                        if (!(D_L14_001E6480_0040C510.unk_34 < D_L14_001D6B88_0040C510[j])) {
                            koros_cutscene_spark_add_us(obj, D_L14_001D6B88_0040C510[j], D_L14_001E6480_0040C510.unk_34 & 1, j, D_L14_001D6B98_0040C510[j], D_L14_001D6BA8_0040C510[j]);
                        }
                    }
                }
                koros_cutscene_piece_break_off(obj, (s32)((f32)(D_L14_001E6480_0040C510.unk_34 - 0x505) / 65.0f * 14.0f));
                k = D_L14_001E6480_0040C510.unk_34 - 0x550;
                if ((u32)k < 0x15) {
                    if (D_L14_001DF058_0040C510 < 1365.0f) {
                        D_L14_001DF058_0040C510 = (f32)k / 5.0f;
                    } else {
                        D_L14_001DF058_0040C510 = 1.0f;
                    }
                } else {
                    D_L14_001DF058_0040C510 = 0;
                }
            }
        }
    }
}
/* localdecomp:end func_L14_0040C510 */
