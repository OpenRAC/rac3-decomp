#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_22.h"
#include "names/us/levels/shared.h"
#include "pvars/mylon.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"

#include "vu0.h"

/* localdecomp:start func_L22_003BB6E8 */
__asm__(".extern D_L22_001DE704, 4");
__asm__(".extern D_L22_001DE708, 4");
__asm__(".extern D_L22_001DE70C, 4");
__asm__(".extern D_L22_001DE710, 4");
__asm__(".extern D_L22_001DE714, 4");
extern f32 mylon_turret_shot_speed_us;
extern s32 mylon_turret_shot_damage_us;
extern f32 mylon_turret_shot_turn_rate_us;
extern s32 mylon_turret_shot_color_us;
extern f32 mylon_turret_shot_scale_us;
extern s32 hero_moby[];
extern u8 hero_position_us[];
extern struct Hero hero_us;
__asm__(".extern D_001D545C, 16");
extern s32 level_current_us;
extern s32 point_in_cuboid_us(void *, s32, s32);
extern void draw_callback2_add(void *, void *);
extern void mylon_turret_red_flash_draw_us(u8 *);
extern void mylon_turret_init(void *);
extern s32 moby_state_entered(void *);
extern void moby_anim_cut_us(void *, s32, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern f32 fast_atan2_us(f32, f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern s32 timer_tick_us(void *);
extern void moby_joint_matrix_us(void *, s32, void *);
extern void vec_set_length_us(void *, void *, f32);
extern u8 *homing_projectile_spawn_us(void *, void *, void *, s32, s32, s32, f32, f32);
typedef struct {
    /* 0x000 */ u8 pad[0x134];
    /* 0x134 */ s32 unk_134;
} MylonTurretVars;

/* Steps a five-state moby on Mylon: tracks the hero with a joint-driven turn, waits on animations,
 * and in state 4 spawns a projectile from a joint along its direction; also registers a draw
 * callback while active. */
void mylon_turret_update_us(struct Moby *a0) {
    struct MylonTurretVars *st = a0->pvar;
    vu0_v4 m[4];
    vu0_v4 p2, p1, d;
    struct HeroPositionRecord *hero;
    if (st->cuboid_index != -1 && st->unk_130 == 0) {
        hero = hero_position_us;
        if (point_in_cuboid_us(hero, st->cuboid_index, 0) != 0 && hero->unk_2564 != 3) {
            st->count = 0;
            st->unk_178 = 1;
            st->unk_130 = 1;
        }
    }
    if (st->unk_130 != 0 && st->cuboid_index != -1) {
        if (point_in_cuboid_us(hero_position_us, st->cuboid_index, 0) == 0) {
            st->unk_130 = 0;
            st->unk_13C = 0;
        }
    }
    if (st->unk_130 != 0 || st->count != 0) {
        if (st->unk_130 == 0 && st->unk_178 != -1) st->unk_178 = -1;
        draw_callback2_add(mylon_turret_red_flash_draw_us, a0);
    }
    switch (a0->state) {
    case 0:
        mylon_turret_init(a0);
        moby_set_state(a0, 1, -1);
        break;
    case 1:
        if (moby_state_entered(a0) != 0) moby_anim_cut_us(a0, 0, 0);
        if (st->unk_130 != 0) moby_set_state(a0, 2, -1);
        break;
    case 2:
        if (moby_state_entered(a0) != 0 && a0->cur_seq != 1) moby_anim_blend_us(a0, 1, 0, 6);
        if (st->unk_130 == 0) moby_set_state(a0, 5, -1);
        if (a0->anim_flags & 2) {
            moby_anim_cut_us(a0, 2, 0);
            moby_set_state(a0, 3, -1);
        }
        break;
    case 3:
        if (moby_state_entered(a0) != 0) {
            st->fire_delay = 0x84;
            if (level_current_us == 0x16 && st->unk_13C != 0) st->fire_delay = 0x3c;
            moby_anim_cut_us(a0, 2, 0);
        }
        if (st->unk_130 == 0) moby_set_state(a0, 5, -1);
        {
        struct Hero *h = &hero_us;
        st->layer.target.z = fast_atan2_us(h->pos.x - a0->position.x, h->pos.y - a0->position.y) - (a0->rotation.z - 1.5707964f);
        }
        joint_layer_drive(a0, &st->layer, 0, 0.03f, 0.3f);
        if (timer_tick_us(&st->fire_delay) != 0) moby_set_state(a0, 4, -1);
        break;
    case 4:
        if (moby_state_entered(a0) != 0) {
            st->unk_13C = 1;
            if (a0->cur_seq != 3) moby_anim_blend_us(a0, 3, 0, 6);
            moby_joint_matrix_us(a0, 1, m);
            vec_set_length_us(&p1, &m[1], -2.0f);
            vec_add_ba(&p1, &p1, &m[3]);
            vec_set_length_us(&p2, &m[1], -120.0f);
            vec_add_ba(&p2, &p2, &m[3]);
            vec_sub_ab(&d, &p2, &m[3]);
            vec_set_length_us(&d, &d, mylon_turret_shot_speed_us);
            homing_projectile_spawn_us(a0, &m[3], &d, mylon_turret_shot_damage_us, mylon_turret_shot_color_us, hero_moby[0], mylon_turret_shot_scale_us, mylon_turret_shot_turn_rate_us);
        }
        if (a0->anim_flags & 2) moby_set_state(a0, 3, -1);
        break;
    case 5:
        if (moby_state_entered(a0) != 0 && a0->cur_seq != 4) moby_anim_blend_us(a0, 4, 0, 6);
        if (st->unk_130 != 0) moby_set_state(a0, 2, -1);
        if (a0->anim_flags & 2) moby_set_state(a0, 1, -1);
        break;
    }
}
/* localdecomp:end func_L22_003BB6E8 */
