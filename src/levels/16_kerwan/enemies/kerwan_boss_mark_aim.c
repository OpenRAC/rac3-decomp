#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_16.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_16.h"
#include "names/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L16_003CC0A8 */
typedef struct KerwanBossAimVars {
    u8 pad00[0x1F0];
    s32 a1F0[3];
    s32 a1FC[4];
    u8 pad20C[0x214 - 0x20C];
    s16 h214;
    s16 h216;
    u8 pad218[0x228 - 0x218];
    s32 w228;
    u8 *w22C;
    u8 x230[0x10];
} KerwanBossAimVars;

extern void vec_to_moby_space(void *, void *, void *, s32);
extern u8 *moby_array;
__asm__(".extern D_L16_001E015C, 16");
extern s32 frame_counter;
extern u8 hero_position[];

/* Picks the anchor moby in the hero's slot and stores, relative to that moby, the hero's offset
   with its height replaced by 1.618, together with the current frame number. */
void kerwan_boss_mark_aim(u8 *moby) {
    KerwanBossAimVars *pvars = *(KerwanBossAimVars **)(moby + 0x68);
    vu0_v4 offset;
    u8 *node_moby;

    if (pvars->h214 != 0) {
        node_moby = moby_array + (pvars->a1FC[pvars->h216] << 8);
    } else {
        node_moby = moby_array + (pvars->a1F0[pvars->h216] << 8);
    }
    pvars->w22C = node_moby;
    vec_sub_ba(&offset, hero_position, node_moby + 0x10);
    offset.z = 1.618f;
    vec_to_moby_space(pvars->w22C, pvars->x230, &offset, 0);
    pvars->w228 = frame_counter;
}
/* localdecomp:end func_L16_003CC0A8 */

/* localdecomp:start func_L16_003CC150 */
extern void vec_rotate_by_matrix(float *, float *, float *);

/* Writes the world position of the saved aim point: the stored offset turned by the anchor
   moby's matrix and added to its position. */
void kerwan_boss_aim_point(void *moby, void *out_pos) {
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    vec_rotate_by_matrix(out_pos, (float *)((u8 *)pvars + 0x230),
                  (float *)((u8 *)*(void **)((u8 *)pvars + 0x22C) + 0xC0));
    vec_add_ab(out_pos, out_pos, (u8 *)*(void **)((u8 *)pvars + 0x22C) + 0x10);
}
/* localdecomp:end func_L16_003CC150 */

/* localdecomp:start func_L16_003CC1A8 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003CC1A8;

extern s32 kerwan_boss_jet_particle_count; __asm__(".extern D_001DE974, 4");
extern f32 kerwan_boss_jet_spawn_radius; __asm__(".extern D_001DE978, 4");
extern f32 kerwan_boss_jet_spread; __asm__(".extern D_001DE97C, 4");
extern f32 kerwan_boss_jet_min_speed; __asm__(".extern D_001DE980, 4");
extern f32 kerwan_boss_jet_max_speed; __asm__(".extern D_001DE984, 4");
extern f32 kerwan_boss_jet_end_speed_scale; __asm__(".extern D_001DE988, 4");
extern f32 kerwan_boss_jet_start_size; __asm__(".extern D_001DE98C, 4");
extern f32 kerwan_boss_jet_end_size; __asm__(".extern D_001DE990, 4");
extern f32 kerwan_boss_jet_size_jitter; __asm__(".extern D_001DE994, 4");
extern s32 kerwan_boss_jet_start_color_a; __asm__(".extern D_001DE998, 4");
extern s32 kerwan_boss_jet_start_color_b; __asm__(".extern D_001DE99C, 4");
extern s32 kerwan_boss_jet_end_color; __asm__(".extern D_001DE9A0, 4");
extern s32 mp_skill_factor_callback[3] __attribute__((section(".sdata"))); __asm__(".extern D_001DE9A8, 4");
extern s32 kerwan_boss_jet_frames_max[3] __attribute__((section(".sdata"))); __asm__(".extern D_001DE9B8, 4");
extern s32 kerwan_boss_jet_texture; __asm__(".extern D_001DE9C4, 4");
extern s32 mp_skill_update_methods; __asm__(".extern D_001DE9C8, 4");
extern s32 kerwan_boss_dust_max_count; __asm__(".extern D_001DE9CC, 4");
extern f32 kerwan_boss_dust_max_height; __asm__(".extern D_001DE9D0, 4");
extern f32 mp_clan_rating_pending; __asm__(".extern D_001DE9D4, 4");
extern f32 kerwan_boss_dust_near_speed; __asm__(".extern D_001DE9D8, 4");
extern f32 kerwan_boss_dust_end_speed_scale; __asm__(".extern D_001DE9DC, 4");
extern f32 kerwan_boss_dust_rise_per_frame; __asm__(".extern D_001DE9E0, 4");
extern f32 kerwan_boss_dust_start_size; __asm__(".extern D_001DE9E4, 4");
extern f32 kerwan_boss_dust_end_size; __asm__(".extern D_001DE9E8, 4");
extern f32 kerwan_boss_dust_size_jitter; __asm__(".extern D_001DE9EC, 4");
extern s32 kerwan_boss_dust_start_color; __asm__(".extern D_001DE9F0, 4");
extern s32 kerwan_boss_dust_end_color; __asm__(".extern D_001DE9F4, 4");
extern s32 kerwan_boss_dust_frames_min[3] __attribute__((section(".sdata"))); __asm__(".extern D_001DE9F8, 4");
extern s32 kerwan_boss_dust_frames_max[3] __attribute__((section(".sdata"))); __asm__(".extern D_001DEA08, 4");
extern s32 kerwan_boss_dust_texture; __asm__(".extern D_001DEA14, 4");

extern void moby_point_position(void *, s32, void *);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern s32 rand_int(s32, s32);
extern f32 rand_angle(void);
extern f32 rand_range(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_scale(void *, void *, f32);
extern s32 colour_lerp(s32, s32, f32);
extern s32 rand_below(s32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern s32 lerp_int(s32, s32, f32);
extern f32 lerp(f32, f32, f32);

/* from an angle and a radius: the point on the circle round the origin, z cleared */
static __inline__ void polar_003CC1A8(V4_003CC1A8 *v, f32 ang, f32 r) {
    v->x = fast_cos(ang) * r;
    v->y = fast_sin(ang) * r;
    v->z = 0.0f;
}

/* While the boss hovers (movement mode 2), emits jet particles from two of its joints and,
   scaled by how close each joint is to the ground, a ring of dust on the ground below. */
void kerwan_boss_jet_particles(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    V4_003CC1A8 jet_pos;
    V4_003CC1A8 ground_pos;
    V4_003CC1A8 particle_pos;
    V4_003CC1A8 start_velocity;
    V4_003CC1A8 end_velocity;
    s32 i, j, dust_count, k;
    V4_003CC1A8 *pp;
    f32 closeness;

    if (*(s32 *)(pvars + 0x1BC) != 2)
        return;
    for (i = 0; i < 2; i++) {
        moby_point_position(moby, i, &jet_pos);
        ground_pos = jet_pos;
        pp = &jet_pos;
        ground_pos.z = raycast_down_height_front(pp, 0, 0, 0.5f);
        for (j = 0; j < kerwan_boss_jet_particle_count; j++) {
            s32 k1, k2, k3, col, fl;
            f32 ang, r;

            k1 = (rand_int(mp_skill_factor_callback[0], kerwan_boss_jet_frames_max[0]) * 5 + 2) / 6;
            k2 = (rand_int(mp_skill_factor_callback[1], kerwan_boss_jet_frames_max[1]) * 5 + 2) / 6;
            k3 = (rand_int(mp_skill_factor_callback[2], kerwan_boss_jet_frames_max[2]) * 5 + 2) / 6;
            ang = rand_angle();
            r = rand_range(0.0f, kerwan_boss_jet_spawn_radius);
            polar_003CC1A8(&particle_pos, ang, r);
            vec_add_ba(&particle_pos, &particle_pos, &jet_pos);
            ang = rand_angle();
            r = rand_range(0.0f, kerwan_boss_jet_spread);
            polar_003CC1A8(&start_velocity, ang, r);
            start_velocity.z = -rand_range(kerwan_boss_jet_min_speed, kerwan_boss_jet_max_speed);
            start_velocity.w = kerwan_boss_jet_start_size + rand_range(0.0f, kerwan_boss_jet_size_jitter);
            vec_add_ab(&start_velocity, &start_velocity, pvars + 0x240);
            vec_scale(&end_velocity, &start_velocity, kerwan_boss_jet_end_speed_scale);
            end_velocity.w = kerwan_boss_jet_end_size + rand_range(0.0f, kerwan_boss_jet_size_jitter);
            vec_add_ab(&end_velocity, &end_velocity, pvars + 0x240);
            col = colour_lerp(kerwan_boss_jet_start_color_a, kerwan_boss_jet_start_color_b, rand_range(0.0f, 1.0f));
            if (rand_below(mp_skill_update_methods))
                fl = kerwan_boss_jet_texture;
            else
                fl = kerwan_boss_jet_texture | 0x10000;
            particle_spawn_three_phase(&particle_pos, &start_velocity, &end_velocity, col, kerwan_boss_jet_end_color, k1, k2, k3, fl);
        }
        closeness = 1.0f - fabs_asm(jet_pos.z - ground_pos.z) / kerwan_boss_dust_max_height;
        dust_count = lerp_int(0, kerwan_boss_dust_max_count, closeness);
        for (k = 0; k < dust_count; k++) {
            s32 k1, k2, k3;
            f32 ang, r;

            k1 = (rand_int(kerwan_boss_dust_frames_min[0], kerwan_boss_dust_frames_max[0]) * 5 + 2) / 6;
            k2 = (s32)((rand_range((f32)kerwan_boss_dust_frames_min[1], (f32)kerwan_boss_dust_frames_max[1]) * 5.0f + 2.0f) / 6.0f * closeness) + 1;
            k3 = (rand_int(kerwan_boss_dust_frames_min[2], kerwan_boss_dust_frames_max[2]) * 5 + 2) / 6;
            particle_pos = ground_pos;
            ang = rand_angle();
            r = lerp(mp_clan_rating_pending, kerwan_boss_dust_near_speed, closeness + rand_range(-0.1f, 0.1f));
            polar_003CC1A8(&start_velocity, ang, r);
            start_velocity.w = lerp(0.0f, kerwan_boss_dust_start_size, closeness) + rand_range(0.0f, kerwan_boss_dust_size_jitter);
            vec_add_ba(&start_velocity, &start_velocity, pvars + 0x240);
            vec_scale(&end_velocity, &start_velocity, kerwan_boss_dust_end_speed_scale);
            end_velocity.z += kerwan_boss_dust_rise_per_frame * (f32)(k1 + k2 + k3);
            end_velocity.w = lerp(0.0f, kerwan_boss_dust_end_size, closeness) + rand_range(0.0f, kerwan_boss_dust_size_jitter);
            vec_add_ba(&end_velocity, &end_velocity, pvars + 0x240);
            particle_spawn_three_phase(&particle_pos, &start_velocity, &end_velocity, kerwan_boss_dust_start_color, kerwan_boss_dust_end_color, k1, k2, k3, kerwan_boss_dust_texture);
        }
    }
}
/* localdecomp:end func_L16_003CC1A8 */
