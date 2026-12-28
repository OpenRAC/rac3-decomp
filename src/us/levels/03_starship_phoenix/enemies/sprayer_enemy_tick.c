#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/enemies_types.h"

/*
 * NTSC-U version of `sprayer_enemy_tick` in
 * src/levels/03_starship_phoenix/enemies/sprayer_enemy_update.c. Constants changed from PAL to
 * NTSC-U: 0.0432 -> 0.03; 0.432 -> 0.3.
 */
/* localdecomp:start func_L03_0039D118 */
void draw_callback2_add(void *, void *);
void enemy_take_hit_us(void *, void *, s32, s32, s32);
void challenge_enemy_death_burst(void *, s32, s32);
void challenge_enemy_kill(void *);
void moby_play_sound_us(s32, s32, void *);
void challenge_enemy_think(void *);
void moby_point_position_us(void *, s32, void *);
void moby_joint_matrix_us(void *, s32, void *);
void copy_matrix_rows3_us(void *, void *);
void vec_set_length_us(void *, void *, f32);
void func_003C7C38(void *);
f32 vec3_scale_in_place_us(f32, f32);
f32 angle_sub_us(f32, f32);
void joint_layer_drive(void *, void *, s32, f32, f32);
f32 vec_distance_squared(void *, void *);
void moby_ground_probe(void *);
void sprayer_enemy_draw_ring_us(void *);
extern u8 game_camera_position_us[];

/* Per-frame update of a character with a data block: eases an animation counter, drives its joint
 * layers, handles death (health <= 0) and idle skips, aims a child moby's matrix, turns toward a
 * target (clamped to 60 deg), and fires a nearby check. */
void sprayer_enemy_tick_us(struct Moby *s) {
    SprayerTickVars *p;
    char buf[0x40];
    f32 one;
    f32 a;
    p = s->pvar;
    if (s->state == 1) return;
    if (p->walker.ground_material == 1) {
        draw_callback2_add(sprayer_enemy_draw_ring_us, s);
        if (p->timer < 15) p->timer++;
    } else if (p->timer != 0) {
        draw_callback2_add(sprayer_enemy_draw_ring_us, s);
        p->timer--;
    }
    enemy_take_hit_us(s, &p->reaction.pulse.timer, 0, 0, 0);
    if (p->damage.health <= 0.0f) {
        challenge_enemy_death_burst(s, 15, 2);
        challenge_enemy_kill(s);
        moby_play_sound_us(6, 0, s);
        return;
    }
    if (p->damage.swallowed != 0 || p->damage.sucked_in != 0 || p->damage.life_state == 2) {
        challenge_enemy_kill(s);
        return;
    }
    challenge_enemy_think(s);
    if (p->unk_300 != 0) {
        one = 1.0f;
        moby_point_position_us(s, 0, p->unk_300 + 0x10);
        moby_joint_matrix_us(s, 0, buf);
        copy_matrix_rows3_us(p->unk_300 + 0xC0, buf);
        vec_set_length_us(p->unk_300 + 0xC0, p->unk_300 + 0xC0, one);
        vec_set_length_us(p->unk_300 + 0xD0, p->unk_300 + 0xD0, one);
        vec_set_length_us(p->unk_300 + 0xE0, p->unk_300 + 0xE0, one);
        func_003C7C38(p->unk_300);
    }
    if (s->state >= 6) {
        a = angle_sub_us(vec3_scale_in_place_us(p->target_info.position.x - s->position.x, p->target_info.position.y - s->position.y), s->rotation.z);
        p->aim_angle = a;
        if (a > DEG_TO_RAD(60.0f)) p->aim_angle = DEG_TO_RAD(60.0f); else if (a < -DEG_TO_RAD(60.0f)) p->aim_angle = -DEG_TO_RAD(60.0f);
    }
    joint_layer_drive(s, p->layer, 1, 0.0299999993f, 0.300000012f);
    if (s->in_view != 0) {
        if (vec_distance_squared(game_camera_position_us, &s->position.x) < 576.0f) {
            moby_ground_probe(s);
            s->shadow_range = 22;
        }
    }
}
/* localdecomp:end func_L03_0039D118 */
