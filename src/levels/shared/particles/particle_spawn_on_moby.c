#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L01_00470150 */
extern s32 rand_below(s32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern const u8 *D_L01_002211FC_00470150[];
typedef struct {
    u8 b0, b1, b2, b3;
    s32 color;
    u8 roll, b9;
    s16 life;
    f32 size;
    vu0_v4 v10;
    u8 *w20;
    s32 w24;
    f32 f28;
    u8 b2C, b2D, b2E, b2F;
    vu0_v4 v30;
} ParticleOnMoby;
typedef struct { u8 *moby; s32 joint; f32 camera_pull; u8 face_mode, spin, bE, scale_alpha; u8 pad10[0xC]; f32 size_rate; } ParticleOnMobyData;
/* Spawns a sprite (particle type 0x59) at an offset from a moby, or from one of its joints, or
   at a fixed position with no moby. face_mode picks the axis that fades it when turned away,
   camera_pull moves it toward the camera and size_rate scales its size each frame. Returns the
   particle, or 0. */
ParticleOnMoby *particle_spawn_on_moby(vu0_v4 *offset, u8 *moby, s32 color, s32 joint, s32 texture_entry, f32 size, s32 life, s32 face_mode, s32 draw_distance, f32 camera_pull, f32 size_rate, u8 s8, s32 scale_alpha) {
    vu0_v4 world_offset;
    ParticleOnMoby *particle = (ParticleOnMoby *)particle_alloc(0x59);
    ParticleOnMobyData *data;
    vu0_v4 *data_offset;
    s32 draw_steps;
    if (particle != 0) {
        particle->color = color;
        particle->size = size;
        particle->b1 = 0;
        particle->b9 = 0x44;
        particle->b3 = 0x48;
        particle->roll = rand_below(0xFF);
        {
            const u8 *t = D_L01_002211FC_00470150[0];
            u8 c = t[texture_entry];
            particle->life = life;
            particle->b2 = c;
        }
        data = (ParticleOnMobyData *)&particle->w20;
        data_offset = &particle->v30;
        particle->w20 = moby;
        data->joint = joint;
        data->camera_pull = camera_pull;
        data->face_mode = face_mode;
        data->spin = s8;
        particle->v30 = *offset;
        data->size_rate = size_rate;
        if (texture_entry == 0) data->bE = 1;
        data->scale_alpha = scale_alpha;
        if (moby != 0) {
            *(vu0_q *)&particle->v10 = *(vu0_q *)(moby + 0x10);
            vec_rotate_by_matrix(&world_offset, data_offset, moby + 0xC0);
            vec_add_ab(&particle->v10, &particle->v10, &world_offset);
            if (draw_distance > 0) draw_steps = draw_distance >> 5;
            else draw_steps = (s16)*(u16 *)(moby + 0x32) >> 5;
            particle->b9 = (draw_steps << 4) + 4;
        } else {
            particle->v10 = *offset;
        }
    }
    return particle;
}
/* localdecomp:end func_L01_00470150 */
