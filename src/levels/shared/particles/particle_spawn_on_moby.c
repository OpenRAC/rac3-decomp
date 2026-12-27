#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/particle.h"
#include "vu0.h"

/* localdecomp:start func_L01_00470150 */
extern s32 rand_below(s32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern const u8 *D_L01_002211FC_00470150[];
/* Spawns a sprite (particle type 0x59) at an offset from a moby, or from one of its joints, or
   at a fixed position with no moby. face_mode picks the axis that fades it when turned away,
   camera_pull moves it toward the camera and size_rate scales its size each frame. Returns the
   particle, or 0. */
Particle *particle_spawn_on_moby(vu0_v4 *offset, struct Moby *moby, s32 color, s32 joint, s32 texture_entry, f32 size, s32 life, s32 face_mode, s32 draw_distance, f32 camera_pull, f32 size_rate, u8 s8, s32 scale_alpha) {
    vu0_v4 world_offset;
    Particle *particle = particle_alloc(0x59);
    OnMobyData *data;
    vu0_v4 *data_offset;
    s32 draw_steps;
    if (particle != 0) {
        particle->color = color;
        particle->size = size;
        particle->shape = 0;
        particle->draw_range = 0x44;
        particle->blend = 0x48;
        particle->spin = rand_below(0xFF);
        {
            const u8 *t = D_L01_002211FC_00470150[0];
            u8 c = t[texture_entry];
            particle->timer = life;
            particle->texture = c;
        }
        data = &particle->data.on_moby;
        data_offset = &particle->data.on_moby.offset;
        particle->data.on_moby.moby = moby;
        data->joint = joint;
        data->camera_pull = camera_pull;
        data->face_mode = face_mode;
        data->spin = s8;
        particle->data.on_moby.offset = *offset;
        data->offset.w = size_rate;
        if (texture_entry == 0) data->view_roll = 1;
        data->scale_alpha = scale_alpha;
        if (moby != 0) {
            particle->position = moby->position;
            vec_rotate_by_matrix(&world_offset, data_offset, &moby->matrix[0].x);
            vec_add_ab(&particle->position, &particle->position, &world_offset);
            if (draw_distance > 0) draw_steps = draw_distance >> 5;
            else draw_steps = moby->draw_dist >> 5;
            particle->draw_range = (draw_steps << 4) + 4;
        } else {
            particle->position = *offset;
        }
    }
    return particle;
}
/* localdecomp:end func_L01_00470150 */
