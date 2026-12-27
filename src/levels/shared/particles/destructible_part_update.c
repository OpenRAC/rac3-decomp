#include "common.h"
#include "names/levels/data_41.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_41.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/particles/destructible_part_update.h"
#include "structs/moby.h"
#include "structs/particle.h"
#include "structs/particles_types.h"

/* localdecomp:start func_L41_0041BDD0 */

extern vu0_v4 zero_vector __attribute__((section(".sdata")));
extern PartDebrisRange destructible_part_debris_life_range[];
extern PartDebrisRange destructible_part_debris_size_range[];
extern s32 net_time[];
extern s32 mp_map_id;
__asm__(".extern D_001D5BCC_sda, 4");
extern void tie_show_nearest(struct Moby *, s32);
extern struct Moby *destructible_hit_get(struct Moby *);
extern s32 mem_equal(void *, void *, s32);
extern void destructible_spark_burst(struct Moby *);
extern void smoke_plume_emit(void *, s32, u32, f32);
extern void unit_send_timer_message(void *, s32);
extern void ambient_sound_start(s32, s32, void *, s32);
extern void vec_scale(void *, void *, f32);
extern void moby_bangle_sphere(void *, s32, void *);
extern void debris_and_smoke_burst(void *, s32, f32, f32, f32);
extern void moby_burst_debris(void *, void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern void tie_hide_nearest(void *, s32);
extern void moby_remove(void *);

/*
 * Update of one destructible machine part: state 0 sets it up (state 1, hidden flags, health at
 * pVar +0x4) and hooks its light. While alive it reads the hits it takes (destructible_hit_get):
 * damage taken off the health, a spark burst for big hits and puffs, and at 0 health
 * `unit_send_timer_message` destroys it. Once the timer in pVar +0x0 is due it plays the level's
 * break sound (0x11 to 0x13 by level), puffs smoke at three of its points, throws debris
 * (`moby_burst_debris`), clears its light and removes itself.
 * @param moby the machine part.
 */
void destructible_part_update(struct Moby *moby) {
    DestructiblePartVars *vars = moby->pvar;
    struct Moby *hit;
    s32 flag;
    s32 id;
    PartDebrisRange a;
    PartDebrisRange b;
    vu0_v4 pts[2];
    vu0_v4 point;

    if (moby->state == 0) {
        vars->unk_00 = -1;
        moby->state = 1;
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->mode_flags |= 0x4041;
        vars->timer = 0;
        tie_show_nearest(moby, vars->unk_0C);
    }
    if (vars->unk_00 == -1) {
        flag = 0;
        hit = destructible_hit_get(moby);
        if (vars->timer > 0) {
            vars->timer--;
        }
        if (hit != 0 && vars->timer == 0) {
            vars->timer = 0x19;
            vars->unk_04 = vars->unk_04 - hit->scale;
            if (mem_equal(&zero_vector, hit, 0x10) == 0) {
                if (hit->scale >= 8.0f) {
                    destructible_spark_burst(moby);
                }
                smoke_plume_emit(hit, 0x14, 0x80555E6A, 1.0f);
            }
            if (vars->unk_04 <= 0.0f) {
                vars->unk_04 = 0.0f;
                flag = 1;
            }
        }
        moby->hit = 0xFF;
        if (flag) {
            unit_send_timer_message(moby, 0xFA);
        }
    }
    if (vars->unk_00 >= 0 && vars->unk_00 < net_time[0]) {
        a = destructible_part_debris_life_range[0];
        b = destructible_part_debris_size_range[0];
        id = -1;
        switch (mp_map_id) {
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
            ambient_sound_start(id, 0, moby, 0);
        }
        vec_scale(&pts[0], moby->matrix, -3.0f);
        vec_scale(&pts[1], moby->matrix, -6.0f);
        moby_bangle_sphere(moby, 0, &point);
        debris_and_smoke_burst(&point, 5, 1.0f, 4.0f, 12.0f);
        smoke_plume_emit(&point, 0x14, 0x80555E6A, 1.5f);
        moby_bangle_sphere(moby, 1, &point);
        debris_and_smoke_burst(&point, 5, 1.0f, 8.0f, 12.0f);
        smoke_plume_emit(&point, 0x14, 0x80555E6A, 1.5f);
        moby_bangle_sphere(moby, 2, &point);
        debris_and_smoke_burst(&point, 5, 1.0f, 4.0f, 12.0f);
        smoke_plume_emit(&point, 0x14, 0x80555E6A, 1.5f);
        moby_burst_debris(moby, pts, &b, &a, 0xFFFF, -1, -1, 1, 0xFFFF, 0xFF, 0);
        tie_hide_nearest(moby, vars->unk_0C);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L41_0041BDD0 */
