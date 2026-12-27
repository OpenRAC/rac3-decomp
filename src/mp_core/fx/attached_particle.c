#include "common.h"
#include "structs/moby.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/mp_core/remnants", func_0028EF18);
ASM_FUNC("asm/mp_core/handwritten", func_0028EF20);
ASM_FUNC("asm/mp_core/handwritten", func_0028F020);
ASM_FUNC("asm/mp_core/handwritten", func_0028F0A8);
ASM_FUNC("asm/mp_core/handwritten", func_0028FCD0);
LINKER_REMNANT("asm/mp_core/remnants", func_0028FD68);
/* localdecomp:start mp_update_attached_particle */
#include "vu0.h"
typedef struct {
    struct Moby *owner;
    s32 joint;
    f32 speed;
    u8 face;
    u8 spin;
    u8 glow;
    u8 keep;
    vu0_q offset;
} Attachment;
typedef struct {
    u8 pad0[4];
    u32 color;
    u8 rotation;
    u8 pad9;
    s16 timer;
    f32 size;
    vu0_q pos;
    Attachment attachment;
} AttachedParticle;

extern s32 func_002800B8(s16 *);
extern void func_0028EF20(void *);
extern void mp_moby_joint_world_matrix(u8 *, s32, u8 *);
extern void mp_transform_direction(void *, void *, void *);
extern f32 func_002802B0(void *, void *);
extern void func_002803B0(void *, void *, f32);
extern vu0_v4 mp_camera_position_0028FFD8;

/*
 * Place the particle relative to a moby or joint, adjust its opacity for facing and apply spin and
 * scale. Retire it on expiry or owner removal.
 */
void mp_update_attached_particle(AttachedParticle *particle)
{
    Attachment *attachment = &particle->attachment;
    struct Moby *owner;
    vu0_v4 transform[4];
    f32 facing;
    f32 maxAlpha = 255.0f;

    if (particle->timer >= 0 && func_002800B8(&particle->timer) != 0) {
        func_0028EF20(particle);
        return;
    }
    owner = attachment->owner;
    if (owner != 0) {
        if (*(s8 *)&owner->state < 0) {
            func_0028EF20(particle);
            return;
        }
        if (attachment->joint >= 0) {
            mp_moby_joint_world_matrix((u8 *)owner, attachment->joint, (u8 *)transform);
            mp_transform_direction(&particle->pos, &attachment->offset, transform);
            vec_add_ab(&particle->pos, &particle->pos, &transform[3]);
            ((vu0_v4 *) &particle->pos)->w = 0.0f;
        } else {
            particle->pos = *(vu0_q *)&owner->position;
            mp_transform_direction(transform, &attachment->offset, &*(vu0_q *)&owner->matrix);
            vec_add_ab(&particle->pos, &particle->pos, transform);
            if (attachment->glow) {
                vec_sub_ba(&transform[1], &particle->pos, &mp_camera_position_0028FFD8);
                particle->rotation = func_002802B0(&transform[1], (u8 *)&mp_camera_position_0028FFD8 + 0x20) * 6.0f;
            }
            if (attachment->face) {
                /* Mode 1 uses the offset. Pairs 2 through 7 select opposite local axes. */
                switch (attachment->face) {
                case 1:
                    vec_sub_ba(&transform[2], &particle->pos, &*(vu0_q *)&owner->position);
                    func_002803B0(&transform[2], &transform[2], 1.0f);
                    break;
                case 2:
                    *(vu0_q *)&transform[2] = *(vu0_q *)&owner->matrix;
                    break;
                case 3:
                    *(vu0_q *)&transform[2] = *(vu0_q *)&owner->matrix;
                    vec_neg(&transform[2], &transform[2]);
                    break;
                case 4:
                    *(vu0_q *)&transform[2] = *(vu0_q *)&owner->matrix[1];
                    break;
                case 5:
                    *(vu0_q *)&transform[2] = *(vu0_q *)&owner->matrix[1];
                    vec_neg(&transform[2], &transform[2]);
                    break;
                case 6:
                    *(vu0_q *)&transform[2] = *(vu0_q *)&owner->matrix[2];
                    break;
                case 7:
                    *(vu0_q *)&transform[2] = *(vu0_q *)&owner->matrix[2];
                    vec_neg(&transform[2], &transform[2]);
                    break;
                }
                vec_sub_ba(&transform[1], &particle->pos, &mp_camera_position_0028FFD8);
                func_002803B0(&transform[1], &transform[1], 1.0f);
                facing = -func_002802B0(&transform[1], &transform[2]);
                facing = facing * 1.25f + 0.05f;
                if (facing < 0.0f) {
                    particle->color &= 0x5FFFFFF;
                } else {
                    if (facing > 1.0f) {
                        facing = 1.0f;
                    }
                    if (attachment->keep) {
                        s32 alpha = (f32)((particle->color & 0xFF000000) >> 24) * facing;
                        particle->color = (particle->color & 0xFFFFFF) | (alpha << 24);
                    } else {
                        s32 alpha = facing * maxAlpha;
                        particle->color = (particle->color & 0xFFFFFF) | (alpha << 24);
                    }
                }
            }
        }
    } else {
        particle->pos = attachment->offset;
    }
    particle->size *= ((vu0_v4 *) &attachment->offset)->w;
    particle->rotation += attachment->spin;
}
/* localdecomp:end mp_update_attached_particle */
