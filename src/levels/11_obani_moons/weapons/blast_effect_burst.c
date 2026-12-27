#include "common.h"
#include "names/levels/data_11.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_11.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/obani_moons_records.h"
#include "structs/shared_collision_records.h"
#include "structs/vector.h"
#include "pvars/obani_moons.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L11_0034F5E0 */


__asm__(".extern D_L11_001D66B0, 16");
extern u8 zero_vector;
extern u8 camera_state[];
extern u8 *particle_texture_lists_obani[];
extern u8 *D_L11_0021E6C8[];
__asm__(".extern D_L11_001DD328, 4");
extern f32 blast_flame_start_size_obani;
__asm__(".extern D_L11_001DD32C, 4");
extern f32 blast_flame_end_size_obani;
__asm__(".extern D_L11_001DD330, 4");
extern s32 blast_flame_life_obani;

extern f32 fast_atan2(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, s32, f32);
extern struct BlastEffectBurstRecord *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern void vec_scale(void *, void *, f32);
extern void quaternion_from_axis_angle(void *, void *, f32);
extern void quat_rotate_vec(void *, void *, void *);
extern struct BlastEffectBurstRecord *particle_spawn_glare(void *, void *, s32, f32);
extern void explosion_dome_spawn(f32, void *, void *, void *, s32, u8, u8, u8, u8);
extern void blast_pieces_spawn(void *, void *, void *, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern struct BlastEffectBurstRecord *particle_spawn_smoke(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern void dir_from_angles(void *, f32, f32, f32);


/* Emits the opening burst of a blast effect moby: flame puffs, sprays of sprites and smoke
   thrown towards the camera's side, glares, an optional expanding dome and flying blast pieces,
   with counts, scale and color taken from its pvars. */
void blast_effect_burst(struct Moby *moby)
{
    struct Moby *m = moby;
    BlastEffectBurstBlastEffectVars *pvars = m->pvar;
    vu0_v4 pos, vel, tmp;
    u8 *r0;
    f32 fa, fb, heading, speed;

    fa = blast_flame_start_size_obani * pvars->unk_14 * 210000.0f;
    fb = blast_flame_end_size_obani * pvars->unk_14 * 210000.0f;
    r0 = particle_spawn_flame(&m->position.x, &zero_vector, (blast_flame_life_obani * 5 + 2) / 6,
                           pvars->color | 0x7F000000, 0, 0x64, 0, fa, fb, 0, 0.0f);
    if (r0 != 0) {
        r0[2] = D_L11_0021E6C8[0][0];
    }
    r0 = particle_spawn_flame(&m->position.x, &zero_vector, (blast_flame_life_obani * 5 + 2) / 6,
                           pvars->color, 0, 0x64, 0, fa, fb, 0, 0.0f);
    if (r0 != 0) {
        r0[2] = D_L11_0021E6C8[0][0];
    }
    {
        s32 j;
        for (j = 0; j < 2; j++) {
            r0 = particle_spawn_flame(&m->position.x, &zero_vector, (blast_flame_life_obani * 5 + 2) / 6,
                                   pvars->color | 0x7F000000, 0, 0x7F, 0, fa, fb, 0, 0.0f);
            if (r0 != 0) {
                r0[2] = particle_texture_lists_obani[0x5C][5];
            }
        }
    }
    {
        s32 j;
        for (j = 0; j < 2; j++) {
            r0 = particle_spawn_flame(&m->position.x, &zero_vector, (blast_flame_life_obani * 5 + 2) / 6,
                                   pvars->color | 0x7F000000, 0, 0x7F, 0, fa, fb, 0, 0.0f);
            if (r0 != 0) {
                r0[2] = particle_texture_lists_obani[0x5C][6];
            }
        }
    }
    {
        s32 i, n, r;
        f32 head, heading, mag;
        struct BlastEffectBurstRecord *rr;
        for (i = 0; i < pvars->unk_20; i++) {
            struct CameraStateRecord *hp = camera_state;
            head = fast_atan2(hp->unk_140 - m->position.x,
                                 hp->unk_144 - m->position.y);
            r = (s32)rand_range_signed(2.0f, 5.0f);
            n = rand_int(30, 50);
            pos.x = m->position.x + rand_range_signed(0.0f, 0.1f) * pvars->unk_14;
            pos.y = m->position.y + rand_range_signed(0.0f, 0.1f) * pvars->unk_14;
            pos.z = m->position.z + rand_range_signed(0.0f, 0.1f) * pvars->unk_14;
            speed = rand_range(0.6f, 1.0f) * pvars->unk_14;
            mag = rand_range(9.0f, 12.0f) * pvars->unk_14;
            heading = angle_add(head, rand_range_signed(0.0f, 1.3962634f));
            mag = mag * 0.020000001f;
            vel.x = fast_cos(heading) * mag;
            vel.y = fast_sin(heading) * mag;
            vel.z = 0.0f;
            mag = rand_range(0.0f, 12.0f) * pvars->unk_14;
            vel.z = mag * 0.020000001f;
            particle_spawn_sprite(&pos, &vel, (n * 5 + 2) / 6, pvars->color,
                              r, 0x7F, 0x7F, speed * 210000.0f, pvars->unk_14 * 0.01f * 210000.0f, 0.0058400002f, 1);
            speed *= 6.0f;
            rr = particle_spawn_sprite(&pos, &vel, (n * 5 + 2) / 6, pvars->color & 0xFFFFFF,
                                   -(r * 2), 0x30, 0x30, speed * 210000.0f,
                                   pvars->unk_14 * 0.02f * 210000.0f, 0.0058400002f, 0);
            if (rr != 0) {
                rr->unk_02 = particle_texture_lists_obani[0x35][0];
            }
        }
    }
    {
        s32 i, n, r;
        f32 head, heading, mag;
        for (i = 0; i < pvars->unk_24; i++) {
            struct CameraStateRecord *hp = camera_state;
            head = fast_atan2(hp->unk_140 - m->position.x,
                                 hp->unk_144 - m->position.y);
            r = (s32)rand_range_signed(2.0f, 5.0f);
            n = rand_int(30, 50);
            pos.x = m->position.x + rand_range_signed(0.0f, 0.1f) * pvars->unk_14;
            pos.y = m->position.y + rand_range_signed(0.0f, 0.1f) * pvars->unk_14;
            pos.z = m->position.z + rand_range_signed(0.0f, 0.1f) * pvars->unk_14;
            speed = rand_range(0.75f, 1.5f) * pvars->unk_14;
            mag = rand_range(9.0f, 12.0f) * pvars->unk_14;
            heading = angle_add(head, rand_range_signed(0.0f, 1.3962634f));
            mag = mag * 0.020000001f;
            vel.x = fast_cos(heading) * mag;
            vel.y = fast_sin(heading) * mag;
            vel.z = 0.0f;
            mag = rand_range(0.0f, 12.0f) * pvars->unk_14;
            vel.z = mag * 0.020000001f;
            particle_spawn_sprite(&pos, &vel, (n * 5 + 2) / 6, pvars->color & 0xFFFFFF,
                              r, 0x7F, 0x7F, speed * 210000.0f, pvars->unk_14 * 0.01f * 210000.0f, 0.0058400002f, 5);
        }
    }
    {
        s32 i, n, r;
        f32 head, heading, mag;
        for (i = 0; i < pvars->unk_28; i++) {
            struct CameraStateRecord *hp = camera_state;
            head = fast_atan2(hp->unk_140 - m->position.x,
                                 hp->unk_144 - m->position.y);
            r = (s32)rand_range_signed(2.0f, 5.0f);
            n = rand_int(30, 50);
            pos.x = m->position.x + rand_range_signed(0.0f, 0.1f) * pvars->unk_14;
            pos.y = m->position.y + rand_range_signed(0.0f, 0.1f) * pvars->unk_14;
            pos.z = m->position.z + rand_range_signed(0.0f, 0.1f) * pvars->unk_14;
            speed = rand_range(0.6f, 1.0f) * pvars->unk_14;
            mag = rand_range(9.0f, 12.0f) * pvars->unk_14;
            heading = angle_add(head, rand_range_signed(0.0f, 1.3962634f));
            mag = mag * 0.020000001f;
            vel.x = fast_cos(heading) * mag;
            vel.y = fast_sin(heading) * mag;
            vel.z = 0.0f;
            mag = rand_range(0.0f, 12.0f) * pvars->unk_14;
            vel.z = mag * 0.020000001f;
            particle_spawn_sprite(&pos, &vel, (n * 5 + 2) / 6, pvars->color & 0xFFFFFF,
                              r, 0x7F, 0x7F, speed * 210000.0f, pvars->unk_14 * 2100.0f, 0.0058400002f, 3);
        }
    }
    {
        s32 i;
        f32 speed, qa, qb;
        for (i = 0; i < pvars->unk_30; i++) {
            struct BlastEffectBurstRecord *rr;
            speed = rand_range(15.0f, 20.0f) * pvars->unk_14;
            vec_scale(&pos, &m->matrix[0], speed * 0.020000001f);
            qa = rand_range_signed(0.2617994f, 1.3962634f);
            qb = rand_range_signed(0.2617994f, 1.3962634f);
            quaternion_from_axis_angle(&tmp, &m->matrix[1], qa);
            quat_rotate_vec(&vel, &pos, &tmp);
            quaternion_from_axis_angle(&tmp, &m->matrix[0], qb);
            quat_rotate_vec(&vel, &vel, &tmp);
            rr = particle_spawn_glare(&m->position.x, &vel, (rand_int(20, 35) * 5 + 2) / 6,
                                   0.0058400002f);
            if (rr != 0) {
                s32 flag = pvars->color | 0x7F000000;
                rr->flag = flag;
                rr->flag2 = flag;
            }
        }
    }
    if (pvars->unk_34 != 0) {
        *(vu0_q *)&vel = 0;
        vel.z = pvars->unk_14 * 8.0f * 0.020000001f;
        pos = vel;
        explosion_dome_spawn(pvars->unk_14 * 3.5f, moby, &m->position.x, &pos, 0xD,
                          pvars->color, ((BlastEffectBurstPvars *)pvars)->unk_39, ((BlastEffectBurstPvars *)pvars)->unk_3A, 0x2D);
    }
    {
        s32 i, r;
        f32 speed, tilt, angle;

        r = 1;
        blast_pieces_spawn(moby, &zero_vector, &m->position.x, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f,
                          -1, 0, 0, -1, 0, 0x1010001, 9.0f, 0.0f, pvars->unk_14 * 20.0f);
        {
            struct CameraStateRecord *hp = camera_state;
            heading = fast_atan2(hp->unk_140 - m->position.x,
                                    hp->unk_144 - m->position.y);
        }
        for (i = 0; i < pvars->unk_2C; i++) {
            struct BlastEffectBurstRecord *rr;
            r = -r;
            pos.x = m->position.x + rand_range_signed(0.0f, 1.0f) * pvars->unk_14;
            pos.y = m->position.y + rand_range_signed(0.0f, 1.0f) * pvars->unk_14;
            pos.z = m->position.z + rand_range_signed(0.0f, 1.0f) * pvars->unk_14;
            speed = rand_range(0.020000001f, 0.040000003f) * pvars->unk_14;
            tilt = rand_range_signed(0.0f, 1.3962634f);
            angle = angle_add(heading, rand_range_signed(0.0f, 1.5707964f));
            dir_from_angles(&vel, speed, angle, tilt);
            rr = particle_spawn_smoke(&pos, 0.0f, 1.0f, 1.01f, pvars->unk_14 * 1.5f * 210000.0f,
                                   r, &vel, pvars->color | 0x7F0000, 0);
            if (rr != 0) {
                struct BlastEffectBurstRecord2 *q = rr->unk_20;
                rr->unk_0A = (rand_int(40, 70) * 5 + 2) / 6;
                rr->unk_09 = 0x44;
                q->unk_04 = 3;
                q->unk_1C = (rand_int(1, 10) * 5 + 2) / 6;
                q->unk_0A = 0x40;
                q->unk_0B = rr->unk_0A;
            }
        }
    }
}
/* localdecomp:end func_L11_0034F5E0 */

/* localdecomp:start func_L11_00350360 */
#include "vu0.h"
typedef struct {
    vu0_v4 pos[4];
    u32 col[4];
    Vec2f uv[4];
    u8 pad70[0x18];
    unsigned long tag;
} DistortionQuad;
extern vu0_v4 camera_position;
extern vu0_v4 billboard_quad_corners[];
extern u8 hero_gravity_down[];
extern void fx_quad_setup(void *, s32, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_multiply(void *, void *, void *);
extern void vec4_transform(void *, void *, void *);
extern void packet_set_gs_register(long, long);
extern void fx_quad_draw(void *, s32, s32);
extern void world_to_screen_uv(void *, f32 *, f32 *);
extern s32 rand_below(s32);

/* Draws a camera-facing textured quad at position, then draws it a second time sampling screen
   coordinates, which distorts what is behind it. size scales the quad, f13 moves it towards the
   camera, f14 rolls it and f16 is the random jitter of the sample points; with shrink_samples
   set they are pulled 80% of the way towards the center, which magnifies. */
void distortion_l11_quad_draw(vu0_v4 *position, s32 texture, s32 shrink_samples, f32 size, f32 camera_offset, f32 roll, f32 f15, f32 jitter)
{
    DistortionQuad quad;
    vu0_v4 v90, vA0, vB0, vC0, vD0, vE0, vF0;
    s32 i, j, k, m;
    char buf[16];

    fx_quad_setup(&quad, texture, 1, 0x80);
    quad.tag = 0x800000004AUL;
    vC0 = *position;
    quad.col[3] = 0x80808080;
    quad.col[2] = 0x80808080;
    quad.col[1] = 0x80808080;
    quad.col[0] = 0x80808080;
    quad.uv[0].x = 0; quad.uv[0].y = 0;
    quad.uv[1].x = 0; quad.uv[1].y = 1.0f;
    quad.uv[2].x = 1.0f; quad.uv[2].y = 0;
    quad.uv[3].x = 1.0f; quad.uv[3].y = 1.0f;
    vec_sub_ab(&v90, &camera_position, &vC0);
    vec_set_length(&v90, &v90, 1.0f);
    vec3_cross(&vA0, &v90, hero_gravity_down);
    vec_set_length(&vA0, &vA0, 1.0f);
    vec3_cross(&vB0, &vA0, &v90);
    if (roll != 0.0f) {
        *(vu0_q *)&vD0 = 0;
        vD0.x = roll;
        mat3_from_euler_vu0(&vE0, &vD0);
        matrix_multiply(&v90, &v90, &vE0);
    }
    vec_scale(&vD0, &v90, camera_offset);
    vec_add_ab(&vC0, &vC0, &vD0);
    for (i = 0; i < 4; i++) {
        vec_scale(&quad.pos[i], &billboard_quad_corners[i], size);
        vec4_transform(&quad.pos[i], &quad.pos[i], &v90);
    }
    packet_set_gs_register(0x47, 0x31001);
    fx_quad_draw(&quad, 0, 0);
    if (shrink_samples) {
        vE0 = quad.pos[0];
        for (j = 1; j < 4; j++) {
            vec_add_ba(&vE0, &vE0, &quad.pos[j]);
        }
        vec_scale(&vE0, &vE0, 0.25f);
        for (k = 0; k < 4; k++) {
            vec_sub_ba(&vF0, &quad.pos[k], &vE0);
            vec_scale(&vF0, &vF0, 0.8f);
            vec_add_ab(&vF0, &vE0, &vF0);
            world_to_screen_uv(&vF0, &quad.uv[k].x, &quad.uv[k].y);
            /* BUG: a random number below 1 is always 0, here and below. */
            if (rand_below(1) == 0) {
                f32 n = -jitter;
                quad.uv[k].x += rand_range(n, jitter);
                quad.uv[k].y += rand_range(n, jitter);
            }
            if (quad.uv[k].x > 1.0f) quad.uv[k].x = 1.0f; else if (quad.uv[k].x < 0.0f) quad.uv[k].x = 0.0f;
            if (quad.uv[k].y > 1.0f) quad.uv[k].y = 1.0f; else if (quad.uv[k].y < 0.0f) quad.uv[k].y = 0.0f;
        }
    } else {
        for (m = 0; m < 4; m++) {
            world_to_screen_uv(&quad.pos[m], &quad.uv[m].x, &quad.uv[m].y);
            if (rand_below(1) == 0) {
                f32 n = -jitter;
                quad.uv[m].x += rand_range(n, jitter);
                quad.uv[m].y += rand_range(n, jitter);
            }
            if (quad.uv[m].x > 1.0f) quad.uv[m].x = 1.0f; else if (quad.uv[m].x < 0.0f) quad.uv[m].x = 0.0f;
            if (quad.uv[m].y > 1.0f) quad.uv[m].y = 1.0f; else if (quad.uv[m].y < 0.0f) quad.uv[m].y = 0.0f;
        }
    }
    fx_quad_setup(&quad, -1, 1, 0x80);
    quad.tag = 0x8000000054UL;
    packet_set_gs_register(0x47, 0x33001);
    fx_quad_draw(&quad, 0, 0);
    packet_set_gs_register(0x47, 0x5360B);
}
/* localdecomp:end func_L11_00350360 */
