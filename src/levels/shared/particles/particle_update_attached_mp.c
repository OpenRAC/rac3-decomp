#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005D1510 */
#include "vu0.h"
typedef struct {
    u8 *owner;
    s32 joint;
    s32 pad8;
    u8 facing_axis;
    u8 spin;
    u8 roll_by_depth;
    u8 scale_alpha;
    vu0_v4 offset;
} AttachedParticleData;

typedef struct {
    s32 pad0;
    s32 color;
    u8 roll;
    u8 pad9;
    s16 life;
    f32 sprite_size;
    vu0_v4 pos;
    AttachedParticleData sub;
} AttachedParticle;

extern s32 timer_tick_short(void *);
extern void particle_free(void *);
extern void moby_joint_matrix(void *, s32, void *);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern vu0_v4 view_camera_mp[];

/* Updates an attached particle: holds it at a joint or offset of its owner moby and, when a
   facing axis is set, scales its alpha by how much that axis faces the camera. Frees it when its
   lifetime (negative means none) ends or the owner is gone. */
void particle_update_attached_mp(AttachedParticle *particle) {
    AttachedParticleData *data = &particle->sub;
    u8 *owner;
    f32 facing, alpha, one;
    s32 alpha_bits;
    vu0_v4 mat[4];

    if (particle->life >= 0) {
        if (timer_tick_short(&particle->life) != 0) {
            particle_free(particle);
            return;
        }
    }
    owner = data->owner;
    if (owner != 0) {
        if ((s8)owner[0x20] < 0) {
            particle_free(particle);
            return;
        }
        if (data->joint >= 0) {
            moby_joint_matrix(owner, data->joint, mat);
            vec_rotate_by_matrix(&particle->pos, &data->offset, mat);
            vec_add_ab(&particle->pos, &particle->pos, &mat[3]);
            *(s32 *)&particle->pos.w = 0;
        } else {
            *(vu0_q *)&particle->pos = *(vu0_q *)(owner + 0x10);
            vec_rotate_by_matrix(&mat[0], &data->offset, owner + 0xC0);
            vec_add_ab(&particle->pos, &particle->pos, &mat[0]);
            if (data->roll_by_depth != 0) {
                vec_sub_ab(&mat[1], &particle->pos, &view_camera_mp[0]);
                particle->roll = (s32)(vec3_dot(&mat[1], &view_camera_mp[2]) * 6.0f);
            }
            if (data->facing_axis != 0) {
                /* 1 points away from the owner; 2 to 7 are plus and minus the owner's x, y and z
                   axes. */
                switch (data->facing_axis) {
                case 1:
                    vec_sub_ab(&mat[2], &particle->pos, owner + 0x10);
                    vec_set_length(&mat[2], &mat[2], 1.0f);
                    break;
                case 2:
                    mat[2] = *(vu0_v4 *)(owner + 0xC0);
                    break;
                case 3:
                    mat[2] = *(vu0_v4 *)(owner + 0xC0);
                    vec_neg(&mat[2], &mat[2]);
                    break;
                case 4:
                    mat[2] = *(vu0_v4 *)(owner + 0xD0);
                    break;
                case 5:
                    mat[2] = *(vu0_v4 *)(owner + 0xD0);
                    vec_neg(&mat[2], &mat[2]);
                    break;
                case 6:
                    mat[2] = *(vu0_v4 *)(owner + 0xE0);
                    break;
                case 7:
                    mat[2] = *(vu0_v4 *)(owner + 0xE0);
                    vec_neg(&mat[2], &mat[2]);
                    break;
                }
                vec_sub_ab(&mat[1], &particle->pos, &view_camera_mp[0]);
                one = 1.0f;
                vec_set_length(&mat[1], &mat[1], one);
                facing = -vec3_dot(&mat[1], &mat[2]);
                facing = facing * 1.25f + 0.05f;
                if (facing < 0.0f) {
                    particle->color = particle->color & 0x05FFFFFF;
                    goto tail;
                }
                if (one < facing) {
                    facing = one;
                }
                if (data->scale_alpha != 0) {
                    alpha = (f32)((u32)(particle->color & 0xFF000000) >> 24) * facing;
                    alpha_bits = (s32)alpha << 24;
                    particle->color = (particle->color & 0xFFFFFF) | alpha_bits;
                } else {
                    alpha_bits = (s32)(facing * 255.0f) << 24;
                    particle->color = (particle->color & 0xFFFFFF) | alpha_bits;
                }
            }
        }
    } else {
        *(vu0_q *)&particle->pos = *(vu0_q *)&data->offset;
    }
tail:
    particle->sprite_size = particle->sprite_size * data->offset.w;
    particle->roll = particle->roll + data->spin;
}
/* localdecomp:end func_L39_005D1510 */
