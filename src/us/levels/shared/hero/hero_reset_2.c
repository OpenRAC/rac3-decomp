#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "vu0.h"
extern struct Hero hero_us;
#include "vu0.h"
#include "vu0.h"
#include "structs/shared_hero_records.h"
#include "structs/hero_types.h"
#include "structs/moby.h"

/* localdecomp:start func_L01_004DD310 */
#include "vu0.h"


typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q unk_10;
    /* 0x20 */ u8 pad_20[0xD0];
    /* 0xF0 */ vu0_q unk_F0;
} HeroJoint5AttachmentStateEffect;


/*
 * Keeps a moby of class 0x47A on joint 5 of the hero's moby, turned by the hero's yaw and lit like
 * him; it plays sequence 1 in state 75 and sequence 0 otherwise.
 */
void hero_joint5_attachment_update_us(void) {
    extern u8 *moby_spawn_us(s32, s32);
    extern void moby_update_bounds_us(void *);
    extern void moby_joint_matrix_us(u8 *, s32, void *);
    extern void matrix_from_angles_us(void *, void *);
    extern void mat4_multiply_us(void *, void *, void *);
    extern void copy_matrix_rows3_us(void *, void *);
    extern void moby_anim_blend_us(u8 *, s32, s32, s32);
    vu0_q matrix[4];
    union { vu0_q q; f32 v[4]; } rotation;
    vu0_q rotate_matrix[4];
    if ((*(HeroJoint5AttachmentState *)&(*(struct Hero *)&hero_us)).effect == 0) {
        (*(HeroJoint5AttachmentState *)&(*(struct Hero *)&hero_us)).effect = moby_spawn_us(0x47A, 0x80);
        if ((*(HeroJoint5AttachmentState *)&(*(struct Hero *)&hero_us)).effect == 0) return;
        ((HeroJoint5AttachmentStateEffect *)(*(HeroJoint5AttachmentState *)&(*(struct Hero *)&hero_us)).effect)->unk_10 = *(vu0_q *)&hero_us.pos;
        ((HeroJoint5AttachmentStateEffect *)(*(HeroJoint5AttachmentState *)&(*(struct Hero *)&hero_us)).effect)->unk_F0 = *(vu0_q *)&hero_us.rot;
        ((struct HeroJoint5AttachmentEffect *)(*(HeroJoint5AttachmentState *)&(*(struct Hero *)&hero_us)).effect)->unk_32 = 64;
        (*(HeroJoint5AttachmentState *)&(*(struct Hero *)&hero_us)).effect[0x31] = 1;
        (*(HeroJoint5AttachmentState *)&(*(struct Hero *)&hero_us)).effect[0x30] = 0;
        ((struct HeroJoint5AttachmentEffect *)(*(HeroJoint5AttachmentState *)&(*(struct Hero *)&hero_us)).effect)->unk_34 = 0;
        moby_update_bounds_us((*(HeroJoint5AttachmentState *)&(*(struct Hero *)&hero_us)).effect);
    }
    if ((*(HeroJoint5AttachmentState *)&(*(struct Hero *)&hero_us)).effect) {
        moby_joint_matrix_us((u8 *)hero_us.body_moby, 5, matrix);
        ((HeroJoint5AttachmentStateEffect *)(*(HeroJoint5AttachmentState *)&(*(struct Hero *)&hero_us)).effect)->unk_10 = matrix[3];
        moby_update_bounds_us((*(HeroJoint5AttachmentState *)&(*(struct Hero *)&hero_us)).effect);
        qzero(&rotation);
        rotation.v[2] = -hero_us.rot.z;
        matrix_from_angles_us(rotate_matrix, &rotation);
        mat4_multiply_us(matrix, matrix, rotate_matrix);
        copy_matrix_rows3_us((*(HeroJoint5AttachmentState *)&(*(struct Hero *)&hero_us)).effect+0xC0, matrix);
        ((struct HeroJoint5AttachmentEffect *)(*(HeroJoint5AttachmentState *)&(*(struct Hero *)&hero_us)).effect)->light = *(u64 *)&((struct Moby *)hero_us.body_moby)->light;
        if (hero_us.state == 75) {
            if ((*(HeroJoint5AttachmentState *)&(*(struct Hero *)&hero_us)).effect[0x43] != 1) moby_anim_blend_us((*(HeroJoint5AttachmentState *)&(*(struct Hero *)&hero_us)).effect, 1, 0, 10);
        } else if ((*(HeroJoint5AttachmentState *)&(*(struct Hero *)&hero_us)).effect[0x43] != 0) moby_anim_blend_us((*(HeroJoint5AttachmentState *)&(*(struct Hero *)&hero_us)).effect, 0, 0, 17);
    }
}
/* localdecomp:end func_L01_004DD310 */
