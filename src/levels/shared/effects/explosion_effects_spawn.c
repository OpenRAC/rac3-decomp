#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0053FC50 */
#include "vu0.h"

typedef struct {
    vu0_v4 pos;
    u8 pad10[0x10];
    f32 f20;
    u8 pad24[4];
    s32 w28;
    s32 w2C;
} ExplosionSpawnMpCamera;

extern ExplosionSpawnMpCamera mp_game_cameras[];
extern u8 zero_vector[] __attribute__((section(".sdata")));
extern u8 *particle_texture_table[];
extern s32 sphere_in_view_mp(void *, s32, f32);
extern f32 vec_distance(void *, void *);
extern void blast_fog_flash_start(void *, f32);
extern void spawn_explosion_effects_mp(void *, void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 rand_range_signed_mp(f32, f32);
extern f32 rand_range_mp(f32, f32);
extern f32 angle_add(f32, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern u8 *particle_spawn_smoke(void *, f32, f32, f32, s32, f32, void *, u32, s32);
extern s32 rand_int_mp(s32, s32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void gravity_up_at_mp(void *, void *, s32);
extern void vec_scale(void *, void *, f32);

/* Spawns the particles of a large explosion at a moby: shakes the camera when the spot is in
   view, then spawns smoke, fire and dark smoke around a point halfway to the camera. Detail
   levels 2 to 4 spawn fewer particles. */
void explosion_effects_spawn(u8 *moby, s32 unused, s32 detail) {
    vu0_v4 sphere;
    vu0_v4 to_camera;
    vu0_v4 burst_center;
    vu0_v4 p50;
    vu0_v4 v60;
    vu0_v4 p70;
    vu0_v4 p80;
    f32 camera_yaw;
    s32 count;
    s32 i;
    s32 j;
    s32 m;
    s32 spin;
    vu0_v4 *pos = (vu0_v4 *)(moby + 0x10);

    sphere = *pos;
    sphere.w = 2.0f;
    if (sphere_in_view_mp(&sphere, 0, 48.0f) == 1) {
        blast_fog_flash_start(*(void **)(moby + 0x68), vec_distance(pos, mp_game_cameras));
        mp_game_cameras[0].w28 = 0x21;
        mp_game_cameras[0].f20 = 0.1f;
        mp_game_cameras[0].w2C = 0;
    }
    spawn_explosion_effects_mp(moby, zero_vector, pos, 0, 0, 0, -1, 0,
                      0.0f, 0.0f, 0.0f, 0.0f, 9.0f, 0.0f, 20.0f, 0, -1, 0, 0x1010001);
    vec_sub_ba(&to_camera, mp_game_cameras, pos);
    vec_set_length(&to_camera, &to_camera, 0.5f);
    vec_add_ab(&burst_center, pos, &to_camera);
    *pos = burst_center;
    camera_yaw = fast_atan2(mp_game_cameras[0].pos.x - *(f32 *)(moby + 0x10),
                            mp_game_cameras[0].pos.y - *(f32 *)(moby + 0x14));

    count = 20;
    switch (detail) {
    case 2:
        count = 10;
        break;
    case 3:
        count = 5;
        break;
    case 4:
        count = 1;
        break;
    }
    spin = 1;
    for (i = 0; i < count; i++) {
        f32 a;
        f32 b;
        u8 *q;
        p50.x = burst_center.x + rand_range_signed_mp(0.0f, 1.0f);
        spin = -spin;
        p50.y = burst_center.y + rand_range_signed_mp(0.0f, 1.0f);
        p50.z = burst_center.z + rand_range_signed_mp(0.0f, 1.0f);
        a = rand_range_mp(0.020000001f, 0.040000003f);
        b = rand_range_signed_mp(0.0f, 1.3962634f);
        dir_from_angles(&v60, a, angle_add(camera_yaw, rand_range_signed_mp(0.0f, 1.5707964f)), b);
        q = particle_spawn_smoke(&p50, 0.0f, 1.0f, 1.01f, spin, 315000.0f, &v60, 0x7F60A0FF, 1);
        if (q != 0) {
            s32 r;
            u8 *data;
            r = rand_int_mp(0x28, 0x46);
            q[9] = 0x44;
            *(s16 *)(q + 0xA) = (r * 5 + 2) / 6;
            data = q + 0x20;
            *(s32 *)(data + 4) = 3;
            r = rand_int_mp(1, 10);
            data[0xA] = 0x40;
            *(f32 *)(data + 0x1C) = (r * 5 + 2) / 6;
            data[0xB] = q[0xA];
        }
    }

    count = 32;
    switch (detail) {
    case 2:
        count = 16;
        break;
    case 3:
        count = 8;
        break;
    case 4:
        count = 2;
        break;
    }
    for (j = 0; j < count; j++) {
        s32 k;
        s32 col;
        s32 r;
        f32 sz;
        f32 big;
        f32 sp;
        f32 yaw;
        u8 *q;
        k = rand_range_signed_mp(2.0f, 5.0f);
        r = rand_int_mp(0x32, 0x50);
        p50.x = burst_center.x + rand_range_signed_mp(0.0f, 0.1f);
        p50.y = burst_center.y + rand_range_signed_mp(0.0f, 0.1f);
        p50.z = burst_center.z + rand_range_signed_mp(0.0f, 0.1f);
        sz = rand_range_mp(0.35f, 0.75f);
        sp = rand_range_mp(4.0f, 8.0f);
        yaw = angle_add(camera_yaw, rand_range_signed_mp(0.0f, 1.3962634f));
        sp *= 0.020000001f;
        big = sz * 210000.0f;
        v60.x = fast_cos(yaw) * sp;
        v60.y = fast_sin(yaw) * sp;
        v60.z = 0.0f;
        v60.z = rand_range_mp(0.0f, 12.0f) * 0.020000001f;
        col = (r * 5 + 2) / 6;
        particle_spawn_flame(&p50, &v60, col, 0x7F7F7F, k, 0x7F, 0x7F, big, 2100.0f, 0.00584f, 1);
        p70.x = p50.x + rand_range_signed_mp(0.0f, 0.01f);
        p70.y = p50.y + rand_range_signed_mp(0.0f, 0.01f);
        p70.z = p50.z + rand_range_signed_mp(0.0f, 0.01f);
        particle_spawn_flame(&p70, &v60, col, 0x7F7F7F, -k, 0x7F, 0x7F, big, 2100.0f, 0.00584f, 1);
        k *= 2;
        sz *= 6.0f;
        q = particle_spawn_flame(&p50, &v60, col, 0x202080, -k, 0x30, 0x30, sz * 210000.0f, 4200.0f, 0.00584f, 1);
        if (q != 0) {
            q[2] = *particle_texture_table[0x35];
        }
    }

    vec_sub_ba(&p50, mp_game_cameras, &burst_center);
    vec_set_length(&p50, &p50, 1.0f);
    vec_add_ab(&burst_center, &burst_center, &p50);

    count = 20;
    switch (detail) {
    case 2:
        count = 10;
        break;
    case 3:
        count = 5;
        break;
    case 4:
        count = 1;
        break;
    }
    for (m = 0; m < count; m++) {
        s32 k;
        s32 r;
        f32 sz;
        u8 *q;
        gravity_up_at_mp(&p70, &p70, 0);
        vec_scale(&v60, &p70, -(rand_range_mp(0.2f, 3.0f) * 0.020000001f));
        r = (rand_int_mp(0x5A, 0xB4) * 5 + 2) / 6;
        k = rand_range_signed_mp(1.0f, 2.0f);
        sz = rand_range_mp(0.5f, 1.5f) * 210000.0f;
        p80.x = burst_center.x + rand_range_signed_mp(0.0f, 0.75f);
        p80.y = burst_center.y + rand_range_signed_mp(0.0f, 0.75f);
        p80.z = burst_center.z + rand_range_signed_mp(0.0f, 0.75f);
        q = particle_spawn_smoke(&p80, 0.0f, 1.0f, 1.01f, k, sz, &v60, 0x7F202020, 1);
        if (q != 0) {
            u8 *data;
            *(s16 *)(q + 0xA) = r;
            q[3] = 0x44;
            q[9] = 0x44;
            data = q + 0x20;
            k = rand_int_mp(7, 0xF);
            *(s32 *)(data + 4) = 3;
            data[0xA] = 0x7F;
            *(f32 *)(data + 0x1C) = (k * 5 + 2) / 6;
            data[0xB] = q[0xA];
        }
    }
}
/* localdecomp:end func_L39_0053FC50 */

/* localdecomp:start func_L39_00540570 */
typedef struct {
    vu0_v4 v[4];
    u32 col[4];
    f32 uv[4][2];
    unsigned long u70;
    unsigned long u78;
    unsigned long u80;
    unsigned long gif;
} ExplosionFlashQuadPacket;
typedef struct {
    f32 ang[6];
    u8 pad18[4];
    s16 h1C;
    s16 h1E;
    f32 f20;
    f32 f24;
    s16 h28;
    s16 h2A;
    f32 f2C;
    f32 f30;
    s16 h34;
    s16 h36;
    f32 f38;
    f32 f3C;
} ExplosionL39FlashVars;
extern vu0_v4 explosion_flash_quad_corners_mp[4];
extern f32 vec_length(void *);
extern f32 vec3_dot(void *, void *);
extern void quaternion_from_axis_angle(void *, void *, f32);
extern void quat_rotate_vec(void *, void *, void *);
extern void fx_quad_setup(void *, s32, s32, s32);
extern void vec4_transform(void *, void *, void *);
extern void fx_quad_draw(void *, s32, s32);
extern f32 scalar_cubic(f32, f32, f32, f32, f32);
extern void vec3_cross(void *, void *, void *);
extern s32 timer_tick_short(void *);
extern void world_to_screen(f32 *, void *);
extern void vec_rotate_axis(void *, void *, void *, f32);

/* Returns the value a fraction t of the way from a to b. */
static __inline__ f32 lerp_00540570(f32 from, f32 to, f32 fraction) {
    return from + (to - from) * fraction;
}

/* Draw callback of an explosion flash: draws layered quads that spin and change size, a lens
   flare when the point is on screen, and a last quad just in front of the camera while its
   counter is set. */
void explosion_l39_flash_draw(u8 *moby) {
    ExplosionFlashQuadPacket quad;
    vu0_v4 axes[4];
    vu0_v4 view_dir;
    vu0_v4 r;
    vu0_v4 camera_axes[4];
    vu0_v4 cam;
    vu0_v4 t2;
    ExplosionL39FlashVars *pvars;
    f32 distance;
    f32 near_fade;
    f32 dot;
    f32 size;
    f32 t;
    f32 k;
    f32 c;
    s32 color;
    s32 a;
    s32 i;

    vec_sub_ab(&view_dir, moby + 0x10, mp_game_cameras);
    pvars = *(ExplosionL39FlashVars **)(moby + 0x68);
    distance = vec_length(&view_dir);
    if (distance != 0.0f) {
        vec_scale(&view_dir, &view_dir, 1.0f / distance);
    }
    near_fade = 1.0f;
    if (distance < 11.0f) {
        if (distance <= 7.0f) {
            near_fade = 0.0f;
        } else {
            near_fade = (distance - 7.0f) * 0.25f;
        }
    }
    dot = vec3_dot(&view_dir, moby + 0xC0);
    t = pvars->h1C * pvars->f20;
    size = lerp_00540570(20.0f, 2.0f, t);
    if (pvars->h1C < pvars->h28) {
        c = pvars->h1C * pvars->f2C;
        color = (s32)(c * 60.0f * dot * dot) << 24;
    } else {
        color = (s32)(dot * 60.0f * dot) << 24;
    }
    /* 1 */
    if (fabs_asm(pvars->ang[0]) > 1e-5f) {
        quaternion_from_axis_angle(&r, moby + 0xC0, pvars->ang[0]);
        quat_rotate_vec(&axes[1], moby + 0xD0, &r);
        quat_rotate_vec(&axes[2], moby + 0xE0, &r);
    } else {
        axes[1] = *(vu0_v4 *)(moby + 0xD0);
        axes[2] = *(vu0_v4 *)(moby + 0xE0);
    }
    axes[3] = *(vu0_v4 *)(moby + 0x10);
    vec_scale(&axes[0], moby + 0xC0, size);
    vec_scale(&axes[1], &axes[1], size);
    vec_scale(&axes[2], &axes[2], size);
    axes[0].w = axes[1].w = axes[2].w = 0.0f;
    axes[3].w = 1.0f;
    fx_quad_setup(&quad, 0x38, 1, 0x80);
    quad.col[3] = color | 0x7F7F7F;
    quad.col[2] = color | 0x7F7F7F;
    quad.col[1] = color | 0x7F7F7F;
    quad.col[0] = color | 0x7F7F7F;
    quad.uv[0][0] = 0.0f;
    quad.uv[0][1] = 0.0f;
    quad.uv[1][0] = 0.0f;
    quad.uv[1][1] = 1.0f;
    quad.uv[2][0] = 1.0f;
    quad.uv[2][1] = 0.0f;
    quad.uv[3][0] = 1.0f;
    quad.uv[3][1] = 1.0f;
    {
        s32 j;
        for (j = 0; j < 4; j++) {
            vec4_transform(&quad.v[j], &explosion_flash_quad_corners_mp[j], axes);
        }
    }
    fx_quad_draw(&quad, 0, 0);
    /* 2 */
    if (fabs_asm(pvars->ang[0]) > 1e-5f) {
        quaternion_from_axis_angle(&r, moby + 0xC0, -pvars->ang[0]);
        quat_rotate_vec(&axes[1], moby + 0xD0, &r);
        quat_rotate_vec(&axes[2], moby + 0xE0, &r);
    } else {
        axes[1] = *(vu0_v4 *)(moby + 0xD0);
        axes[2] = *(vu0_v4 *)(moby + 0xE0);
    }
    axes[3] = *(vu0_v4 *)(moby + 0x10);
    vec_scale(&axes[0], moby + 0xC0, size);
    vec_scale(&axes[1], &axes[1], size);
    vec_scale(&axes[2], &axes[2], size);
    axes[0].w = axes[1].w = axes[2].w = 0.0f;
    axes[3].w = 1.0f;
    {
        s32 j;
        for (j = 0; j < 4; j++) {
            vec4_transform(&quad.v[j], &explosion_flash_quad_corners_mp[j], axes);
        }
    }
    fx_quad_draw(&quad, 0, 0);
    t = pvars->h1E * pvars->f24;
    size = lerp_00540570(4.0f, 1.0f, t);
    if (pvars->h1E < pvars->h2A) {
        c = scalar_cubic(1.0f, 0.0f, 1.0f, 2.0f, pvars->h1E * pvars->f30);
    } else {
        c = 1.0f;
    }
    color = (s32)(c * 255.0f * near_fade);
    a = (s32)(color * 0.2f) << 24;
    color <<= 24;
    quad.col[3] = a | 0xFFFFFF;
    quad.col[2] = a | 0xFFFFFF;
    quad.col[1] = a | 0xFFFFFF;
    quad.col[0] = a | 0xFFFFFF;
    /* 3 */
    if (fabs_asm(pvars->ang[1]) > 1e-5f) {
        quaternion_from_axis_angle(&r, moby + 0xC0, pvars->ang[1]);
        quat_rotate_vec(&axes[1], moby + 0xD0, &r);
        quat_rotate_vec(&axes[2], moby + 0xE0, &r);
    } else {
        axes[1] = *(vu0_v4 *)(moby + 0xD0);
        axes[2] = *(vu0_v4 *)(moby + 0xE0);
    }
    k = size * 1.5f;
    vec_scale(&axes[0], moby + 0xC0, k);
    vec_scale(&axes[1], &axes[1], k);
    vec_scale(&axes[2], &axes[2], k);
    axes[0].w = axes[1].w = axes[2].w = 0.0f;
    axes[3].w = 1.0f;
    {
        s32 j;
        for (j = 0; j < 4; j++) {
            vec4_transform(&quad.v[j], &explosion_flash_quad_corners_mp[j], axes);
        }
    }
    fx_quad_draw(&quad, 0, 0);
    a = (s32)(c * 255.0f * near_fade * 1.5f);
    if (a > 255) {
        a = 255;
    }
    fx_quad_setup(&quad, 0x39, 1, 0x80);
    camera_axes[3] = *(vu0_v4 *)(moby + 0x10);
    quad.col[3] = (a << 24) | 0xFFFFFF;
    quad.col[2] = (a << 24) | 0xFFFFFF;
    quad.col[1] = (a << 24) | 0xFFFFFF;
    quad.col[0] = (a << 24) | 0xFFFFFF;
    quad.uv[0][0] = 0.0f;
    quad.uv[0][1] = 0.0f;
    quad.uv[1][0] = 0.0f;
    quad.uv[1][1] = 1.0f;
    quad.uv[2][0] = 1.0f;
    quad.uv[2][1] = 0.0f;
    quad.uv[3][0] = 1.0f;
    quad.uv[3][1] = 1.0f;
    /* 4 */
    if (fabs_asm(pvars->ang[2]) > 1e-5f) {
        quaternion_from_axis_angle(&r, moby + 0xC0, pvars->ang[2]);
        quat_rotate_vec(&axes[1], moby + 0xD0, &r);
        quat_rotate_vec(&axes[2], moby + 0xE0, &r);
    } else {
        axes[1] = *(vu0_v4 *)(moby + 0xD0);
        axes[2] = *(vu0_v4 *)(moby + 0xE0);
    }
    k = size * 1.25f;
    vec_scale(&axes[0], moby + 0xC0, k);
    vec_scale(&axes[1], &axes[1], k);
    vec_scale(&axes[2], &axes[2], k);
    axes[0].w = axes[1].w = axes[2].w = 0.0f;
    axes[3].w = 1.0f;
    {
        s32 j;
        for (j = 0; j < 4; j++) {
            vec4_transform(&quad.v[j], &explosion_flash_quad_corners_mp[j], axes);
        }
    }
    fx_quad_draw(&quad, 0, 0);
    /* 5 */
    if (fabs_asm(pvars->ang[3]) > 1e-5f) {
        quaternion_from_axis_angle(&r, moby + 0xC0, pvars->ang[3]);
        quat_rotate_vec(&axes[1], moby + 0xD0, &r);
        quat_rotate_vec(&axes[2], moby + 0xE0, &r);
    } else {
        axes[1] = *(vu0_v4 *)(moby + 0xD0);
        axes[2] = *(vu0_v4 *)(moby + 0xE0);
    }
    axes[3] = *(vu0_v4 *)(moby + 0x10);
    vec_scale(&axes[0], moby + 0xC0, size);
    vec_scale(&axes[1], &axes[1], size);
    vec_scale(&axes[2], &axes[2], size);
    axes[0].w = axes[1].w = axes[2].w = 0.0f;
    axes[3].w = 1.0f;
    {
        s32 j;
        for (j = 0; j < 4; j++) {
            vec4_transform(&quad.v[j], &explosion_flash_quad_corners_mp[j], axes);
        }
    }
    fx_quad_draw(&quad, 0, 0);
    quad.col[3] = color | 0xFFFFFF;
    quad.col[2] = color | 0xFFFFFF;
    quad.col[1] = color | 0xFFFFFF;
    quad.col[0] = color | 0xFFFFFF;
    vec_sub_ab(&r, mp_game_cameras, moby + 0x10);
    vec_set_length(&r, &r, 0.25f);
    vec_add_ba(&axes[3], moby + 0x10, &r);
    {
        vu0_v4 *b = camera_axes;
        gravity_up_at_mp(&b[3], &cam, 1);
        vec_sub_ba(&b[0], mp_game_cameras, &axes[3]);
        vec_set_length(&b[0], &b[0], 1.0f);
        vec3_cross(&b[1], &b[0], &cam);
        vec_set_length(&b[1], &b[1], 1.0f);
        vec3_cross(&b[2], &b[1], &b[0]);
    }    /* 6 */
    if (fabs_asm(pvars->ang[4]) > 1e-5f) {
        quaternion_from_axis_angle(&t2, &camera_axes[0], pvars->ang[4]);
        quat_rotate_vec(&axes[1], &camera_axes[1], &t2);
        quat_rotate_vec(&axes[2], &camera_axes[2], &t2);
    } else {
        axes[1] = camera_axes[1];
        axes[2] = camera_axes[2];
    }
    vec_scale(&axes[0], &camera_axes[0], size);
    vec_scale(&axes[1], &axes[1], size);
    vec_scale(&axes[2], &axes[2], size);
    axes[0].w = axes[1].w = axes[2].w = 0.0f;
    axes[3].w = 1.0f;
    {
        s32 j;
        for (j = 0; j < 4; j++) {
            vec4_transform(&quad.v[j], &explosion_flash_quad_corners_mp[j], axes);
        }
    }
    fx_quad_draw(&quad, 0, 0);

    /* 7 */
    if (fabs_asm(pvars->ang[5]) > 1e-5f) {
        quaternion_from_axis_angle(&t2, &camera_axes[0], pvars->ang[5]);
        quat_rotate_vec(&axes[1], &camera_axes[1], &t2);
        quat_rotate_vec(&axes[2], &camera_axes[2], &t2);
    } else {
        axes[1] = camera_axes[1];
        axes[2] = camera_axes[2];
    }
    k = size * 0.75f;
    vec_scale(&axes[0], &camera_axes[0], k);
    vec_scale(&axes[1], &axes[1], k);
    vec_scale(&axes[2], &axes[2], k);
    axes[0].w = axes[1].w = axes[2].w = 0.0f;
    axes[3].w = 1.0f;
    {
        s32 j;
        for (j = 0; j < 4; j++) {
            vec4_transform(&quad.v[j], &explosion_flash_quad_corners_mp[j], axes);
        }
    }
    fx_quad_draw(&quad, 0, 0);

    a = (s32)((f32)((color >> 24) & 0xFF) * 0.2f) << 24;
    fx_quad_setup(&quad, 0x38, 1, 0x80);
    quad.col[3] = a | 0xFFFFFF;
    quad.col[2] = a | 0xFFFFFF;
    quad.col[1] = a | 0xFFFFFF;
    quad.col[0] = a | 0xFFFFFF;
    /* 8 */
    if (fabs_asm(pvars->ang[1]) > 1e-5f) {
        quaternion_from_axis_angle(&t2, &camera_axes[0], pvars->ang[1]);
        quat_rotate_vec(&axes[1], &camera_axes[1], &t2);
        quat_rotate_vec(&axes[2], &camera_axes[2], &t2);
    } else {
        axes[1] = camera_axes[1];
        axes[2] = camera_axes[2];
    }
    k = size * 1.5f;
    vec_scale(&axes[0], &camera_axes[0], k);
    vec_scale(&axes[1], &axes[1], k);
    vec_scale(&axes[2], &axes[2], k);
    axes[0].w = axes[1].w = axes[2].w = 0.0f;
    axes[3].w = 1.0f;
    {
        s32 j;
        for (j = 0; j < 4; j++) {
            vec4_transform(&quad.v[j], &explosion_flash_quad_corners_mp[j], axes);
        }
    }
    fx_quad_draw(&quad, 0, 0);
    if (timer_tick_short(&pvars->h36) == 0) {
        world_to_screen(&t2.x, moby + 0x10);
        if (28492.0f <= t2.x && t2.x <= 37082.0f && 28492.0f <= t2.y && t2.y <= 37082.0f) {
            vu0_v4 ax;
            f32 w[4];
            vu0_v4 off;
            vu0_v4 sd;
            vu0_v4 o;
            vu0_v4 o2;
            vu0_q pp;
            f32 one;
            f32 W;
            f32 iW;
            f32 rx;
            f32 ry;
            f32 u;
            f32 mn;
            t2.x -= 28492.0f;
            t2.y -= 28492.0f;
            one = 1.0f;
            W = 8590.0f;
            iW = 1.0f / 8590.0f;
            c = pvars->h36 * pvars->f38;
            color = (s32)(c * 64.0f) << 24;
            vec_rotate_axis(&ax, &cam, &view_dir, 0.7853982f);
            fx_quad_setup(&quad, 0xB, 1, 0x80);
            quad.u70 = 5;
            quad.uv[0][0] = 0.0f;
            quad.uv[0][1] = 1.0f;
            quad.uv[1][0] = 1.0f;
            quad.uv[1][1] = 1.0f;
            quad.uv[2][0] = 0.0f;
            quad.uv[2][1] = 0.0f;
            quad.uv[3][0] = 1.0f;
            quad.uv[3][1] = 0.0f;
            quad.col[1] = 0x104050;
            quad.col[0] = 0x104050;
            quad.col[3] = color | 0x104050;
            quad.col[2] = color | 0x104050;
            mn = t2.x < t2.y ? t2.x : t2.y;
            u = mn * iW;
            if (u < 0.5f) {
                w[3] = lerp_00540570(0.0f, one, u * 2.0f);
            } else {
                w[3] = lerp_00540570(one, 6.0f, (u - 0.5f) * 2.0f);
            }
            ry = W - t2.y;
            mn = t2.x < ry ? t2.x : ry;
            u = mn * iW;
            if (u < 0.5f) {
                w[2] = lerp_00540570(0.0f, 1.0f, u * 2.0f);
            } else {
                w[2] = lerp_00540570(1.0f, 6.0f, (u - 0.5f) * 2.0f);
            }
            rx = W - t2.x;
            mn = rx < ry ? rx : ry;
            u = mn * iW;
            if (u < 0.5f) {
                w[1] = lerp_00540570(0.0f, 1.0f, u * 2.0f);
            } else {
                w[1] = lerp_00540570(1.0f, 6.0f, (u - 0.5f) * 2.0f);
            }
            mn = rx < t2.y ? rx : t2.y;
            u = mn * iW;
            if (u < 0.5f) {
                w[0] = lerp_00540570(0.0f, 1.0f, u * 2.0f);
            } else {
                w[0] = lerp_00540570(1.0f, 6.0f, (u - 0.5f) * 2.0f);
            }
            vec_set_length(&off, &view_dir, 2.0f);
            for (i = 0; i < 4; i++) {
                vec_set_length(&ax, &ax, w[i]);
                vec3_cross(&sd, &view_dir, &ax);
                vec_set_length(&sd, &sd, 0.01f);
                vec_add_ba(&o, mp_game_cameras, &off);
                vec_sub_ba(&o2, &o, moby + 0x10);
                __asm__("lqc2 %0, %1" : "=j"(pp) : "m"(*(vu0_v4 *)(moby + 0x10)));
                vec_add_ba(&quad.v[0], &o, &sd);
                vec_sub_ab(&quad.v[1], &o, &sd);
                {
                    vu0_q qa, qr;
                    __asm__("lqc2 %0, %1" : "=j"(qa) : "m"(ax));
                    __asm__("vadd.xyz %0, %1, %2" : "=j"(qr) : "j"(pp), "j"(qa));
                    __asm__("sqc2 %1, %0" : "=m"(o) : "j"(qr));
                }
                vec_add_ba(&o, &o2, &o);
                vec_scale(&sd, &sd, 5.0f);
                vec_add_ab(&quad.v[2], &o, &sd);
                vec_sub_ab(&quad.v[3], &o, &sd);
                fx_quad_draw(&quad, 0, 0);
                if (i < 3) {
                    vec_rotate_axis(&ax, &ax, &view_dir, 1.5707964f);
                }
            }
        }
    }
    if (pvars->h34 != 0) {
        vu0_v4 dd;
        vu0_v4 o;
        vu0_v4 sx;
        vu0_v4 sy;
        vu0_v4 o2;
        c = pvars->h34 * pvars->f3C;
        fx_quad_setup(&quad, 0xB, 4, 0x80);
        quad.col[3] = ((s32)(c * 255.0f) << 24) | 0x808080;
        quad.col[2] = ((s32)(c * 255.0f) << 24) | 0x808080;
        quad.col[1] = ((s32)(c * 255.0f) << 24) | 0x808080;
        quad.col[0] = ((s32)(c * 255.0f) << 24) | 0x808080;
        quad.uv[0][0] = 0.0f;
        quad.uv[0][1] = 0.0f;
        quad.uv[1][0] = 0.0f;
        quad.uv[1][1] = 1.0f;
        quad.uv[2][0] = 1.0f;
        quad.uv[2][1] = 0.0f;
        quad.uv[3][0] = 1.0f;
        quad.uv[3][1] = 1.0f;
        vec_sub_ba(&t2, moby + 0x10, mp_game_cameras);
        vec_set_length(&dd, &t2, 0.1f);
        vec_add_ba(&o, mp_game_cameras, &dd);
        vec3_cross(&sx, &t2, &cam);
        vec_set_length(&sx, &sx, 0.075f);
        vec3_cross(&sy, &sx, &t2);
        vec_set_length(&sy, &sy, 0.075f);
        vec_add_ba(&o2, &o, &sy);
        vec_add_ab(&quad.v[0], &o2, &sx);
        vec_sub_ab(&quad.v[1], &o2, &sx);
        vec_sub_ab(&o2, &o, &sy);
        vec_add_ab(&quad.v[2], &o2, &sx);
        vec_sub_ab(&quad.v[3], &o2, &sx);
        fx_quad_draw(&quad, 0, 0);
    }
}
/* localdecomp:end func_L39_00540570 */
