#include "common.h"
#include "names/us/levels/level_41.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L41_0041BDD0 (src/levels/shared/L41_0041B308.c): 25 -> 30 */
/* localdecomp:start func_L41_0041B4D0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0041BDD0;
typedef struct { u8 b[8]; } PartDebrisRange;
typedef struct { s32 f0; f32 f4; s32 f8; s32 fC; } DestructiblePartVars;
typedef struct {
    u8 p0[0x20]; u8 b20;
    u8 p21[0x2C - 0x21]; f32 f2C;
    u8 b30; u8 p31; s16 h32; u16 h34;
    u8 p36[0x68 - 0x36]; DestructiblePartVars *vars;
    u8 p6C[0xA8 - 0x6C]; u8 bA8;
    u8 pA9[0xC0 - 0xA9]; u8 fC0[0x10];
} DestructiblePartMoby;

extern V4_0041BDD0 zero_vector_l41_us __attribute__((section(".sdata")));
extern PartDebrisRange destructible_part_debris_life_range_us[];
extern PartDebrisRange destructible_part_debris_size_range_us[];
extern s32 net_time_us[];
extern s32 D_001D5BCC_sda_0041B4D0;
__asm__(".extern D_001D5BCC_sda_0041B4D0, 4");
extern void tie_show_nearest(DestructiblePartMoby *, s32);
extern DestructiblePartMoby *destructible_hit_get(DestructiblePartMoby *);
extern s32 mem_equal(void *, void *, s32);
extern void destructible_spark_burst(DestructiblePartMoby *);
extern void smoke_plume_emit(void *, s32, u32, f32);
extern void unit_send_timer_message(void *, s32);
extern void ambient_sound_start(s32, s32, void *, s32);
extern void func_003886E8(void *, void *, f32);
extern void moby_bangle_sphere(void *, s32, void *);
extern void debris_and_smoke_burst(void *, s32, f32, f32, f32);
extern void moby_burst_debris(void *, void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern void tie_hide_nearest(void *, s32);
extern void func_003BD360(void *);

/* Steps a destructible moby: sets it up in state 0, lowers its health when hit (with a 30 tick
 * delay) until it reaches 0 and then calls `unit_send_timer_message`, and sets up the effect points by the
 * current game mode. */
void destructible_part_update(DestructiblePartMoby *m) {
    DestructiblePartVars *v = m->vars;
    DestructiblePartMoby *t;
    s32 flag;
    s32 id;
    PartDebrisRange a;
    PartDebrisRange b;
    V4_0041BDD0 pts[2];
    V4_0041BDD0 w;

    if (m->b20 == 0) {
        v->f0 = -1;
        m->b20 = 1;
        m->b30 = 0xFF;
        m->h32 = 0xFF;
        m->h34 |= 0x4041;
        v->f8 = 0;
        tie_show_nearest(m, v->fC);
    }
    if (v->f0 == -1) {
        flag = 0;
        t = destructible_hit_get(m);
        if (v->f8 > 0) {
            v->f8--;
        }
        if (t != 0 && v->f8 == 0) {
            v->f8 = 0x1E;
            v->f4 = v->f4 - t->f2C;
            if (mem_equal(&zero_vector_l41_us, t, 0x10) == 0) {
                if (t->f2C >= 8.0f) {
                    destructible_spark_burst(m);
                }
                smoke_plume_emit(t, 0x14, 0x80555E6A, 1.0f);
            }
            if (v->f4 <= 0.0f) {
                v->f4 = 0.0f;
                flag = 1;
            }
        }
        m->bA8 = 0xFF;
        if (flag) {
            unit_send_timer_message(m, 0xFA);
        }
    }
    if (v->f0 >= 0 && v->f0 < net_time_us[0]) {
        a = destructible_part_debris_life_range_us[0];
        b = destructible_part_debris_size_range_us[0];
        id = -1;
        switch (D_001D5BCC_sda_0041B4D0) {
        case 0x29:
        case 0x33:
            id = 0x13;
            break;
        case 0x2A:
        case 0x34:
            id = 0x12;
            break;
        case 0x2D:
        case 0x37:
            id = 0x11;
            break;
        }
        if (id != -1) {
            ambient_sound_start(id, 0, m, 0);
        }
        func_003886E8(&pts[0], m->fC0, -3.0f);
        func_003886E8(&pts[1], m->fC0, -6.0f);
        moby_bangle_sphere(m, 0, &w);
        debris_and_smoke_burst(&w, 5, 1.0f, 4.0f, 12.0f);
        smoke_plume_emit(&w, 0x14, 0x80555E6A, 1.5f);
        moby_bangle_sphere(m, 1, &w);
        debris_and_smoke_burst(&w, 5, 1.0f, 8.0f, 12.0f);
        smoke_plume_emit(&w, 0x14, 0x80555E6A, 1.5f);
        moby_bangle_sphere(m, 2, &w);
        debris_and_smoke_burst(&w, 5, 1.0f, 4.0f, 12.0f);
        smoke_plume_emit(&w, 0x14, 0x80555E6A, 1.5f);
        moby_burst_debris(m, pts, &b, &a, 0xFFFF, -1, -1, 1, 0xFFFF, 0xFF, 0);
        tie_hide_nearest(m, v->fC);
        func_003BD360(m);
    }
}
/* localdecomp:end func_L41_0041B4D0 */
