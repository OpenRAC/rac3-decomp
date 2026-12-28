#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/camera.h"
#include "structs/weapons_types.h"
#include "structs/particle.h"

typedef struct {
    /* 0x00 */ f32 x, y, z, w;
} __attribute__((aligned(16))) V4_0051EB38;
extern f32 rand_range_mp_us(f32, f32);
extern f32 func_L39_005B25C8_0051EB60(void);
extern s32 rand_below_mp_us(s32);
extern s32 rand_int_mp_us(s32, s32);
extern void dir_from_angles_us(V4_0051EB38 *, f32, f32, f32);
extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern u8 particle_texture_table_mp_us[];

/* localdecomp:start func_L39_0051EB60 */
#include "vu0.h"


extern struct GameCamera mp_game_cameras_us[];
extern s32 *mp_local_player_count_us;
__asm__(".extern D_L39_002412A0, 16");
extern MpBlastColorTable mp_blast_fireball_start_colors_us;
extern MpBlastColorTable mp_blast_fireball_end_colors_us;
extern f32 D_L39_0046F680[];
extern f32 mp_blast_view_range_us;
__asm__(".extern D_L39_0024A99C, 4");
extern f32 D_L39_0024A990_0051EB60;
__asm__(".extern D_L39_0024A990_0051EB60, 4");
extern f32 D_L39_0024A994_0051EB60;
__asm__(".extern D_L39_0024A994_0051EB60, 4");
extern f32 mp_blast_far_distance_us;
__asm__(".extern D_L39_0024A998, 4");
extern f32 D_L39_0024A9E8_0051EB60;
__asm__(".extern D_L39_0024A9E8_0051EB60, 4");
extern f32 D_L39_0024A9EC_0051EB60;
__asm__(".extern D_L39_0024A9EC_0051EB60, 4");
extern f32 D_L39_0024A9F0;
__asm__(".extern D_L39_0024A9F0, 4");
extern s32 mp_blast_smoke_ticks_us;
__asm__(".extern D_L39_0024A9F4, 4");
extern f32 mp_blast_glare_size_us;
__asm__(".extern D_L39_0024A9B8, 4");
extern f32 mp_blast_spark_size_us;
__asm__(".extern D_L39_0024A9B0, 4");
extern f32 D_L39_0024A9B4;
__asm__(".extern D_L39_0024A9B4, 4");
extern s32 mp_blast_spark_texture_entry_us;
__asm__(".extern D_L39_0024A9A8, 4");
extern s32 mp_blast_spark_texture_frame_us;
__asm__(".extern D_L39_0024A9AC, 4");

extern f32 vec_length_us(void *);
extern s32 sphere_in_view_mp(void *, f32 *, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void clamp_vector_length(void *, void *, f32);
extern void debris_piece_spawn_us(void *, void *, s32, s32, s32, s32);
extern void particle_spawn_fireball_mp_us(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32);
extern void rand_direction_us(void *, f32, f32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern u32 colour_swap_channels(u32, s32);
extern void particle_spawn_glare_us(void *, void *, s32, f32);
extern void vec_scale_us(void *, void *, f32);


/* Spawns the visuals of an explosion at blast_pos. How much it spawns (debris, fireballs, sparks)
   depends on how close the owner's camera is and whether the blast is in view; more than two
   local players turns the debris off. */
void mp_blast_effects_us(struct Moby *a0, V4_0051EB38 *a1) {
    V4_0051EB38 diff;
    V4_0051EB38 sph;
    V4_0051EB38 v;
    f32 dist;
    f32 len;
    s32 n;
    s32 m;
    s32 k;
    s32 i, j, l, q;
    s32 cnt;
    u8 *p;

    cnt = 20;
    p = ((MpBlastEffectsVarsView *)a0->pvar)->owner;
    if (p != 0) {
        vec_sub_ba(&diff, &mp_game_cameras_us[p[0x24C9]], a1);
    } else {
        vec_sub_ba(&diff, &mp_game_cameras_us[0], a1);
    }
    len = vec_length_us(&diff);
    n = 5;
    sph = *(V4_0051EB38 *)&a0->position;
    sph.w = 0.5f;
    if (sphere_in_view_mp(&sph, &dist, mp_blast_view_range_us) > 0) {
        if (dist < D_L39_0024A990_0051EB60 * D_L39_0024A990_0051EB60) {
            m = 3;
            k = 0x96;
        } else if (dist < D_L39_0024A994_0051EB60 * D_L39_0024A994_0051EB60) {
            n = 2;
            m = 5;
            k = 0x19;
        } else if (dist < mp_blast_far_distance_us * mp_blast_far_distance_us) {
            n = 0;
            m = 5;
            k = 10;
        } else {
            n = 0;
            m = 3;
            k = 0;
        }
    } else {
        k = 0;
        n = 0;
        m = 0;
    }
    if (*mp_local_player_count_us >= 3) {
        n = 0;
    }
    if (n != 0) {
        n--;
        v = (V4_0051EB38){rand_range_mp_us(-1.0f, 1.0f), rand_range_mp_us(-1.0f, 1.0f), rand_range_mp_us(-1.0f, 1.0f)};
        diff.z += len * 0.5f;
        vec_set_length_us(&v, &v, len / 5.0f * NTSC_FRAME_TIME);
        vec_set_length_us(&diff, &diff, (len + len) * NTSC_FRAME_TIME);
        vec_add_ab(&v, &v, &diff);
        clamp_vector_length(&v, &v, 0.16666667f);
        vec_rotate_by_matrix_us(&v, &v, a0->matrix);
        debris_piece_spawn_us(a1, &v, rand_int_mp_us(60, 90), 0, 0, 0);
        for (i = 0; i < n; i++) {
            mp_blast_debris_chunk_us(a0, a1);
        }
    }
    qzero(&v);
    for (j = 0; j < m; j++) {
        MpBlastColorTable a;
        MpBlastColorTable b;
        s32 *pa;
        s32 *pb;
        s32 t1;
        f32 s;
        {
            s = rand_range_mp_us(8.0f, 10.0f) * NTSC_FRAME_TIME;
            a = mp_blast_fireball_start_colors_us;
            b = mp_blast_fireball_end_colors_us;
            pa = &a.c[rand_below_mp_us(6)];
            pb = &b.c[rand_below_mp_us(6)];
            t1 = rand_int_mp_us(0x14, 0x28);
            particle_spawn_fireball_mp_us(a1, &v, *pa, *pb, t1, rand_int_mp_us(0x32, 0x46), 0, 0, 600000.0f, s * 1.5f);
            mp_blast_dirt_spray_us(a0, a1);
        }
    }
    /* store order as rac2-decomp's func_002AC728 */
    D_L39_0046F680[9] = 13.0f;
    D_L39_0046F680[10] = 13.0f;
    D_L39_0046F680[8] = 13.0f;
    for (l = 0; l < cnt; l++) {
        V4_0051EB38 vel;
        s32 e;
        struct Particle *r;
        MpBlastEffectsData *g = particle_texture_table_mp_us;
        {
            vel = (V4_0051EB38){0, 0, rand_range_mp_us(D_L39_0024A9E8_0051EB60 * 0.5f, D_L39_0024A9E8_0051EB60) * NTSC_FRAME_TIME};
            vec_rotate_by_matrix_us(&vel, &vel, a0->matrix);
            {
                V4_0051EB38 pos;
                {
                    rand_direction_us(&pos, 0.0f, D_L39_0024A9EC_0051EB60);
                    vec_add_ba(&pos, a1, &pos);
                    e = rand_int_mp_us(-2, 2);
                    r = particle_spawn_spinning_sprite(&pos, &vel, mp_blast_smoke_ticks_us, e, 0x7F407FFF, 0x407FFF, 420000.0f, 252000.02f, rand_range_mp_us(D_L39_0024A9F0 * 0.6f, D_L39_0024A9F0), 0);
                    if (r != 0) {
                        r->texture = (g->unk_184)[3];
                    }
                }
            }
        }
    }
    for (q = 0; q < k; q++) {
        V4_0051EB38 w;
        f32 pitch, yaw;
        struct Particle *r;
        {
            pitch = rand_range_mp_us(DEG_TO_RAD(8.0f), DEG_TO_RAD(35.0f));
            yaw = func_L39_005B25C8_0051EB60();
            dir_from_angles_us(&w, rand_range_mp_us(16.0f, 30.0f) * NTSC_FRAME_TIME, yaw, pitch);
            colour_swap_channels(0x4F007FFF, 0);
            colour_swap_channels(0x1F00007F, 0);
            vec_rotate_by_matrix_us(&w, &w, a0->matrix);
            if (q < 0x28) {
                particle_spawn_glare_us(a1, &w, rand_int_mp_us(0x19, 0x28), mp_blast_glare_size_us * 0.00027777778f);
            }
            vec_scale_us(&w, &w, rand_range_mp_us(0.1f, 1.2f));
            r = particle_spawn_spinning_sprite(a1, &w, rand_int_mp_us(60, 120) - 10, -2, 0x7F404040, 0x404040, mp_blast_spark_size_us * 210000.0f, mp_blast_spark_size_us * 210000.0f, D_L39_0024A9B4, 0);
            if (r != 0) {
                r->texture = ((u8 **)particle_texture_table_mp_us)[mp_blast_spark_texture_entry_us][mp_blast_spark_texture_frame_us];
            }
        }
    }
}
/* localdecomp:end func_L39_0051EB60 */
