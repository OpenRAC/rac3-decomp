#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L07_003A52F0 (src/levels/07_annihilation_nation/L07_003A46C8.c) */
/* localdecomp:start func_L07_003A3B30 */
#include "vu0.h"
extern u8 D_L07_001E1EC0_003A3B30[];
void green_gladiator_upkeep_us(u8 *self) {
    extern s32 func_L01_0044FCD0(u8 *, u8 *, s32, s32, s32);
    extern void arena_record_damage(s32, f32, f32);
    extern void arena_group_attack_order_release(u8 *);
    extern void rope_set_state(s32, s32);
    extern void damage_queue_add(u8 *, u8 *, s32, void *, void *, f32);
    extern void enemy_group_kill(u8 *);
    extern void arena_enemy_targeting_update(u8 *);
    extern void moby_attach_to_joint(u8 *, s32, s32, s32);
    extern void func_003BDA38(u8 *, s32, void *);
    extern f32 func_00388A28(f32, f32);
    extern f32 func_003893C8(f32, f32);
    extern f32 func_00388800(void *, void *);
    extern void joint_layer_drive(u8 *, u8 *, s32, f32, f32);
    extern void joint_layer_scale_by_flag(u8 *, s32, u8 *, f32);
    extern f32 vec_distance_squared(void *, void *);
    extern void moby_ground_probe(u8 *);
    extern void ball_damage_pushed(u8 *, u8 *, s32, f32, f32, f32, s32, s32, s32);
    vu0_v4 pos;
    u8 *p = *(u8 **)(self + 0x68);
    f32 health;
    f32 angle;
    if (self[0x20] == 1) return;
    health = *(f32 *)(p + 0x30);
    if (func_L01_0044FCD0(self, p + 0x70, 0, 0, 0)) {
        arena_record_damage(*(s32 *)(p + 0x270), health, *(f32 *)(p + 0x30));
        arena_group_attack_order_release(self);
        *(s32 *)(p + 0x188) &= ~0x10;
        if (*(s32 *)(p + 0x498)) rope_set_state(*(s32 *)(p + 0x498), 0);
    }
    if (*(s32 *)(p + 0x228) == 1) {
        qzero(&pos);
        damage_queue_add(self, self, 0x10000, &pos, &pos, *(s16 *)(p + 0x34));
    } else if (p[0x5E] || p[0x60] || p[0x3E] == 2) {
        enemy_group_kill(self);
        return;
    }
    arena_enemy_targeting_update(self);
    if (*(s32 *)(p + 0x494)) moby_attach_to_joint(self, *(s32 *)(p + 0x494), 0, 0);
    if (*(s16 *)(p + 0x144) == 1) {
        func_003BDA38(self, 2, &pos);
        angle = func_00388A28(*(f32 *)(*(u8 **)(p + 0x140) + 0x10) - pos.x,
                             *(f32 *)(*(u8 **)(p + 0x140) + 0x14) - pos.y);
        *(f32 *)(p + 0x2F8) = func_003893C8(angle, *(f32 *)(self + 0xF8));
        if (*(f32 *)(p + 0x2F8) > 0.5235987901687622f) *(f32 *)(p + 0x2F8) = 0.5235987901687622f;
        else if (*(f32 *)(p + 0x2F8) < -0.5235987901687622f) *(f32 *)(p + 0x2F8) = -0.5235987901687622f;
        angle = func_00388800(&pos, *(u8 **)(p + 0x140) + 0x10);
        *(f32 *)(p + 0x2F4) = -func_00388A28(angle, *(f32 *)(*(u8 **)(p + 0x140) + 0x18) - pos.z);
        if (*(f32 *)(p + 0x2F4) > 0.4363323152065277f) *(f32 *)(p + 0x2F4) = 0.4363323152065277f;
        else if (*(f32 *)(p + 0x2F4) < -0.4363323152065277f) *(f32 *)(p + 0x2F4) = -0.4363323152065277f;
    }
    joint_layer_drive(self, p + 0x290, 2, 0.03f, 0.3f);
    joint_layer_scale_by_flag(self, 3, p + 0x310, 2.5f);
    if (self[0x31] && vec_distance_squared(D_L07_001E1EC0_003A3B30, self + 0x10) < 576.0f) {
        moby_ground_probe(self);
        self[0x6F] = 22;
    }
    ball_damage_pushed(self, self + 0x10, 0x8000000, 0.75f, 1.0f, 1.0f, 0, 1, 0);
}
/* localdecomp:end func_L07_003A3B30 */
