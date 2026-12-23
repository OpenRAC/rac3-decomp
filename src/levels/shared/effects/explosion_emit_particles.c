#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L04_00325C08 */
__asm__(".extern D_L04_001DC7B0, 4");
__asm__(".extern D_L04_001DC7A8, 4");
__asm__(".extern D_L04_001DC7AC, 4");
typedef int u128_00325C08 __attribute__((mode(TI)));
extern s32 explosion_flame_life_frames;
extern f32 explosion_flame_start_size;
extern f32 explosion_flame_end_size;
typedef struct {
    f32 x, y, z, w;
    u8 pad10[0x460 - 0x10];
} ExplosionViewCamera;
extern s32 current_view_index;
extern ExplosionViewCamera camera_transform_marcadia[];
extern u8 zero_vector[2];
extern u8 *burst_textures[];
extern u8 *particle_type_textures[];
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern u8 *particle_spawn_sprite(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern u8 *particle_spawn_glare(void *, void *, s32, f32);
extern void explosion_dome_spawn(void *, void *, void *, s32, s32, s32, s32, s32, f32);
extern void blast_pieces_spawn(void *, void *, void *, f32, f32, s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern u8 *particle_spawn_smoke(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern f32 fast_atan2(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_scale(void *, void *, f32);
extern void quaternion_from_axis_angle(void *, void *, f32);
extern void quat_rotate_vec(void *, void *, void *);
extern void dir_from_angles(void *, f32, f32, f32);
/* Emits all the particles of an explosion moby once: flames, three bursts of thrown sprites,
   sparks along the moby's axes, smoke, the blast pieces and, if the pvar asks for it, the dome.
   Counts and the size scale come from the moby's pvars; off is added to every velocity (the
   motion of whatever carries it). */
void explosion_emit_particles(u8 *moby, void *basis, f32 *carry, f32 blast_size) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 pos[4] __attribute__((aligned(16)));
    f32 v[4] __attribute__((aligned(16)));
    f32 w[4] __attribute__((aligned(16)));
    f32 fa, fb, scale;
    f32 ang, spd, up, yaw;
    s32 i, j, k, n, rs, sgn;
    u8 *p;
    u8 *q;
    ExplosionViewCamera *pl;

    scale = *(f32 *)(pvars + 0x14);
    fa = explosion_flame_start_size * scale * 210000.0f;
    fb = explosion_flame_end_size * scale * 210000.0f;
    {
        q = particle_spawn_flame(moby + 0x10, carry, (explosion_flame_life_frames * 5 + 2) / 6, 0x388EF7, 0, 100, 0, fa, fb, 0.0f, 0);
        if (q) {
            q[2] = *burst_textures[0];
            q[9] = 0xF0;
        }
    }
    {
        q = particle_spawn_flame(moby + 0x10, carry, (explosion_flame_life_frames * 5 + 2) / 6, 0x63F7, 0, 100, 0, fa, fb, 0.0f, 0);
        if (q) {
            q[2] = *burst_textures[0];
            q[9] = 0xF0;
        }
    }
    for (j = 0; j < 2; j++) {
        {
            q = particle_spawn_flame(moby + 0x10, carry, (explosion_flame_life_frames * 5 + 2) / 6, 0x388EF7, 0, 0x7F, 0, fa, fb, 0.0f, 0);
            if (q) {
                q[2] = particle_type_textures[0x170 / 4][5];
                q[9] = 0xF0;
            }
        }
    }
    for (j = 0; j < 2; j++) {
        {
            q = particle_spawn_flame(moby + 0x10, carry, (explosion_flame_life_frames * 5 + 2) / 6, 0x388EF7, 0, 0x7F, 0, fa, fb, 0.0f, 0);
            if (q) {
                q[2] = particle_type_textures[0x170 / 4][6];
                q[9] = 0xF0;
            }
        }
    }

    /* burst type 1 (count at +0x20): two particles per round */
    for (i = 0; i < *(s32 *)(pvars + 0x20); i++) {
        f32 ang, spd, ang2;
        ExplosionViewCamera *base = camera_transform_marcadia;
        ExplosionViewCamera *pl = &base[current_view_index];
        ang = fast_atan2(pl->x - *(f32 *)(moby + 0x10), pl->y - *(f32 *)(moby + 0x14));
        rs = (s32)rand_range_signed(2.0f, 5.0f);
        n = rand_int(30, 50);
        pos[0] = *(f32 *)(moby + 0x10) + rand_range_signed(0.0f, 0.1f) * *(f32 *)(pvars + 0x14);
        pos[1] = *(f32 *)(moby + 0x14) + rand_range_signed(0.0f, 0.1f) * *(f32 *)(pvars + 0x14);
        pos[2] = *(f32 *)(moby + 0x18) + rand_range_signed(0.0f, 0.1f) * *(f32 *)(pvars + 0x14);
        up = rand_range(0.6f, 1.0f) * *(f32 *)(pvars + 0x14);
        spd = rand_range(9.0f, 12.0f) * *(f32 *)(pvars + 0x14);
        ang2 = angle_add(ang, rand_range_signed(0.0f, 1.3962634f));
        spd = spd * 0.020000001f;
        v[0] = fast_cos(ang2) * spd;
        v[1] = fast_sin(ang2) * spd;
        v[2] = 0.0f;
        spd = rand_range(0.0f, 12.0f) * *(f32 *)(pvars + 0x14);
        v[2] = spd * 0.020000001f;
        vec_add_ab(v, v, carry);
        {
            p = particle_spawn_sprite(pos, v, (n * 5 + 2) / 6, 0x407FFF, rs, 0x7F, 0x7F, up * 210000.0f, *(f32 *)(pvars + 0x14) * 0.01f * 210000.0f, 0.00584f, 1);
            if (p) {
                p[9] = 0xF4;
            }
        }
        {
            p = particle_spawn_sprite(pos, v, (n * 5 + 2) / 6, 0x20FF, -(rs * 2), 0x30, 0x30, up * 6.0f * 210000.0f, *(f32 *)(pvars + 0x14) * 0.02f * 210000.0f, 0.00584f, 0);
            if (p) {
                p[2] = *particle_type_textures[0xD4 / 4];
                p[9] = 0xF4;
            }
        }
    }

    /* burst type 2 (count at +0x24) */
    for (i = 0; i < *(s32 *)(pvars + 0x24); i++) {
        f32 ang, spd, ang2;
        ExplosionViewCamera *base = camera_transform_marcadia;
        ExplosionViewCamera *pl = &base[current_view_index];
        ang = fast_atan2(pl->x - *(f32 *)(moby + 0x10), pl->y - *(f32 *)(moby + 0x14));
        rs = (s32)rand_range_signed(2.0f, 5.0f);
        n = rand_int(30, 50);
        pos[0] = *(f32 *)(moby + 0x10) + rand_range_signed(0.0f, 0.1f) * *(f32 *)(pvars + 0x14);
        pos[1] = *(f32 *)(moby + 0x14) + rand_range_signed(0.0f, 0.1f) * *(f32 *)(pvars + 0x14);
        pos[2] = *(f32 *)(moby + 0x18) + rand_range_signed(0.0f, 0.1f) * *(f32 *)(pvars + 0x14);
        up = rand_range(0.75f, 1.5f) * *(f32 *)(pvars + 0x14);
        spd = rand_range(9.0f, 12.0f) * *(f32 *)(pvars + 0x14);
        ang2 = angle_add(ang, rand_range_signed(0.0f, 1.3962634f));
        spd = spd * 0.020000001f;
        v[0] = fast_cos(ang2) * spd;
        v[1] = fast_sin(ang2) * spd;
        v[2] = 0.0f;
        spd = rand_range(0.0f, 12.0f) * *(f32 *)(pvars + 0x14);
        v[2] = spd * 0.020000001f;
        vec_add_ab(v, v, carry);
        {
            u8 *q7 = particle_spawn_sprite(pos, v, (n * 5 + 2) / 6, 0x8FFF, rs, 0x7F, 0x7F, up * 210000.0f, *(f32 *)(pvars + 0x14) * 0.01f * 210000.0f, 0.00584f, 5);
            if (q7) {
                q7[9] = 0xF4;
            }
        }
    }

    /* burst type 3 (count at +0x28) */
    for (i = 0; i < *(s32 *)(pvars + 0x28); i++) {
        f32 ang, spd, ang2;
        ExplosionViewCamera *base = camera_transform_marcadia;
        ExplosionViewCamera *pl = &base[current_view_index];
        ang = fast_atan2(pl->x - *(f32 *)(moby + 0x10), pl->y - *(f32 *)(moby + 0x14));
        rs = (s32)rand_range_signed(2.0f, 5.0f);
        n = rand_int(30, 50);
        pos[0] = *(f32 *)(moby + 0x10) + rand_range_signed(0.0f, 0.1f) * *(f32 *)(pvars + 0x14);
        pos[1] = *(f32 *)(moby + 0x14) + rand_range_signed(0.0f, 0.1f) * *(f32 *)(pvars + 0x14);
        pos[2] = *(f32 *)(moby + 0x18) + rand_range_signed(0.0f, 0.1f) * *(f32 *)(pvars + 0x14);
        up = rand_range(0.6f, 1.0f) * *(f32 *)(pvars + 0x14);
        spd = rand_range(9.0f, 12.0f) * *(f32 *)(pvars + 0x14);
        ang2 = angle_add(ang, rand_range_signed(0.0f, 1.3962634f));
        spd = spd * 0.020000001f;
        v[0] = fast_cos(ang2) * spd;
        v[1] = fast_sin(ang2) * spd;
        v[2] = 0.0f;
        spd = rand_range(0.0f, 12.0f) * *(f32 *)(pvars + 0x14);
        v[2] = spd * 0.020000001f;
        vec_add_ab(v, v, carry);
        {
            u8 *q8 = particle_spawn_sprite(pos, v, (n * 5 + 2) / 6, 0x3064FF, rs, 0x7F, 0x7F, up * 210000.0f, *(f32 *)(pvars + 0x14) * 2100.0f, 0.00584f, 3);
            if (q8) {
                q8[9] = 0xF4;
            }
        }
    }

    /* burst type 4 (count at +0x30): sparks along the basis vectors at m+0xC0 / m+0xD0 */
    for (i = 0; i < *(s32 *)(pvars + 0x30); i++) {
        vec_scale(pos, moby + 0xC0, rand_range(15.0f, 20.0f) * *(f32 *)(pvars + 0x14) * 0.020000001f);
        ang = rand_range_signed(0.2617994f, 1.3962634f);
        spd = rand_range_signed(0.2617994f, 1.3962634f);
        quaternion_from_axis_angle(w, moby + 0xD0, ang);
        quat_rotate_vec(v, pos, w);
        quaternion_from_axis_angle(w, moby + 0xC0, spd);
        quat_rotate_vec(v, v, w);
        vec_add_ab(v, v, carry);
        n = rand_int(20, 35);
        {
            u8 *q9 = particle_spawn_glare(moby + 0x10, v, (n * 5 + 2) / 6, 0.00584f);
            if (q9) {
                q9[9] = 0xF4;
            }
        }
    }

    if (*(s32 *)(pvars + 0x34) != 0) {
        *(u128_00325C08 *)v = 0;
        v[2] = *(f32 *)(pvars + 0x14) * 8.0f * 0.020000001f;
        *(u128_00325C08 *)pos = *(u128_00325C08 *)v;
        vec_add_ab(pos, pos, carry);
        explosion_dome_spawn(moby, moby + 0x10, pos, 0xD, 0xFF, 0, 0, 0x28, *(f32 *)(pvars + 0x14) * 3.5f);
    }

    blast_pieces_spawn(moby, zero_vector, moby + 0x10, 0.0f, 0.0f, 0, 0, 0, 0.0f, 0.0f, 9.0f, 0.0f, blast_size * *(f32 *)(pvars + 0x14), -1, 0, 0, -1, 0, 0x1010001);

    sgn = 1;
    pl = &camera_transform_marcadia[current_view_index];
    yaw = fast_atan2(pl->x - *(f32 *)(moby + 0x10), pl->y - *(f32 *)(moby + 0x14));
    for (k = 0; k < *(s32 *)(pvars + 0x2C); k++) {
        sgn = -sgn;
        pos[0] = *(f32 *)(moby + 0x10) + rand_range_signed(0.0f, 1.0f) * *(f32 *)(pvars + 0x14);
        pos[1] = *(f32 *)(moby + 0x14) + rand_range_signed(0.0f, 1.0f) * *(f32 *)(pvars + 0x14);
        pos[2] = *(f32 *)(moby + 0x18) + rand_range_signed(0.0f, 1.0f) * *(f32 *)(pvars + 0x14);
        spd = rand_range(0.020000001f, 0.040000003f) * *(f32 *)(pvars + 0x14);
        ang = rand_range_signed(0.0f, 1.3962634f);
        dir_from_angles(v, spd, angle_add(yaw, rand_range_signed(0.0f, 1.5707964f)), ang);
        vec_add_ab(v, v, carry);
        {
            u8 *q10 = particle_spawn_smoke(pos, 0.0f, 1.0f, 1.01f, *(f32 *)(pvars + 0x14) * 1.5f * 210000.0f, sgn, v, 0x7F60A0FF, 0);
            if (q10) {
                u8 *sub = q10 + 0x20;
                n = rand_int(40, 70);
                q10[9] = 0xF4;
                *(s16 *)(q10 + 0xA) = (n * 5 + 2) / 6;
                *(s32 *)(sub + 4) = 3;
                n = rand_int(1, 10);
                sub[0xA] = 0x40;
                *(f32 *)(sub + 0x1C) = (f32)((n * 5 + 2) / 6);
                sub[0xB] = q10[0xA];
            }
        }
    }
}
/* localdecomp:end func_L04_00325C08 */
