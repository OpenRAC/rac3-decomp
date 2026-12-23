#include "common.h"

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
} Sub_L39_005D1510;

typedef struct {
    s32 pad0;
    s32 color;
    u8 roll;
    u8 pad9;
    s16 life;
    f32 sprite_size;
    vu0_v4 pos;
    Sub_L39_005D1510 sub;
} Fx_L39_005D1510;

extern s32 func_0038CB00(void *);
extern void func_003CD250(void *);
extern void func_003C2EC0(void *, s32, void *);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038CE68(void *, void *);
extern vu0_v4 D_L39_0024DE00[];

/* Updates an attached particle: holds it at a joint or offset of its owner moby and, when a
   facing axis is set, scales its alpha by how much that axis faces the camera. Frees it when its
   lifetime (negative means none) ends or the owner is gone. */
void func_L39_005D1510(Fx_L39_005D1510 *particle) {
    Sub_L39_005D1510 *data = &particle->sub;
    u8 *owner;
    f32 facing, alpha, one;
    s32 alpha_bits;
    vu0_v4 mat[4];

    if (particle->life >= 0) {
        if (func_0038CB00(&particle->life) != 0) {
            func_003CD250(particle);
            return;
        }
    }
    owner = data->owner;
    if (owner != 0) {
        if ((s8)owner[0x20] < 0) {
            func_003CD250(particle);
            return;
        }
        if (data->joint >= 0) {
            func_003C2EC0(owner, data->joint, mat);
            func_0038D000(&particle->pos, &data->offset, mat);
            vec_add_ab(&particle->pos, &particle->pos, &mat[3]);
            *(s32 *)&particle->pos.w = 0;
        } else {
            *(vu0_q *)&particle->pos = *(vu0_q *)(owner + 0x10);
            func_0038D000(&mat[0], &data->offset, owner + 0xC0);
            vec_add_ab(&particle->pos, &particle->pos, &mat[0]);
            if (data->roll_by_depth != 0) {
                vec_sub_ab(&mat[1], &particle->pos, &D_L39_0024DE00[0]);
                particle->roll = (s32)(func_0038CE68(&mat[1], &D_L39_0024DE00[2]) * 6.0f);
            }
            if (data->facing_axis != 0) {
                /* 1 points away from the owner; 2 to 7 are plus and minus the owner's x, y and z
                   axes. */
                switch (data->facing_axis) {
                case 1:
                    vec_sub_ab(&mat[2], &particle->pos, owner + 0x10);
                    func_0038CF68(&mat[2], &mat[2], 1.0f);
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
                vec_sub_ab(&mat[1], &particle->pos, &D_L39_0024DE00[0]);
                one = 1.0f;
                func_0038CF68(&mat[1], &mat[1], one);
                facing = -func_0038CE68(&mat[1], &mat[2]);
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
