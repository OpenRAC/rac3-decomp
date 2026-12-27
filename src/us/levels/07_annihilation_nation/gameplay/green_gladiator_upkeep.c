#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "structs/annihilation_nation_records.h"

/* localdecomp:start func_L07_003A3B30 */
#include "vu0.h"
extern u8 D_L07_001E1EC0_003A3B30[];
/* Per-frame upkeep of the gladiator: takes hits, dies if flagged, keeps its held item attached,
   aims a body joint at its target and damages whatever touches its body. */
void green_gladiator_upkeep_us(struct Moby *self) {
    extern s32 enemy_take_hit_us(struct Moby *, u8 *, s32, s32, s32);
    extern void arena_record_damage(s32, f32, f32);
    extern void arena_group_attack_order_release(struct Moby *);
    extern void rope_set_state(s32, s32);
    extern void damage_queue_add(struct Moby *, struct Moby *, s32, void *, void *, f32);
    extern void enemy_group_kill(struct Moby *);
    extern void arena_enemy_targeting_update(struct Moby *);
    extern void moby_attach_to_joint(struct Moby *, s32, s32, s32);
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
    struct GreenGladiatorVars *p = self->pvar;
    f32 health;
    f32 angle;
    if (self->state == 1) return;
    health = p->damage.health;
    if (enemy_take_hit_us(self, &p->reaction, 0, 0, 0)) {
        arena_record_damage(p->controller, health, p->damage.health);
        arena_group_attack_order_release(self);
        p->walker_flags &= ~0x10;
        if (p->rope) rope_set_state(p->rope, 0);
    }
    if (p->ground_material == 1) {
        qzero(&pos);
        damage_queue_add(self, self, 0x10000, &pos, &pos, p->damage.max_health);
    } else if (p->damage.swallowed || p->damage.sucked_in || p->damage.life_state == 2) {
        enemy_group_kill(self);
        return;
    }
    arena_enemy_targeting_update(self);
    if (p->item_in_hand) moby_attach_to_joint(self, p->item_in_hand, 0, 0);
    if (p->target_valid == 1) {
        moby_point_position_us(self, 2, &pos);
        angle = fast_atan2_us(((struct GreenGladiatorUpkeepRecord *)p->target_moby)->unk_10 - pos.x,
                             ((struct GreenGladiatorUpkeepRecord *)p->target_moby)->unk_14 - pos.y);
        p->layer.target.z = angle_sub_us(angle, self->rotation.z);
        if (p->layer.target.z > 0.5235987901687622f) p->layer.target.z = 0.5235987901687622f;
        else if (p->layer.target.z < -0.5235987901687622f) p->layer.target.z = -0.5235987901687622f;
        angle = vec_distance_xy_us(&pos, p->target_moby + 0x10);
        p->layer.target.y = -fast_atan2_us(angle, ((struct GreenGladiatorUpkeepRecord *)p->target_moby)->unk_18 - pos.z);
        if (p->layer.target.y > 0.4363323152065277f) p->layer.target.y = 0.4363323152065277f;
        else if (p->layer.target.y < -0.4363323152065277f) p->layer.target.y = -0.4363323152065277f;
    }
    joint_layer_drive(self, &p->layer, 2, 0.03f, 0.3f);
    joint_layer_scale_by_flag(self, 3, p->node, 2.5f);
    if (self->in_view && vec_distance_squared(D_L07_001E1EC0_003A3B30, &self->position) < 576.0f) {
        moby_ground_probe(self);
        self->shadow_range = 22;
    }
    ball_damage_pushed(self, &self->position, 0x8000000, 0.75f, 1.0f, 1.0f, 0, 1, 0);
}
/* localdecomp:end func_L07_003A3B30 */
