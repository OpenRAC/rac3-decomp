#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/camera.h"
#include "structs/globals_weapons.h"
#include "structs/weapons_types.h"

extern void vec_set_length_us(void *, void *, f32);

/* localdecomp:start func_L39_0051F928 */
#include "vu0.h"


extern struct GameCamera mp_game_cameras_us[];
extern MpDomeBlastEffectsView mp_dome_blast_fireball_start_colors_us;
extern MpDomeBlastEffectsView D_L39_0024AA70_0051F928;
extern struct MpDomeBlastLight mp_dome_blast_light_us;
extern f32 mp_dome_blast_near_distance_us __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AA48, 4");
extern f32 mp_dome_blast_mid_distance_us __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AA4C, 4");
extern f32 mp_dome_blast_far_distance_us __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AA50, 4");
extern f32 mp_dome_blast_view_range_us __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024AA54, 4");

extern f32 vec_length_us(void *);
extern s32 sphere_in_view_mp(void *, void *, f32);
extern f32 rand_range_mp_us(f32, f32);
extern void clamp_vector_length(void *, void *, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 rand_int_mp_us(s32, s32);
extern void debris_piece_spawn_us(void *, void *, s32, s32, s32, s32);
extern f32 func_L39_005B25C8_0051F928(void);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern s32 rand_below_mp_us(s32);
extern void particle_spawn_fireball_mp_us(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32);
extern void light_moby_spawn(u8 *, u8 *, s32, s32);
extern u32 colour_swap_channels(u32, s32);
extern void particle_spawn_fire_smoke_us(void *, void *, u32, u32, s32, s32, s32, s32, s32, f32);


/* Spawns the visuals of the dome explosion at pos: debris, fireballs, a flash of light and
   sparks, in amounts that depend on how close the camera is and whether the blast is in view. */
void mp_dome_blast_effects_us(struct Moby *obj, u8 *pos)
{
    vu0_v4 dir;
    vu0_v4 sphere;
    vu0_v4 sum;
    vu0_v4 v;
    s32 c1[6];
    s32 c2[6];
    f32 qd;
    s32 count;
    s32 flag;
    u8 *p;
    f32 dist;
    s32 n;
    s32 m;
    s32 i;
    f32 a, b, s;
    s32 *x, *y;
    s32 k;
    u32 u, w;
    struct MpDomeBlastLight *e;

    p = ((MpDomeBlastEffectsVars *)obj->pvar)->owner;
    if (p != 0)
        vec_sub_ba(&dir, &mp_game_cameras_us[p[0x24C9]], pos);
    else
        vec_sub_ba(&dir, &mp_game_cameras_us[0], pos);
    dist = vec_length_us(&dir);
    n = 5;
    m = 10;
    sphere = obj->position;
    count = 50;
    flag = 1;
    sphere.w = 0.5f;
    if (sphere_in_view_mp(&sphere, &qd, mp_dome_blast_view_range_us) > 0) {
        if (qd < mp_dome_blast_near_distance_us * mp_dome_blast_near_distance_us) {
        } else if (qd < mp_dome_blast_mid_distance_us * mp_dome_blast_mid_distance_us) {
            n = 2;
            m = 5;
            count = 25;
        } else if (qd < mp_dome_blast_far_distance_us * mp_dome_blast_far_distance_us) {
            n = 0;
            m = 5;
            count = 10;
        } else {
            n = 0;
            m = 3;
            count = 0;
        }
    } else {
        count = 0;
        n = 0;
        flag = 0;
        m = 0;
    }

    if (n != 0) {
        *(vu0_q *)&v = 0;
        v.x = rand_range_mp_us(-1.0f, 1.0f);
        v.y = rand_range_mp_us(-1.0f, 1.0f);
        v.z = rand_range_mp_us(-1.0f, 1.0f);
        sum = v;
        dir.z += dist * 0.5f;
        vec_set_length_us(&sum, &sum, dist / 5.0f * NTSC_FRAME_TIME);
        vec_set_length_us(&dir, &dir, (dist + dist) * NTSC_FRAME_TIME);
        vec_add_ab(&sum, &sum, &dir);
        clamp_vector_length(&sum, &sum, 0.166666672f);
        vec_rotate_by_matrix_us(&sum, &sum, &obj->matrix[0]);
        debris_piece_spawn_us(pos, &sum, rand_int_mp_us(60, 90), 0, 0, 0);
        n--;
        for (i = 0; i < n; i++) {
            a = rand_range_mp_us(DEG_TO_RAD(25.0f), DEG_TO_RAD(45.0f));
            b = func_L39_005B25C8_0051F928();
            s = rand_range_mp_us(13.0f, 20.0f);
            dir_from_angles_us(&v, s * NTSC_FRAME_TIME, b, a);
            vec_rotate_by_matrix_us(&v, &v, &obj->matrix[0]);
            debris_piece_spawn_us(pos, &v, rand_int_mp_us(60, 90), 1, 0, 0);
        }
    }

    qzero(&sum);
    while (m != 0) {
        m--;
        s = rand_range_mp_us(8.0f, 10.0f) * NTSC_FRAME_TIME;
        *(MpDomeBlastEffectsView *)c1 = mp_dome_blast_fireball_start_colors_us;
        *(MpDomeBlastEffectsView *)c2 = D_L39_0024AA70_0051F928;
        x = &c1[rand_below_mp_us(6)];
        y = &c2[rand_below_mp_us(6)];
        k = rand_int_mp_us(20, 40);
        particle_spawn_fireball_mp_us(pos, &sum, *x, *y, k, rand_int_mp_us(50, 70), 0, 0, 600000.0f, s * 1.5f);
    }

    e = &mp_dome_blast_light_us;
    e->y = 40.0f;
    e->z = 40.0f;
    e->x = 40.0f;
    if (flag != 0)
        light_moby_spawn((u8 *)e, pos, 0, 0);

    for (m = 0; m < count; m++) {
        a = rand_range_mp_us(DEG_TO_RAD(8.0f), DEG_TO_RAD(35.0f));
        b = func_L39_005B25C8_0051F928();
        s = rand_range_mp_us(16.0f, 30.0f);
        dir_from_angles_us(&v, s * NTSC_FRAME_TIME, b, a);
        u = colour_swap_channels(0x4F007FFF, 0);
        w = colour_swap_channels(0x1F00007F, 0);
        vec_rotate_by_matrix_us(&v, &v, &obj->matrix[0]);
        particle_spawn_fire_smoke_us(pos, &v, u, w, rand_int_mp_us(60, 120) - 10, 1, -1, -1, 0, 40000.0f);
    }
}
/* localdecomp:end func_L39_0051F928 */
