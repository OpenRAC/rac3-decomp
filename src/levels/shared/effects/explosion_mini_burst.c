#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_07.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"

typedef int Q128_34B180 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_34B180;
typedef struct {
    s16 f0, f2, f4;
    u8 pad6[2];
    f32 f8, fC, f10, f14;
    s32 f18, f1C, f20, f24, f28, f2C, f30, f34, f38;
} MiniExplosionVars;
typedef struct {
    u8 pad0[0x10];
    f32 x, y, z;
    u8 pad1C[0x68 - 0x1C];
    MiniExplosionVars *v;
    u8 pad6C[0xC0 - 0x6C];
    V4_34B180 q0;
    V4_34B180 q1;
} MiniExplosionMoby;
typedef struct { f32 x, y; u8 pad[0x458]; } MiniExplosionViewXY;

/* localdecomp:start func_L07_0034B180 */
#include "vu0.h"


__asm__(".extern D_L07_001D66B0, 16");
extern u8 zero_vector;

extern MiniExplosionViewXY annihilation_camera[];
extern s32 current_view_index;
extern u8 *particle_texture_lists_l07[];
extern u8 *burst_textures[];
__asm__(".extern D_L07_001DD508, 4");
extern f32 explosion_mini_flame_start_size;
__asm__(".extern D_L07_001DD50C, 4");
extern f32 explosion_mini_flame_end_size;
__asm__(".extern D_L07_001DD510, 4");
extern s32 explosion_mini_flame_life_frames;

extern f32 fast_atan2(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, s32, f32);
extern u8 *particle_spawn_sprite(void *, void *, s32, u32, s32, s32, s32, f32, f32, f32, s32);
extern void vec_scale(void *, void *, f32);
extern void quaternion_from_axis_angle(void *, void *, f32);
extern void quat_rotate_vec(void *, void *, void *);
extern u8 *particle_spawn_glare(void *, void *, s32, f32);
extern void explosion_dome_spawn(f32, void *, void *, void *, s32, u8, u8, u8, u8);
extern void blast_pieces_spawn(void *, void *, void *, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32, f32, f32, f32);
extern u8 *particle_spawn_smoke(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern void dir_from_angles(void *, f32, f32, f32);

/* Emits all the particles of a small explosion once: flames, three kinds of thrown sprites aimed
   around the direction of the camera, glares, smoke and optionally a dome. Counts and size come
   from the moby's pvars. */
void explosion_mini_burst(u8 *mb)
{
    MiniExplosionMoby *m = (MiniExplosionMoby *)mb;
    MiniExplosionVars *v = m->v;
    V4_34B180 pos, vel, tmp;
    u8 *particle;
    f32 start_size, end_size, heading, speed;

    start_size = explosion_mini_flame_start_size * v->f14 * 210000.0f;
    end_size = explosion_mini_flame_end_size * v->f14 * 210000.0f;
    particle = particle_spawn_flame(&m->x, &zero_vector, (explosion_mini_flame_life_frames * 5 + 2) / 6,
                           0x388EF7, 0, 0x64, 0, start_size, end_size, 0, 0.0f);
    if (particle != 0) {
        particle[2] = burst_textures[0][0];
    }
    particle = particle_spawn_flame(&m->x, &zero_vector, (explosion_mini_flame_life_frames * 5 + 2) / 6,
                           0xF76300, 0, 0x64, 0, start_size, end_size, 0, 0.0f);
    if (particle != 0) {
        particle[2] = burst_textures[0][0];
    }
    {
        s32 j;
        for (j = 0; j < 2; j++) {
            particle = particle_spawn_flame(&m->x, &zero_vector, (explosion_mini_flame_life_frames * 5 + 2) / 6,
                                   0xF78E38, 0, 0x7F, 0, start_size, end_size, 0, 0.0f);
            if (particle != 0) {
                particle[2] = particle_texture_lists_l07[0x5C][5];
            }
        }
    }
    {
        s32 j;
        for (j = 0; j < 2; j++) {
            particle = particle_spawn_flame(&m->x, &zero_vector, (explosion_mini_flame_life_frames * 5 + 2) / 6,
                                   0xF78E38, 0, 0x7F, 0, start_size, end_size, 0, 0.0f);
            if (particle != 0) {
                particle[2] = particle_texture_lists_l07[0x5C][6];
            }
        }
    }
    {
        s32 i, n, r;
        f32 camera_yaw, heading, mag;
        u8 *rr;
        for (i = 0; i < v->f20; i++) {
            MiniExplosionViewXY *cameras = annihilation_camera;
            MiniExplosionViewXY *camera = &cameras[current_view_index];
            camera_yaw = fast_atan2(camera->x - m->x, camera->y - m->y);
            r = (s32)rand_range_signed(2.0f, 5.0f);
            n = rand_int(30, 50);
            pos.x = m->x + rand_range_signed(0.0f, 0.1f) * v->f14;
            pos.y = m->y + rand_range_signed(0.0f, 0.1f) * v->f14;
            pos.z = m->z + rand_range_signed(0.0f, 0.1f) * v->f14;
            speed = rand_range(0.6f, 1.0f) * v->f14;
            mag = rand_range(9.0f, 12.0f) * v->f14;
            heading = angle_add(camera_yaw, rand_range_signed(0.0f, 1.3962634f));
            mag = mag * 0.020000001f;
            vel.x = fast_cos(heading) * mag;
            vel.y = fast_sin(heading) * mag;
            vel.z = 0.0f;
            mag = rand_range(0.0f, 12.0f) * v->f14;
            vel.z = mag * 0.020000001f;
            particle_spawn_sprite(&pos, &vel, (n * 5 + 2) / 6, 0xFF7F40,
                              r, 0x7F, 0x7F, speed * 210000.0f, v->f14 * 0.01f * 210000.0f, 0.0058400002f, 1);
            speed *= 6.0f;
            rr = particle_spawn_sprite(&pos, &vel, (n * 5 + 2) / 6, 0xFF2000,
                                   -(r * 2), 0x30, 0x30, speed * 210000.0f,
                                   v->f14 * 0.02f * 210000.0f, 0.0058400002f, 0);
            if (rr != 0) {
                rr[2] = particle_texture_lists_l07[0x35][0];
            }
        }
    }
    {
        s32 i, n, r;
        f32 camera_yaw, heading, mag;
        for (i = 0; i < v->f24; i++) {
            MiniExplosionViewXY *cameras = annihilation_camera;
            MiniExplosionViewXY *camera = &cameras[current_view_index];
            camera_yaw = fast_atan2(camera->x - m->x, camera->y - m->y);
            r = (s32)rand_range_signed(2.0f, 5.0f);
            n = rand_int(30, 50);
            pos.x = m->x + rand_range_signed(0.0f, 0.1f) * v->f14;
            pos.y = m->y + rand_range_signed(0.0f, 0.1f) * v->f14;
            pos.z = m->z + rand_range_signed(0.0f, 0.1f) * v->f14;
            speed = rand_range(0.75f, 1.5f) * v->f14;
            mag = rand_range(9.0f, 12.0f) * v->f14;
            heading = angle_add(camera_yaw, rand_range_signed(0.0f, 1.3962634f));
            mag = mag * 0.020000001f;
            vel.x = fast_cos(heading) * mag;
            vel.y = fast_sin(heading) * mag;
            vel.z = 0.0f;
            mag = rand_range(0.0f, 12.0f) * v->f14;
            vel.z = mag * 0.020000001f;
            particle_spawn_sprite(&pos, &vel, (n * 5 + 2) / 6, 0xFF8F00,
                              r, 0x7F, 0x7F, speed * 210000.0f, v->f14 * 0.01f * 210000.0f, 0.0058400002f, 5);
        }
    }
    {
        s32 i, n, r;
        f32 camera_yaw, heading, mag;
        for (i = 0; i < v->f28; i++) {
            MiniExplosionViewXY *cameras = annihilation_camera;
            MiniExplosionViewXY *camera = &cameras[current_view_index];
            camera_yaw = fast_atan2(camera->x - m->x, camera->y - m->y);
            r = (s32)rand_range_signed(2.0f, 5.0f);
            n = rand_int(30, 50);
            pos.x = m->x + rand_range_signed(0.0f, 0.1f) * v->f14;
            pos.y = m->y + rand_range_signed(0.0f, 0.1f) * v->f14;
            pos.z = m->z + rand_range_signed(0.0f, 0.1f) * v->f14;
            speed = rand_range(0.6f, 1.0f) * v->f14;
            mag = rand_range(9.0f, 12.0f) * v->f14;
            heading = angle_add(camera_yaw, rand_range_signed(0.0f, 1.3962634f));
            mag = mag * 0.020000001f;
            vel.x = fast_cos(heading) * mag;
            vel.y = fast_sin(heading) * mag;
            vel.z = 0.0f;
            mag = rand_range(0.0f, 12.0f) * v->f14;
            vel.z = mag * 0.020000001f;
            particle_spawn_sprite(&pos, &vel, (n * 5 + 2) / 6, 0xFF6430,
                              r, 0x7F, 0x7F, speed * 210000.0f, v->f14 * 2100.0f, 0.0058400002f, 3);
        }
    }
    {
        s32 i;
        f32 speed, qa, qb;
        for (i = 0; i < v->f30; i++) {
            u8 *rr;
            speed = rand_range(15.0f, 20.0f) * v->f14;
            vec_scale(&pos, &m->q0, speed * 0.020000001f);
            qa = rand_range_signed(0.2617994f, 1.3962634f);
            qb = rand_range_signed(0.2617994f, 1.3962634f);
            quaternion_from_axis_angle(&tmp, &m->q1, qa);
            quat_rotate_vec(&vel, &pos, &tmp);
            quaternion_from_axis_angle(&tmp, &m->q0, qb);
            quat_rotate_vec(&vel, &vel, &tmp);
            particle_spawn_glare(&m->x, &vel, (rand_int(20, 35) * 5 + 2) / 6,
                              0.0058400002f);
        }
    }
    if (v->f34 != 0) {
        *(Q128_34B180 *)&vel = 0;
        vel.z = v->f14 * 8.0f * 0.020000001f;
        pos = vel;
        explosion_dome_spawn(v->f14 * 3.5f, mb, &m->x, &pos, 0xD,
                          0, 0, 0xFF, 0x28);
    }
    {
        s32 i, r;
        f32 speed, tilt, angle;

        r = 1;
        blast_pieces_spawn(mb, &zero_vector, &m->x, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f,
                          -1, 0, 0, -1, 0, 0x1010001, 9.0f, 0.0f, v->f14 * 20.0f);
        {
            MiniExplosionViewXY *cameras = annihilation_camera;
            MiniExplosionViewXY *camera = &cameras[current_view_index];
            heading = fast_atan2(camera->x - m->x, camera->y - m->y);
        }
        for (i = 0; i < v->f2C; i++) {
            u8 *rr;
            r = -r;
            pos.x = m->x + rand_range_signed(0.0f, 1.0f) * v->f14;
            pos.y = m->y + rand_range_signed(0.0f, 1.0f) * v->f14;
            pos.z = m->z + rand_range_signed(0.0f, 1.0f) * v->f14;
            speed = rand_range(0.020000001f, 0.040000003f) * v->f14;
            tilt = rand_range_signed(0.0f, 1.3962634f);
            angle = angle_add(heading, rand_range_signed(0.0f, 1.5707964f));
            dir_from_angles(&vel, speed, angle, tilt);
            rr = particle_spawn_smoke(&pos, 0.0f, 1.0f, 1.01f, v->f14 * 1.5f * 210000.0f,
                                   r, &vel, 0x7FFFA060, 0);
            if (rr != 0) {
                u8 *q = rr + 0x20;
                *(s16 *)(rr + 0xA) = (rand_int(40, 70) * 5 + 2) / 6;
                rr[9] = 0x44;
                *(s32 *)(q + 4) = 3;
                *(f32 *)(q + 0x1C) = (rand_int(1, 10) * 5 + 2) / 6;
                q[0xA] = 0x40;
                q[0xB] = rr[0xA];
            }
        }
    }
}
/* localdecomp:end func_L07_0034B180 */
