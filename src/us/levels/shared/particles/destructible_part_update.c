#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_41.h"
#include "names/us/levels/shared.h"
#include "structs/particle.h"
#include "structs/particles_types.h"
#include "structs/moby.h"

/* NTSC-U version of `destructible_part_update`. Constants changed from PAL to NTSC-U: 25 -> 30. */
/* localdecomp:start func_L41_0041B4D0 */

extern vu0_v4 zero_vector_l41_us __attribute__((section(".sdata")));
extern PartDebrisRange destructible_part_debris_life_range_us[];
extern PartDebrisRange destructible_part_debris_size_range_us[];
extern s32 net_time_us[];
extern s32 D_001D5BCC_sda_0041B4D0;
__asm__(".extern D_001D5BCC_sda_0041B4D0, 4");
extern void tie_show_nearest(struct Moby *, s32);
extern struct Moby *destructible_hit_get(struct Moby *);
extern s32 mem_equal(void *, void *, s32);
extern void destructible_spark_burst(struct Moby *);
extern void smoke_plume_emit_us(void *, s32, u32, f32);
extern void unit_send_timer_message_us(void *, s32);
extern void ambient_sound_start(s32, s32, void *, s32);
extern void vec_scale_us(void *, void *, f32);
extern void moby_bangle_sphere(void *, s32, void *);
extern void debris_and_smoke_burst(void *, s32, f32, f32, f32);
extern void moby_burst_debris_us(void *, void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern void tie_hide_nearest(void *, s32);
extern void moby_remove_us(void *);

/* Steps a destructible moby: sets it up in state 0, lowers its health when hit (with a 30 tick
 * delay) until it reaches 0 and then calls `unit_send_timer_message_us`, and sets up the effect points by the
 * current game mode. */
void destructible_part_update_us(struct Moby *m) {
    DestructiblePartVars *v = m->pvar;
    struct Moby *t;
    s32 flag;
    s32 id;
    PartDebrisRange a;
    PartDebrisRange b;
    vu0_v4 pts[2];
    vu0_v4 w;

    if (m->state == 0) {
        v->unk_00 = -1;
        m->state = 1;
        m->update_dist = 0xFF;
        m->draw_dist = 0xFF;
        m->mode_flags |= 0x4041;
        v->timer = 0;
        tie_show_nearest(m, v->unk_0C);
    }
    if (v->unk_00 == -1) {
        flag = 0;
        t = destructible_hit_get(m);
        if (v->timer > 0) {
            v->timer--;
        }
        if (t != 0 && v->timer == 0) {
            v->timer = 0x1E;
            v->unk_04 = v->unk_04 - t->scale;
            if (mem_equal(&zero_vector_l41_us, t, 0x10) == 0) {
                if (t->scale >= 8.0f) {
                    destructible_spark_burst(m);
                }
                smoke_plume_emit_us(t, 0x14, 0x80555E6A, 1.0f);
            }
            if (v->unk_04 <= 0.0f) {
                v->unk_04 = 0.0f;
                flag = 1;
            }
        }
        m->hit = 0xFF;
        if (flag) {
            unit_send_timer_message_us(m, 0xFA);
        }
    }
    if (v->unk_00 >= 0 && v->unk_00 < net_time_us[0]) {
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
        vec_scale_us(&pts[0], m->matrix, -3.0f);
        vec_scale_us(&pts[1], m->matrix, -6.0f);
        moby_bangle_sphere(m, 0, &w);
        debris_and_smoke_burst(&w, 5, 1.0f, 4.0f, 12.0f);
        smoke_plume_emit_us(&w, 0x14, 0x80555E6A, 1.5f);
        moby_bangle_sphere(m, 1, &w);
        debris_and_smoke_burst(&w, 5, 1.0f, 8.0f, 12.0f);
        smoke_plume_emit_us(&w, 0x14, 0x80555E6A, 1.5f);
        moby_bangle_sphere(m, 2, &w);
        debris_and_smoke_burst(&w, 5, 1.0f, 4.0f, 12.0f);
        smoke_plume_emit_us(&w, 0x14, 0x80555E6A, 1.5f);
        moby_burst_debris_us(m, pts, &b, &a, 0xFFFF, -1, -1, 1, 0xFFFF, 0xFF, 0);
        tie_hide_nearest(m, v->unk_0C);
        moby_remove_us(m);
    }
}
/* localdecomp:end func_L41_0041B4D0 */
