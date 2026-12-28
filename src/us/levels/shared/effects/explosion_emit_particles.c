#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_04.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "structs/shared_effects_records.h"
#include "common.h"
#include "vu0.h"
#include "structs/globals_camera.h"
#include "structs/particle.h"

/* localdecomp:start func_L04_00325358 */
__asm__(".extern D_L04_001DC7F0, 4");
__asm__(".extern D_L04_001DC7E8, 4");
__asm__(".extern D_L04_001DC7EC, 4");
extern s32 explosion_flame_life_frames_us;
extern f32 explosion_flame_start_size_us;
extern f32 explosion_flame_end_size_us;
extern s32 current_view_index_us;
extern struct CameraTransform camera_transform_marcadia_us[];
extern u8 zero_vector_marcadia_us[2];
extern u8 *burst_textures_marcadia_us[];
extern u8 *particle_type_textures_marcadia_us[];
extern struct Particle *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern struct Particle *particle_spawn_sprite_us(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern struct Particle *particle_spawn_glare_us(void *, void *, s32, f32);
extern void explosion_dome_spawn_us(void *, void *, void *, s32, s32, s32, s32, s32, f32);
extern void blast_pieces_spawn_us(void *, void *, void *, f32, f32, s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern struct Particle *particle_spawn_smoke_us(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern f32 fast_atan2_us(f32, f32);
extern f32 rand_range_signed_us(f32, f32);
extern f32 rand_range_us(f32, f32);
extern s32 rand_int_us(s32, s32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void vec_scale_us(void *, void *, f32);
extern void quaternion_from_axis_angle_us(void *, void *, f32);
extern void quat_rotate_vec_us(void *, void *, void *);
extern void dir_from_angles_us(void *, f32, f32, f32);
/* Emits all the particles of an explosion moby once: flames, three bursts of thrown sprites,
   sparks along the moby's axes, smoke, the blast pieces and, if the pvar asks for it, the dome.
   Counts and the size scale come from the moby's pvars; off is added to every velocity (the
   motion of whatever carries it). */
void explosion_emit_particles_us(struct Moby *m, void *basis, f32 *off, f32 extra) {
    struct ExplosionEmitParticlesVars *vars = m->pvar;
    f32 pos[4] __attribute__((aligned(16)));
    f32 v[4] __attribute__((aligned(16)));
    f32 w[4] __attribute__((aligned(16)));
    f32 fa, fb, scale;
    f32 ang, spd, up, yaw;
    s32 i, j, k, n, rs, sgn;
    struct Particle *p;
    struct Particle *q;
    struct CameraTransform *pl;

    scale = vars->scale;
    fa = explosion_flame_start_size_us * scale * 210000.0f;
    fb = explosion_flame_end_size_us * scale * 210000.0f;
    {
        q = particle_spawn_flame(&m->position, off, (explosion_flame_life_frames_us), 0x388EF7, 0, 100, 0, fa, fb, 0.0f, 0);
        if (q) {
            q->texture = *burst_textures_marcadia_us[0];
            q->draw_range = 0xF0;
        }
    }
    {
        q = particle_spawn_flame(&m->position, off, (explosion_flame_life_frames_us), 0x63F7, 0, 100, 0, fa, fb, 0.0f, 0);
        if (q) {
            q->texture = *burst_textures_marcadia_us[0];
            q->draw_range = 0xF0;
        }
    }
    for (j = 0; j < 2; j++) {
        {
            q = particle_spawn_flame(&m->position, off, (explosion_flame_life_frames_us), 0x388EF7, 0, 0x7F, 0, fa, fb, 0.0f, 0);
            if (q) {
                q->texture = particle_type_textures_marcadia_us[0x170 / 4][5];
                q->draw_range = 0xF0;
            }
        }
    }
    for (j = 0; j < 2; j++) {
        {
            q = particle_spawn_flame(&m->position, off, (explosion_flame_life_frames_us), 0x388EF7, 0, 0x7F, 0, fa, fb, 0.0f, 0);
            if (q) {
                q->texture = particle_type_textures_marcadia_us[0x170 / 4][6];
                q->draw_range = 0xF0;
            }
        }
    }

    /* burst type 1 (count at +0x20): two particles per round */
    for (i = 0; i < vars->unk_20; i++) {
        f32 ang, spd, ang2;
        struct CameraTransform *base = camera_transform_marcadia_us;
        struct CameraTransform *pl = &base[current_view_index_us];
        ang = fast_atan2_us(pl->pos - m->position.x, pl->y - m->position.y);
        rs = (s32)rand_range_signed_us(2.0f, 5.0f);
        n = rand_int_us(30, 50);
        pos[0] = m->position.x + rand_range_signed_us(0.0f, 0.1f) * vars->scale;
        pos[1] = m->position.y + rand_range_signed_us(0.0f, 0.1f) * vars->scale;
        pos[2] = m->position.z + rand_range_signed_us(0.0f, 0.1f) * vars->scale;
        up = rand_range_us(0.6f, 1.0f) * vars->scale;
        spd = rand_range_us(9.0f, 12.0f) * vars->scale;
        ang2 = angle_add_us(ang, rand_range_signed_us(0.0f, DEG_TO_RAD(80.0f)));
        spd = spd * NTSC_FRAME_TIME;
        v[0] = fast_cos_us(ang2) * spd;
        v[1] = fast_sin_us(ang2) * spd;
        v[2] = 0.0f;
        spd = rand_range_us(0.0f, 12.0f) * vars->scale;
        v[2] = spd * NTSC_FRAME_TIME;
        vec_add_ab(v, v, off);
        {
            p = particle_spawn_sprite_us(pos, v, (n), 0x407FFF, rs, 0x7F, 0x7F, up * 210000.0f, vars->scale * 0.01f * 210000.0f, 0.00405555591f, 1);
            if (p) {
                p->draw_range = 0xF4;
            }
        }
        {
            p = particle_spawn_sprite_us(pos, v, (n), 0x20FF, -(rs * 2), 0x30, 0x30, up * 6.0f * 210000.0f, vars->scale * 0.02f * 210000.0f, 0.00405555591f, 0);
            if (p) {
                p->texture = *particle_type_textures_marcadia_us[0xD4 / 4];
                p->draw_range = 0xF4;
            }
        }
    }

    /* burst type 2 (count at +0x24) */
    for (i = 0; i < vars->unk_24; i++) {
        f32 ang, spd, ang2;
        struct CameraTransform *base = camera_transform_marcadia_us;
        struct CameraTransform *pl = &base[current_view_index_us];
        ang = fast_atan2_us(pl->pos - m->position.x, pl->y - m->position.y);
        rs = (s32)rand_range_signed_us(2.0f, 5.0f);
        n = rand_int_us(30, 50);
        pos[0] = m->position.x + rand_range_signed_us(0.0f, 0.1f) * vars->scale;
        pos[1] = m->position.y + rand_range_signed_us(0.0f, 0.1f) * vars->scale;
        pos[2] = m->position.z + rand_range_signed_us(0.0f, 0.1f) * vars->scale;
        up = rand_range_us(0.75f, 1.5f) * vars->scale;
        spd = rand_range_us(9.0f, 12.0f) * vars->scale;
        ang2 = angle_add_us(ang, rand_range_signed_us(0.0f, DEG_TO_RAD(80.0f)));
        spd = spd * NTSC_FRAME_TIME;
        v[0] = fast_cos_us(ang2) * spd;
        v[1] = fast_sin_us(ang2) * spd;
        v[2] = 0.0f;
        spd = rand_range_us(0.0f, 12.0f) * vars->scale;
        v[2] = spd * NTSC_FRAME_TIME;
        vec_add_ab(v, v, off);
        {
            u8 *q7 = particle_spawn_sprite_us(pos, v, (n), 0x8FFF, rs, 0x7F, 0x7F, up * 210000.0f, vars->scale * 0.01f * 210000.0f, 0.00405555591f, 5);
            if (q7) {
                q7[9] = 0xF4;
            }
        }
    }

    /* burst type 3 (count at +0x28) */
    for (i = 0; i < vars->unk_28; i++) {
        f32 ang, spd, ang2;
        struct CameraTransform *base = camera_transform_marcadia_us;
        struct CameraTransform *pl = &base[current_view_index_us];
        ang = fast_atan2_us(pl->pos - m->position.x, pl->y - m->position.y);
        rs = (s32)rand_range_signed_us(2.0f, 5.0f);
        n = rand_int_us(30, 50);
        pos[0] = m->position.x + rand_range_signed_us(0.0f, 0.1f) * vars->scale;
        pos[1] = m->position.y + rand_range_signed_us(0.0f, 0.1f) * vars->scale;
        pos[2] = m->position.z + rand_range_signed_us(0.0f, 0.1f) * vars->scale;
        up = rand_range_us(0.6f, 1.0f) * vars->scale;
        spd = rand_range_us(9.0f, 12.0f) * vars->scale;
        ang2 = angle_add_us(ang, rand_range_signed_us(0.0f, DEG_TO_RAD(80.0f)));
        spd = spd * NTSC_FRAME_TIME;
        v[0] = fast_cos_us(ang2) * spd;
        v[1] = fast_sin_us(ang2) * spd;
        v[2] = 0.0f;
        spd = rand_range_us(0.0f, 12.0f) * vars->scale;
        v[2] = spd * NTSC_FRAME_TIME;
        vec_add_ab(v, v, off);
        {
            u8 *q8 = particle_spawn_sprite_us(pos, v, (n), 0x3064FF, rs, 0x7F, 0x7F, up * 210000.0f, vars->scale * 2100.0f, 0.00405555591f, 3);
            if (q8) {
                q8[9] = 0xF4;
            }
        }
    }

    /* burst type 4 (count at +0x30): sparks along the basis vectors at m+0xC0 / m+0xD0 */
    for (i = 0; i < vars->unk_30; i++) {
        vec_scale_us(pos, m->matrix, rand_range_us(15.0f, 20.0f) * vars->scale * NTSC_FRAME_TIME);
        ang = rand_range_signed_us(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(80.0f));
        spd = rand_range_signed_us(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(80.0f));
        quaternion_from_axis_angle_us(w, &m->matrix[1], ang);
        quat_rotate_vec_us(v, pos, w);
        quaternion_from_axis_angle_us(w, m->matrix, spd);
        quat_rotate_vec_us(v, v, w);
        vec_add_ab(v, v, off);
        n = rand_int_us(20, 35);
        {
            u8 *q9 = particle_spawn_glare_us(&m->position, v, (n), 0.00405555591f);
            if (q9) {
                q9[9] = 0xF4;
            }
        }
    }

    if (vars->unk_34 != 0) {
        *(vu0_q *)v = 0;
        v[2] = vars->scale * 8.0f * NTSC_FRAME_TIME;
        *(vu0_q *)pos = *(vu0_q *)v;
        vec_add_ab(pos, pos, off);
        explosion_dome_spawn_us(m, &m->position, pos, 0x10, 0xFF, 0, 0, 0x28, vars->scale * 3.5f);
    }

    blast_pieces_spawn_us(m, zero_vector_marcadia_us, &m->position, 0.0f, 0.0f, 0, 0, 0, 0.0f, 0.0f, 9.0f, 0.0f, extra * vars->scale, -1, 0, 0, -1, 0, 0x1010001);

    sgn = 1;
    pl = &camera_transform_marcadia_us[current_view_index_us];
    yaw = fast_atan2_us(pl->pos - m->position.x, pl->y - m->position.y);
    for (k = 0; k < vars->unk_2C; k++) {
        sgn = -sgn;
        pos[0] = m->position.x + rand_range_signed_us(0.0f, 1.0f) * vars->scale;
        pos[1] = m->position.y + rand_range_signed_us(0.0f, 1.0f) * vars->scale;
        pos[2] = m->position.z + rand_range_signed_us(0.0f, 1.0f) * vars->scale;
        spd = rand_range_us(NTSC_FRAME_TIME, 0.0333333351f) * vars->scale;
        ang = rand_range_signed_us(0.0f, DEG_TO_RAD(80.0f));
        dir_from_angles_us(v, spd, angle_add_us(yaw, rand_range_signed_us(0.0f, DEG_TO_RAD(90.0f))), ang);
        vec_add_ab(v, v, off);
        {
            struct Particle *q10 = particle_spawn_smoke_us(pos, 0.0f, 1.0f, 1.01f, vars->scale * 1.5f * 210000.0f, sgn, v, 0x7F60A0FF, 0);
            if (q10) {
                SmokeData *sub = &q10->data.smoke;
                n = rand_int_us(40, 70);
                q10->draw_range = 0xF4;
                q10->timer = (n);
                sub->state = 3;
                n = rand_int_us(1, 10);
                sub->alpha = 0x40;
                sub->drift.w = (f32)((n));
                sub->fade_frames = q10->timer;
            }
        }
    }
}
/* localdecomp:end func_L04_00325358 */
