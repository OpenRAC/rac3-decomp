#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/annihilation_nation_records.h"

/* localdecomp:start func_L07_00351A58 */
void twin_blade_enemy_upkeep_us(struct Moby *self)
{
    extern u8 annihilation_camera_us[];
    extern s32 enemy_take_hit_us(struct Moby *, u8 *, s32, s32, s32);
    extern void arena_record_damage(s32, f32, f32);
    extern void arena_group_attack_order_release(struct Moby *);
    extern void damage_queue_add(struct Moby *, struct Moby *, s32, void *, void *, f32);
    extern void enemy_group_kill(struct Moby *);
    extern void arena_enemy_targeting_update(struct Moby *);
    extern void draw_callback2_add(void *, void *);
    extern void twin_blade_enemy_draw_blades(u8 *);
    extern void moby_point_position_us(struct Moby *, s32, void *);
    extern f32 fast_atan2_us(f32, f32);
    extern f32 angle_sub_us(f32, f32);
    extern f32 vec_distance_xy_us(void *, void *);
    extern void joint_layer_drive(struct Moby *, u8 *, s32, f32, f32);
    extern void joint_layer_scale_by_flag(struct Moby *, s32, u8 *, f32);
    extern f32 vec_distance_squared(void *, void *);
    extern void moby_ground_probe(struct Moby *);
    extern void ball_damage_pushed(struct Moby *, u8 *, s32, f32, f32, f32, s32, s32, s32);
    vu0_v4 pos;
    struct TwinBladeEnemyL07Vars *p = self->pvar;
    f32 health, angle;
    if (self->state == 1) return;
    health = p->damage.health;
    if (enemy_take_hit_us(self, &p->reaction, 0, 0, 0)) {
        arena_record_damage(p->controller, health, p->damage.health);
        p->unk_467 = 0;
        arena_group_attack_order_release(self);
    }
    if (p->walker.ground_material == 1) {
        qzero(&pos);
        damage_queue_add(self, self, 0x10000, &pos, &pos, p->damage.max_health);
    } else if (p->damage.swallowed || p->damage.sucked_in || p->damage.life_state == 2) {
        enemy_group_kill(self);
        return;
    }
    arena_enemy_targeting_update(self);
    p->unk_460 -= -0.1f;
    if (p->unk_460 < 0.0f) p->unk_460 += 1.0f;
    draw_callback2_add(twin_blade_enemy_draw_blades, self);
    if (p->target_valid == 1) {
        moby_point_position_us(self, 9, &pos);
        angle = fast_atan2_us(((struct TwinBladeEnemyUpkeepRecord *)*(u8 **)&p->unk_130[16])->unk_10 - pos.x,
                             ((struct TwinBladeEnemyUpkeepRecord *)*(u8 **)&p->unk_130[16])->unk_14 - pos.y);
        p->layer.target.z = angle_sub_us(angle, self->rotation.z);
        if (p->layer.target.z > DEG_TO_RAD(45.0f)) p->layer.target.z = DEG_TO_RAD(45.0f);
        else if (p->layer.target.z < -DEG_TO_RAD(45.0f)) p->layer.target.z = -DEG_TO_RAD(45.0f);
        angle = vec_distance_xy_us(&pos, *(u8 **)&p->unk_130[16] + 0x10);
        p->layer.target.y = -fast_atan2_us(angle, ((struct TwinBladeEnemyUpkeepRecord *)*(u8 **)&p->unk_130[16])->unk_18 - pos.z);
        if (p->layer.target.y > DEG_TO_RAD(30.0f)) p->layer.target.y = DEG_TO_RAD(30.0f);
        else if (p->layer.target.y < -DEG_TO_RAD(30.0f)) p->layer.target.y = -DEG_TO_RAD(30.0f);
    }
    joint_layer_drive(self, &p->layer, 9, 0.03f, 0.3f);
    joint_layer_scale_by_flag(self, 10, p->node, 2.5f);
    if (self->in_view && vec_distance_squared(annihilation_camera_us, &self->position) < 576.0f) {
        moby_ground_probe(self);
        self->shadow_range = 22;
    }
    ball_damage_pushed(self, &self->position, 0x8000000, 0.8f, 1.0f, 1.0f, 0, 1, 0);
}
/* localdecomp:end func_L07_00351A58 */
