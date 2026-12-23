#include "common.h"
#include "names/levels/data_41.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_41.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/particles/destructible_part_update.h"

/* localdecomp:start func_L41_0041BDD0 */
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

extern V4_0041BDD0 zero_vector __attribute__((section(".sdata")));
extern PartDebrisRange destructible_part_debris_life_range[];
extern PartDebrisRange destructible_part_debris_size_range[];
extern s32 net_time[];
extern s32 mp_map_id;
__asm__(".extern D_001D5BCC_sda, 4");
extern void tie_show_nearest(DestructiblePartMoby *, s32);
extern DestructiblePartMoby *destructible_hit_get(DestructiblePartMoby *);
extern s32 mem_equal(void *, void *, s32);
extern void destructible_spark_burst(DestructiblePartMoby *);
extern void smoke_plume_emit(void *, s32, u32, f32);
extern void unit_send_timer_message(void *, s32);
extern void ambient_sound_start(s32, s32, void *, s32);
extern void vec_scale(void *, void *, f32);
extern void moby_bangle_sphere(void *, s32, void *);
extern void debris_and_smoke_burst(void *, s32, f32, f32, f32);
extern void moby_burst_debris(void *, void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern void tie_hide_nearest(void *, s32);
extern void moby_remove(void *);

/* destructible_part_update: update of one destructible machine part: state 0 sets it up (state 1, hidden flags, health at pVar +0x4) and hooks its light. While alive it reads the hits it takes (destructible_hit_get): damage taken off the health, a spark burst for big hits and puffs, and at 0 health `unit_send_timer_message` destroys it.
 * Once the timer in pVar +0x0 is due it plays the level's break sound (0x11 to 0x13 by level), puffs smoke at three of its points, throws debris (`moby_burst_debris`), clears its light and removes itself.
 * @param moby the machine part */
void destructible_part_update(DestructiblePartMoby *moby) {
    DestructiblePartVars *vars = moby->vars;
    DestructiblePartMoby *hit;
    s32 flag;
    s32 id;
    PartDebrisRange a;
    PartDebrisRange b;
    V4_0041BDD0 pts[2];
    V4_0041BDD0 point;

    if (moby->b20 == 0) {
        vars->f0 = -1;
        moby->b20 = 1;
        moby->b30 = 0xFF;
        moby->h32 = 0xFF;
        moby->h34 |= 0x4041;
        vars->f8 = 0;
        tie_show_nearest(moby, vars->fC);
    }
    if (vars->f0 == -1) {
        flag = 0;
        hit = destructible_hit_get(moby);
        if (vars->f8 > 0) {
            vars->f8--;
        }
        if (hit != 0 && vars->f8 == 0) {
            vars->f8 = 0x19;
            vars->f4 = vars->f4 - hit->f2C;
            if (mem_equal(&zero_vector, hit, 0x10) == 0) {
                if (hit->f2C >= 8.0f) {
                    destructible_spark_burst(moby);
                }
                smoke_plume_emit(hit, 0x14, 0x80555E6A, 1.0f);
            }
            if (vars->f4 <= 0.0f) {
                vars->f4 = 0.0f;
                flag = 1;
            }
        }
        moby->bA8 = 0xFF;
        if (flag) {
            unit_send_timer_message(moby, 0xFA);
        }
    }
    if (vars->f0 >= 0 && vars->f0 < net_time[0]) {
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
        vec_scale(&pts[0], moby->fC0, -3.0f);
        vec_scale(&pts[1], moby->fC0, -6.0f);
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
        tie_hide_nearest(moby, vars->fC);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L41_0041BDD0 */
