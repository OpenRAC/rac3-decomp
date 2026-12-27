#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_14.h"
#include "names/us/levels/shared.h"
#include "structs/koros_records.h"

#include "vu0.h"

extern int D_L14_001EEC50_0040BBC0[];
extern u8 D_L14_001EF150_0040BBC0[];

/* localdecomp:start func_L14_0040BBC0 */
typedef struct {
    u8 pad[0x34];
    s32 unk_34;
} KorosSceneFrameView;
extern KorosSceneFrameView D_L14_001E6480_0040BBC0;
extern vu0_v4 D_L14_001D66B0_0040BBC0 __attribute__((section(".sdata")));
extern vu0_v4 D_L14_001E20E0_0040BBC0;
__asm__(".extern D_L14_001D6BC0_0040BBC0, 4");
__asm__(".extern D_L14_001D6BC4_0040BBC0, 4");
__asm__(".extern D_L14_001D6BC8_0040BBC0, 4");
__asm__(".extern D_L14_001D6BD0_0040BBC0, 4");
__asm__(".extern D_L14_001D6C18_0040BBC0, 4");
extern s32 D_L14_001D6BC0_0040BBC0;
extern s32 D_L14_001D6BC4_0040BBC0;
extern s32 D_L14_001D6BC8_0040BBC0;
extern f32 D_L14_001D6BD0_0040BBC0;
extern s32 D_L14_001D6C18_0040BBC0;
extern void mat4_from_mat3_us(void *, void *);
extern void matrix4_scale(void *, void *, f32);
extern void fx_ring_fan_us(void *, s32, s32, s32, s32, f32);
extern void fx_beam(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* Draws two sets of effects: up to 40 fading ring fans from a pool that grow each frame, and up to
 * 14 beams from a second pool while a level counter is below 0x547. */
void koros_cutscene_sparks_draw_us(void) {
    vu0_v4 m[4];
    vu0_v4 a;
    vu0_v4 b;
    struct KorosCutsceneSparksSpark *p;
    struct KorosCutsceneSparksStreak *q;
    u8 *end;
    s32 i;
    s32 c;
    f32 t;
    p = (struct KorosCutsceneSparksSpark *)D_L14_001EEC50_0040BBC0;
    for (i = 39; i >= 0; i--) {
        if (p->timer >= 0) {
            mat4_from_mat3_us(m, &D_L14_001E20E0_0040BBC0);
            m[3] = D_L14_001D66B0_0040BBC0;
            matrix4_scale(m, m, p->scale);
            c = D_L14_001D6BC4_0040BBC0;
            t = (f32)(p)->timer / (f32)D_L14_001D6BC8_0040BBC0;
            m[3] = *(vu0_v4 *)p;
            fx_ring_fan_us(m, D_L14_001D6BC0_0040BBC0, ((s32)(t * 0.6f * (f32)c) << 24) | (c << 16) | (c << 8) | c, 10, 1, 0.0f);
            p->scale += t * D_L14_001D6BD0_0040BBC0;
            p->timer -= 1;
        }
        p = (struct KorosCutsceneSparksSpark *)((u8 *)p + 0x20);
    }
    if (D_L14_001E6480_0040BBC0.unk_34 < 0x547) {
        for (i = 0; i < 14; i++) {
            q = D_L14_001EF150_0040BBC0 + i * 0x30;
            if (q->unk_24 >= 0) {
                a = q->unk_00;
                b = q->unk_10;
                fx_beam(&a, &b, 0x16, 1, D_L14_001D6C18_0040BBC0, D_L14_001D6C18_0040BBC0, 0, 0, q->unk_20, 2.0f, 0.0f);
                q->unk_20 += 0.008f;
            }
        }
    }
}
/* localdecomp:end func_L14_0040BBC0 */
