#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

LINKER_REMNANT("asm/mp_core/remnants", func_0028EF18);
ASM_FUNC("asm/mp_core/handwritten", func_0028EF20);
ASM_FUNC("asm/mp_core/handwritten", func_0028F020);
ASM_FUNC("asm/mp_core/handwritten", func_0028F0A8);
ASM_FUNC("asm/mp_core/handwritten", func_0028FCD0);
LINKER_REMNANT("asm/mp_core/remnants", func_0028FD68);
/* localdecomp:start mp_update_attached_particle */
#include "vu0.h"
typedef int s128 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x10];
    s128 pos;
    s8 state;
    u8 pad21[0xC0 - 0x21];
    s128 x;
    s128 y;
    s128 z;
} ParticleOwner;
typedef struct {
    ParticleOwner *owner;
    s32 joint;
    f32 speed;
    u8 face;
    u8 spin;
    u8 glow;
    u8 keep;
    s128 offset;
} Attachment;
typedef struct {
    u8 pad0[4];
    u32 color;
    u8 rotation;
    u8 pad9;
    s16 timer;
    f32 size;
    s128 pos;
    Attachment attachment;
} AttachedParticle;

extern s32 func_002800B8(s16 *);
extern void func_0028EF20(void *);
extern void mp_moby_joint_world_matrix(u8 *, s32, u8 *);
extern void mp_transform_direction(void *, void *, void *);
extern f32 func_002802B0(void *, void *);
extern void func_002803B0(void *, void *, f32);
extern vu0_v4 mp_camera_position_0028FFD8;

/* mp_update_attached_particle: Place the particle relative to a moby or joint, adjust its
   opacity for facing and apply spin and scale. Retire it on expiry or owner removal. */
void mp_update_attached_particle(AttachedParticle *particle)
{
    Attachment *attachment = &particle->attachment;
    ParticleOwner *owner;
    vu0_v4 transform[4];
    f32 facing;
    f32 maxAlpha = 255.0f;

    if (particle->timer >= 0 && func_002800B8(&particle->timer) != 0) {
        func_0028EF20(particle);
        return;
    }
    owner = attachment->owner;
    if (owner != 0) {
        if (owner->state < 0) {
            func_0028EF20(particle);
            return;
        }
        if (attachment->joint >= 0) {
            mp_moby_joint_world_matrix((u8 *)owner, attachment->joint, (u8 *)transform);
            mp_transform_direction(&particle->pos, &attachment->offset, transform);
            vec_add_ab(&particle->pos, &particle->pos, &transform[3]);
            ((f32 *)&particle->pos)[3] = 0.0f;
        } else {
            particle->pos = owner->pos;
            mp_transform_direction(transform, &attachment->offset, &owner->x);
            vec_add_ab(&particle->pos, &particle->pos, transform);
            if (attachment->glow) {
                vec_sub_ba(&transform[1], &particle->pos, &mp_camera_position_0028FFD8);
                particle->rotation = func_002802B0(&transform[1], (u8 *)&mp_camera_position_0028FFD8 + 0x20) * 6.0f;
            }
            if (attachment->face) {
                /* Mode 1 uses the offset. Pairs 2 through 7 select opposite local axes. */
                switch (attachment->face) {
                case 1:
                    vec_sub_ba(&transform[2], &particle->pos, &owner->pos);
                    func_002803B0(&transform[2], &transform[2], 1.0f);
                    break;
                case 2:
                    *(s128 *)&transform[2] = owner->x;
                    break;
                case 3:
                    *(s128 *)&transform[2] = owner->x;
                    vec_neg(&transform[2], &transform[2]);
                    break;
                case 4:
                    *(s128 *)&transform[2] = owner->y;
                    break;
                case 5:
                    *(s128 *)&transform[2] = owner->y;
                    vec_neg(&transform[2], &transform[2]);
                    break;
                case 6:
                    *(s128 *)&transform[2] = owner->z;
                    break;
                case 7:
                    *(s128 *)&transform[2] = owner->z;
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
    particle->size *= ((f32 *)&attachment->offset)[3];
    particle->rotation += attachment->spin;
}
/* localdecomp:end mp_update_attached_particle */
