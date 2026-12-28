#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/annihilation_nation_records.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003A8C18 */
#include "vu0.h"

extern u8 D_L07_001D66B0_003A8C18[8];
__asm__(".extern D_L07_001D66B0_003A8C18, 16");
extern u8 D_L07_001E1EC0_003A8C18[];
extern s32 func_L01_0032FE90_003A8C18(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void crate_debris_spawn_us(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void enemy_group_kill(void *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern s32 enemy_take_hit_us(void *, void *, s32, s32, s32);
extern void arena_record_damage(s32, f32, f32);
extern void arena_group_attack_order_release(void *);
extern void damage_queue_add(void *, void *, s32, void *, void *, f32);
extern void arena_enemy_targeting_update(void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_sub_us(f32, f32);
extern f32 angle_wrap_us(f32);
extern void joint_layer_drive(void *, void *, s32, f32, f32);
extern void moby_point_position_us(void *, s32, void *);
extern f32 vec_distance_xy_us(void *, void *);
extern void joint_layer_scale_by_flag(void *, s32, void *, f32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void ball_damage_pushed(void *, f32, void *, s32, f32, f32, s32, s32, s32);

/* Per-frame upkeep of the beam enemy: explodes it when its health is gone, reports damage to the
   controller, turns the torso towards the target, rolls the lower joint, turns the head to watch
   its look target and applies contact damage. */
void arena_beam_enemy_common_us(struct Moby *obj) {
    f32 v90[4] __attribute__((aligned(16)));
    struct ArenaBeamEnemyVars *p;
    struct Moby *t;
    f32 f;
    f32 g;
    f32 yaw;
    f32 pos_d;

    p = obj->pvar;
    if (obj->state == 1) {
        return;
    }
    f = p->damage.health;
    if (f <= 0.0f) {
        *(vu0_q *)v90 = *(vu0_q *)&obj->position;
        v90[2] = v90[2] + p->damage.aim_height;
        func_L01_0032FE90_003A8C18(v90, 0, 10, 5, 4, 10, 15, 0, 0.5f, 0.0f, 0.0f, 2.0f, 0, 0, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        crate_debris_spawn_us(obj, 0x3FF, D_L07_001D66B0_003A8C18, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        enemy_group_kill(obj);
        moby_play_sound_us(8, 0, obj);
        return;
    }
    if (enemy_take_hit_us(obj, &p->reaction, 0, 0, 0) != 0) {
        arena_record_damage((s32)p->controller, f, p->damage.health);
        p->walker_flags = p->walker_flags & ~0x10;
        arena_group_attack_order_release(obj);
    }
    if (p->ground_material == 1) {
        qzero(v90);
        damage_queue_add(obj, obj, 0x10000, v90, v90, (f32)p->damage.max_health);
    } else if (p->damage.swallowed != 0 || p->damage.sucked_in != 0 || p->damage.life_state == 2) {
        enemy_group_kill(obj);
        return;
    }
    arena_enemy_targeting_update(obj);
    if ((p->walker_flags & 0x10) != 0) {
        if (obj->state == 0xB) {
            yaw = fast_atan2_us(p->unk_520.x - obj->position.x, p->unk_520.y - obj->position.y);
        } else {
            yaw = fast_atan2_us(p->target_info.position.x - obj->position.x, p->target_info.position.y - obj->position.y);
        }
        g = angle_sub_us(yaw, obj->rotation.z);
        p->layer_260.target.z = g;
        if (g > DEG_TO_RAD(90.0f)) {
            p->layer_260.target.z = DEG_TO_RAD(90.0f);
        } else if (g < -DEG_TO_RAD(90.0f)) {
            p->layer_260.target.z = -DEG_TO_RAD(90.0f);
        }
    }
    joint_layer_drive(obj, &p->layer_260, 2, 0.01f, 0.3f);
    p->layer_2E0.target.y = p->target_y;
    joint_layer_drive(obj, &p->layer_2E0, 5, 0.03f, 0.3f);
    joint_layer_drive(obj, &p->layer_360, 3, 0.03f, 0.3f);
    joint_layer_drive(obj, &p->layer_3E0, 4, 0.03f, 0.3f);
    if (p->target_info.valid == 1) {
        moby_point_position_us(obj, 7, v90);
        t = p->target_info.target;
        yaw = fast_atan2_us(t->position.x - v90[0], t->position.y - v90[1]);
        g = angle_wrap_us(yaw - p->layer_260.rotation.z - obj->rotation.z);
        p->layer_460.target.z = g;
        if (g > DEG_TO_RAD(45.0f)) {
            p->layer_460.target.z = DEG_TO_RAD(45.0f);
        } else if (g < -DEG_TO_RAD(45.0f)) {
            p->layer_460.target.z = -DEG_TO_RAD(45.0f);
        }
        pos_d = vec_distance_xy_us(v90, (u8 *)p->target_info.target + 0x10);
        t = p->target_info.target;
        g = -fast_atan2_us(pos_d, t->position.z - v90[2]);
        p->layer_460.target.y = g;
        if (g > (DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME)) {
            p->layer_460.target.y = DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME;
        } else if (g < -(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME)) {
            p->layer_460.target.y = -(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME);
        }
    }
    joint_layer_drive(obj, &p->layer_460, 7, 0.03f, 0.3f);
    joint_layer_scale_by_flag(obj, 8, p->unk_4E0, 2.5f);
    if (obj->in_view != 0) {
        if (vec_distance_squared(D_L07_001E1EC0_003A8C18, &obj->position) < 576.0f) {
            moby_ground_probe(obj);
            obj->shadow_range = 0x16;
        }
    }
    ball_damage_pushed(obj, 1.2f, &obj->position, 0x8000000, 1.0f, 1.0f, 0, 1, 0);
}
/* localdecomp:end func_L07_003A8C18 */
