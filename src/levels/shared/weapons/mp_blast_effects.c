#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* declared by functions of L39_0051EB38.c, which this file was cut from */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_0051EB38;
extern f32 rand_range_mp(f32, f32);
extern f32 rand_angle_mp(void);
extern s32 rand_below_mp(s32);
extern s32 rand_int_mp(s32, s32);
extern void dir_from_angles(V4_0051EB38 *, f32, f32, f32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern u8 particle_texture_table[];

/* localdecomp:start func_L39_0051EF98 */
#include "vu0.h"

typedef struct { V4_0051EB38 pos; u8 pad[0x450]; } MpBlastCamera;
typedef struct { s32 c[6]; } MpBlastColorTable;

extern MpBlastCamera mp_game_cameras[];
extern s32 *mp_local_player_count;
__asm__(".extern D_L39_00241120, 16");
extern MpBlastColorTable mp_blast_fireball_start_colors;
extern MpBlastColorTable mp_blast_fireball_end_colors;
extern f32 D_L39_0046F580[];
extern f32 mp_blast_view_range;
__asm__(".extern D_L39_0024A88C, 4");
extern f32 mp_blast_near_distance;
__asm__(".extern D_L39_0024A880, 4");
extern f32 mp_blast_mid_distance;
__asm__(".extern D_L39_0024A884, 4");
extern f32 mp_blast_far_distance;
__asm__(".extern D_L39_0024A888, 4");
extern f32 mp_blast_smoke_rise_speed;
__asm__(".extern D_L39_0024A8D8, 4");
extern f32 mp_blast_smoke_spread_radius;
__asm__(".extern D_L39_0024A8DC, 4");
extern f32 D_L39_0024A8E0;
__asm__(".extern D_L39_0024A8E0, 4");
extern s32 mp_blast_smoke_ticks;
__asm__(".extern D_L39_0024A8E4, 4");
extern f32 mp_blast_glare_size;
__asm__(".extern D_L39_0024A8A8, 4");
extern f32 mp_blast_spark_size;
__asm__(".extern D_L39_0024A8A0, 4");
extern f32 D_L39_0024A8A4;
__asm__(".extern D_L39_0024A8A4, 4");
extern s32 mp_blast_spark_texture_entry;
__asm__(".extern D_L39_0024A898, 4");
extern s32 mp_blast_spark_texture_frame;
__asm__(".extern D_L39_0024A89C, 4");

extern f32 vec_length(void *);
extern s32 sphere_in_view_mp(void *, f32 *, f32);
extern void vec_set_length(void *, void *, f32);
extern void clamp_vector_length(void *, void *, f32);
extern void debris_piece_spawn(void *, void *, s32, s32, s32, s32);
extern void func_L39_005C6E90(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32);
extern void rand_direction(void *, f32, f32);
extern u8 *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern u32 colour_swap_channels(u32, s32);
extern void particle_spawn_glare(void *, void *, s32, f32);
extern void vec_scale(void *, void *, f32);

/* Spawns the visuals of an explosion at blast_pos. How much it spawns (debris, fireballs,
   sparks) depends on how close the owner's camera is and whether the blast is in view; more than
   two local players turns the debris off. */
void mp_blast_effects(u8 *moby, V4_0051EB38 *blast_pos) {
    V4_0051EB38 to_camera;
    V4_0051EB38 bounds;
    V4_0051EB38 v;
    f32 view_distance;
    f32 camera_distance;
    s32 debris_count;
    s32 fireball_count;
    s32 spark_count;
    s32 i, j, l, q;
    s32 cnt;
    u8 *owner;

    cnt = 20;
    owner = *(u8 **)(*(u8 **)(moby + 0x68) + 0x30);
    if (owner != 0) {
        vec_sub_ba(&to_camera, &mp_game_cameras[owner[0x24C9]], blast_pos);
    } else {
        vec_sub_ba(&to_camera, &mp_game_cameras[0], blast_pos);
    }
    camera_distance = vec_length(&to_camera);
    debris_count = 5;
    bounds = *(V4_0051EB38 *)(moby + 0x10);
    bounds.w = 0.5f;
    if (sphere_in_view_mp(&bounds, &view_distance, mp_blast_view_range) > 0) {
        if (view_distance < mp_blast_near_distance * mp_blast_near_distance) {
            fireball_count = 3;
            spark_count = 0x96;
        } else if (view_distance < mp_blast_mid_distance * mp_blast_mid_distance) {
            debris_count = 2;
            fireball_count = 5;
            spark_count = 0x19;
        } else if (view_distance < mp_blast_far_distance * mp_blast_far_distance) {
            debris_count = 0;
            fireball_count = 5;
            spark_count = 10;
        } else {
            debris_count = 0;
            fireball_count = 3;
            spark_count = 0;
        }
    } else {
        spark_count = 0;
        debris_count = 0;
        fireball_count = 0;
    }
    if (*mp_local_player_count >= 3) {
        debris_count = 0;
    }
    if (debris_count != 0) {
        debris_count--;
        v = (V4_0051EB38){rand_range_mp(-1.0f, 1.0f), rand_range_mp(-1.0f, 1.0f), rand_range_mp(-1.0f, 1.0f)};
        to_camera.z += camera_distance * 0.5f;
        vec_set_length(&v, &v, camera_distance / 5.0f * 0.020000001f);
        vec_set_length(&to_camera, &to_camera, (camera_distance + camera_distance) * 0.020000001f);
        vec_add_ab(&v, &v, &to_camera);
        clamp_vector_length(&v, &v, 0.20000002f);
        vec_rotate_by_matrix(&v, &v, moby + 0xC0);
        debris_piece_spawn(blast_pos, &v, rand_int_mp(0x32, 0x4B), 0, 0, 0);
        for (i = 0; i < debris_count; i++) {
            mp_blast_debris_chunk(moby, blast_pos);
        }
    }
    qzero(&v);
    for (j = 0; j < fireball_count; j++) {
        MpBlastColorTable a;
        MpBlastColorTable b;
        s32 *pa;
        s32 *pb;
        s32 t1;
        f32 s;
        {
            s = rand_range_mp(8.0f, 10.0f) * 0.020000001f;
            a = mp_blast_fireball_start_colors;
            b = mp_blast_fireball_end_colors;
            pa = &a.c[rand_below_mp(6)];
            pb = &b.c[rand_below_mp(6)];
            t1 = rand_int_mp(0x11, 0x21);
            func_L39_005C6E90(blast_pos, &v, *pa, *pb, t1, rand_int_mp(0x2A, 0x3A), 0, 0, 600000.0f, s * 1.5f);
            mp_blast_dirt_spray(moby, blast_pos);
        }
    }
    /* store order as rac2-decomp's func_002AC728 */
    D_L39_0046F580[9] = 13.0f;
    D_L39_0046F580[10] = 13.0f;
    D_L39_0046F580[8] = 13.0f;
    for (l = 0; l < cnt; l++) {
        V4_0051EB38 vel;
        s32 c;
        s32 e;
        u8 *r;
        u8 *g = particle_texture_table;
        {
            vel = (V4_0051EB38){0, 0, rand_range_mp(mp_blast_smoke_rise_speed * 0.5f, mp_blast_smoke_rise_speed) * 0.020000001f};
            vec_rotate_by_matrix(&vel, &vel, moby + 0xC0);
            {
                V4_0051EB38 pos;
                {
                    rand_direction(&pos, 0.0f, mp_blast_smoke_spread_radius);
                    vec_add_ba(&pos, blast_pos, &pos);
                    c = (mp_blast_smoke_ticks * 5 + 2) / 6;
                    e = rand_int_mp(-2, 2);
                    r = particle_spawn_spinning_sprite(&pos, &vel, c, e, 0x7F407FFF, 0x407FFF, 420000.0f, 252000.02f, rand_range_mp(D_L39_0024A8E0 * 0.6f, D_L39_0024A8E0), 0);
                    if (r != 0) {
                        r[2] = (*(u8 **)(g + 0x184))[3];
                    }
                }
            }
        }
    }
    for (q = 0; q < spark_count; q++) {
        V4_0051EB38 w;
        f32 pitch, yaw;
        u8 *r;
        {
            pitch = rand_range_mp(0.13962634f, 0.61086524f);
            yaw = rand_angle_mp();
            dir_from_angles(&w, rand_range_mp(16.0f, 30.0f) * 0.020000001f, yaw, pitch);
            colour_swap_channels(0x4F007FFF, 0);
            colour_swap_channels(0x1F00007F, 0);
            vec_rotate_by_matrix(&w, &w, moby + 0xC0);
            if (q < 0x28) {
                particle_spawn_glare(blast_pos, &w, (rand_int_mp(0x19, 0x28) * 5 + 2) / 6, mp_blast_glare_size * 0.00040000002f);
            }
            vec_scale(&w, &w, rand_range_mp(0.1f, 1.2f));
            r = particle_spawn_spinning_sprite(blast_pos, &w, rand_int_mp(0x32, 0x64) - 10, -2, 0x7F404040, 0x404040, mp_blast_spark_size * 210000.0f, mp_blast_spark_size * 210000.0f, D_L39_0024A8A4, 0);
            if (r != 0) {
                r[2] = ((u8 **)particle_texture_table)[mp_blast_spark_texture_entry][mp_blast_spark_texture_frame];
            }
        }
    }
}
/* localdecomp:end func_L39_0051EF98 */
