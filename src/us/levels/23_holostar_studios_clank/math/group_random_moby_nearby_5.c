#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "structs/holostar_studios_clank_records.h"

/*
 * NTSC-U version of `enemy_1be3_move` in
 * src/levels/23_holostar_studios_clank/math/group_random_moby_nearby.c. Constants changed from PAL
 * to NTSC-U: 0.00502655 -> 0.00349066; 0.125664 -> 0.10472.
 */
typedef struct {
    u8 pad0[0xA8];
    s32 flags;
    u8 padAC[0x2C8 - 0xAC];
    s32 mode;
    u8 pad2CC[0x310 - 0x2CC];
    vu0_q unk_310;
    vu0_v4 unk_320;
} Vars;
#include "vu0.h"
extern void vec_scale_us(void *, void *, f32);
#include "structs/hero.h"
#include "vu0.h"
extern void enemy_1be3_move_us(void *owner, void *p, int z, float f, float g);
extern void enemy_1be3_move_us(void *, void *, int, float, float);

/* localdecomp:start func_L23_003B4E68 */
/* MATCH: needs -mvu0-use-vf0-vf2 on L23_003B3BB8.c (vec_* helpers) */
#include "vu0.h"

extern f32 enemy_1be3_retreat_speed_scale_us;
__asm__(".extern D_L23_001DE4BC, 4");
extern s32 enemy_1be3_slow_motion_us;
__asm__(".extern D_L23_001DE480, 4");
extern f32 enemy_1be3_accelerations_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L23_001DE4A0, 4");
extern f32 enemy_1be3_max_speeds_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L23_001DE488, 4");
extern f32 enemy_1be3_jump_height_us;
__asm__(".extern D_L23_001DE4D8, 4");
extern void walker_set_params(void *, f32, f32, f32, f32);
extern void walker_step_facing_point(void *, void *);
extern void walker_step_in_place_yaw(void *, f32);
extern s32 walker_turn_towards(void *, f32);
extern s32 walker_move_by(struct Enemy1be3Record *, vu0_q *);

/* Moves a walker moby for the given mode z: on a mode change it sets walker_set_params from
 * per-mode tables, then steps toward a point (modes 0 to 2) or along a hopping arc between two
 * saved positions (mode 3), using the fraction g. */
void enemy_1be3_move_us(void *owner, void *p, int z, float f, float g)
{
    struct Enemy1be3Record *m = owner;
    Vars *v = m->pvar;
    vu0_v4 d;
    vu0_q e;
    f32 t;

    if (z != v->mode) {
        if (z == 2) {
            m->anim_speed = enemy_1be3_retreat_speed_scale_us;
        }
        if (enemy_1be3_slow_motion_us != 0) {
            m->anim_speed = 0.1f;
        }
        walker_set_params(m, enemy_1be3_accelerations_us[z] * m->anim_speed, enemy_1be3_max_speeds_us[z] * m->anim_speed,
                          m->anim_speed * (DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME), m->anim_speed * (DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME));
        if (z == 3) {
            v->unk_310 = *(vu0_q *)&m->unk_10;
            v->flags = 0x514;
        } else {
            v->flags = 0;
        }
    }
    v->mode = z;
    switch (z) {
    case 0:
        walker_step_in_place_yaw(m, f);
        walker_turn_towards(m, f);
        break;
    case 1:
    case 2:
        walker_step_facing_point(m, p);
        break;
    case 3:
        t = g + g - 1.0f;
        t = (1.0f - t * t) * enemy_1be3_jump_height_us;
        vec_sub_ba(&d, &v->unk_320, &v->unk_310);
        vec_scale_us(&d, &d, g);
        vec_add_ba(&d, &d, &v->unk_310);
        d.z += t;
        vec_sub_ba(&e, &d, &m->unk_10);
        walker_move_by(m, &e);
        break;
    }
}
/* localdecomp:end func_L23_003B4E68 */
