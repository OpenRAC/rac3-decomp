#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/camera.h"
#include "structs/effects_types.h"

/* localdecomp:start func_L39_005B69C0 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x20];
    f32 f_shake;
    f32 f_shake2;
    f32 f_shake3;
    /* The particle constructor reads this descriptor through byte 0x49. */
    u8 pad2C[0x24];
} Shake __attribute__((aligned(16)));

extern f32 frame_time_fraction_mp_us;
extern f32 render_time_fraction_mp_us;
extern vu0_v4 view_camera_mp_us;
extern s32 *mp_local_player_count_us;
extern ExplosionColourTable D_L39_002433B8;
extern ExplosionColourTable D_L39_002433D0;
extern struct GameCamera mp_game_cameras_us;
extern Shake D_L39_004997B0;
extern Shake D_L39_00499800;
typedef struct {
    u8 pad0[0xC0];
    ExplosionSoundSlot slots[52];
} ExplosionSoundState;
extern ExplosionSoundState mp_sound_state_us;

extern void damage_info_fill_unpushed(u8 *, s32, s32, f32);
extern s32 ball_damage_us(f32, void *, s32, void *, void *);
extern f32 rand_range_mp_us(f32, f32);
extern f32 rand_angle_mp_us(void);
extern s32 rand_below_mp_us(s32);
extern s32 rand_int_mp_us(s32, s32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern u32 colour_swap_channels(u32, s32);
extern void *particle_spawn_fire_smoke_us(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, s32, s32, f32);
extern void *particle_spawn_fireball_mp_us(void *, void *, s32, s32, f32, s32, s32, f32, s32, s32);
extern void particle_spawn_animated_puff(void *, void *, s32, s32, s32, f32);
extern f32 vec_length_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void clamp_vector_length(void *, void *, f32);
extern void *debris_piece_spawn_us(void *, void *, s32, s32, s32, s32);
extern void *explosion_dome_spawn_us(void *, void *, void *, f32, s32, u8, u8, u8, u8);
extern s32 sphere_frustum_classify_us(void *, f32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern u8 *light_moby_spawn(u8 *, vu0_q *, s32, vu0_q *);

/* Spawns an explosion at pos (or at the moby): area damage, sparks, flying debris, fire puffs and
   particles, expanding domes, a camera effect, a sound and a light. Counts of 0 and sizes of 0
   leave a part out; reduced shortens particle lifetimes (-1 decides from the load). */
void spawn_explosion_effects_mp_us(struct Moby *obj, s32 a1, vu0_v4 *pos, s32 nSparks, s32 nSmoke, s32 nDebris, s32 idArg, s32 aC,
                       s32 nExtra, s32 mode, u8 col, s32 flags, f32 fDur, f32 fArg, f32 fRange, f32 fSize2,
                       f32 fFlashDist, f32 scale, f32 fShake) {
    vu0_v4 zero;
    vu0_v4 d;
    f32 dist;
    f32 fade;
    f32 smokeF;
    f32 total;
    s32 n;
    s32 i;
    s32 k;

    total = render_time_fraction_mp_us + frame_time_fraction_mp_us;
    *(vu0_q *)&zero = 0;
    zero.z = scale * 0.13333334f;
    if (mode == -1) {
        if (1.7f < total) {
            mode = 1;
        }
    }
    if (!(*mp_local_player_count_us < 3)) {
        mode = 1;
    }
    if (pos == 0) {
        if (obj == 0) {
            return;
        }
        pos = &obj->position;
    }

    if (0.0f < fDur) {
        ExplosionDamageEvent ev;
        {
        damage_info_fill_unpushed((u8 *)&ev, (s32)obj, flags, fArg);
        ev.unk_18 = 2;
        ev.unk_19 = 1;
        ev.oclass = obj->oclass;
        ball_damage_us(fDur, pos, 0x10, obj, &ev);
        }
    }

    if (nSparks > 0) {
        SpawnExplosionEffectsView vel;
        f32 a, b, c;
        s32 c0, c1, life;
        do {
            nSparks--;
            a = rand_range_mp_us(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(80.0f));
            b = rand_angle_mp_us();
            c = rand_range_mp_us(7.0f, 10.5f);
#ifdef VERSION_KR
            {
                f32 speed = scale * NTSC_FRAME_TIME;
                dir_from_angles_us(&vel, speed * c, b, a);
            }
#else
            dir_from_angles_us(&vel, scale * (c * NTSC_FRAME_TIME), b, a);
#endif
            vel.v[2] += 0.050000004f;
            c0 = colour_swap_channels(0x4F007FFF, col);
            c1 = colour_swap_channels(0x1F00007F, col);
            life = rand_int_mp_us(60, 120) - mode * 10;
            particle_spawn_fire_smoke_us((vu0_q *)pos, (vu0_q *)&vel, c0, c1, life, 1, -1, -1, 0, scale * 40000.0f);
        } while (nSparks != 0);
    }

    vec_sub_ba(&d, &view_camera_mp_us, pos);
    dist = vec_length_us(&d);

    if (nExtra != 0) {
        {
        Vecs v;
        f32 a, b, c;
        s32 j;
        *(vu0_q *)v.rnd = 0;
        v.rnd[0] = rand_range_mp_us(-1.0f, 1.0f);
        v.rnd[1] = rand_range_mp_us(-1.0f, 1.0f);
        v.rnd[2] = rand_range_mp_us(-1.0f, 1.0f);
        *(vu0_q *)v.dir = *(vu0_q *)v.rnd;
        if (dist < 14.0f) {
            d.z += dist * 0.5f;
            vec_set_length_us(v.dir, v.dir, dist / 5.0f * NTSC_FRAME_TIME);
            vec_set_length_us(&d, &d, (dist + dist) * NTSC_FRAME_TIME);
            vec_add_ab(v.dir, v.dir, &d);
            clamp_vector_length(v.dir, v.dir, 0.16666667f);
            debris_piece_spawn_us(pos, v.dir, rand_int_mp_us(60, 90), 0, 0, 0);
        }
        nExtra--;
        for (j = 0; j < nExtra; j++) {
            a = rand_range_mp_us(DEG_TO_RAD(900.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(75.0f));
            b = rand_angle_mp_us();
            c = rand_range_mp_us(7.0f, 10.5f);
#ifdef VERSION_KR
            {
                f32 speed = scale * NTSC_FRAME_TIME;
                dir_from_angles_us(v.rnd, speed * c, b, a);
            }
#else
            dir_from_angles_us(v.rnd, scale * (c * NTSC_FRAME_TIME), b, a);
#endif
            v.rnd[2] += 0.033333335f;
            k = 0;
            if (j % 3 == 0) {
                k = 1;
            }
            debris_piece_spawn_us(pos, v.rnd, rand_int_mp_us(60, 90), k, 0, 0);
        }
        }
    }

    smokeF = nSmoke;
    n = nSmoke;
    if (dist < smokeF + smokeF) {
        n = (s32)dist / 2;
    }
    fade = 0.0f;
    if (dist < 7.0f) {
        fade = 7.0f - dist;
    }
    for (i = 0; i < n; i++) {
        ExplosionColourTable tabA;
        ExplosionColourTable tabB;
        f32 a, b;
        s32 c0, c1, life, life2;
            a = rand_range_mp_us(8.0f, 10.0f) * NTSC_FRAME_TIME;
            tabA = D_L39_002433B8;
            tabB = D_L39_002433D0;
            a -= fade * NTSC_FRAME_TIME;
            c0 = colour_swap_channels(tabA.v[rand_below_mp_us(6)], col);
            a *= scale;
            c1 = colour_swap_channels(tabB.v[rand_below_mp_us(6)], col);
            b = scale * 400000.0f;
            life = rand_int_mp_us(15, 20) - mode * 3;
            particle_spawn_fireball_mp_us(pos, &zero, c0, c1, b, life, rand_int_mp_us(30, 45) - mode * 5, a, 0, 0);
            life2 = rand_int_mp_us(5, 10) - mode * 2;
            particle_spawn_fireball_mp_us(pos, &zero, 0x7FFFFFFF, 0xFFFFFF, b, life2, rand_int_mp_us(15, 20) - mode * 3,
                              a * 0.5f, 0, 0);
    }

    for (i = 0; i < nDebris; i++) {
        ExplosionColourTable tabA;
        ExplosionColourTable tabB;
        vu0_v4 vel;
        vu0_v4 rnd;
        f32 c;
        s32 c0, c1, life;
            tabA = D_L39_002433B8;
            tabB = D_L39_002433D0;
            *(vu0_q *)&rnd = 0;
            rnd.x = rand_range_mp_us(-1.0f, 1.0f);
            rnd.y = rand_range_mp_us(-1.0f, 1.0f);
            rnd.z = rand_range_mp_us(-1.0f, 1.0f);
            vel = rnd;
            c = rand_range_mp_us(0.0f, 3.0f);
#ifdef VERSION_KR
            {
                f32 speed = scale * NTSC_FRAME_TIME;
                vec_set_length_us(&vel, &vel, speed * c);
            }
#else
            vec_set_length_us(&vel, &vel, scale * (c * NTSC_FRAME_TIME));
#endif
            c0 = colour_swap_channels(tabA.v[rand_below_mp_us(6)], col);
            c1 = colour_swap_channels(tabB.v[rand_below_mp_us(6)], col);
            life = rand_int_mp_us(30, 45) - mode * 5;
            particle_spawn_animated_puff(pos, &vel, c0, c1, life, 200000.0f);
    }

    if (obj != 0 && 0.0f < fRange) {
        u8 r0 = 0x96;
        u8 g0 = 0x96;
        u8 b0 = 0x96;
        s32 r1 = 0x7F;
        s32 g1 = 0x7F;
        u8 b1 = 0;
        if (col != 0) {
            if (!(col & 4)) {
                r0 = 0x46;
                b0 = 0x46;
                r1 = 0x3C;
            } else {
                r0 = 0x23;
                g0 = 0;
                b0 = 0xFA;
                r1 = 0x20;
                g1 = 0;
                b1 = 0x64;
            }
        }
        if (frame_time_fraction_mp_us < 0.95f && fFlashDist < dist) {
            explosion_dome_spawn_us(obj, pos, &zero, fRange, 16, r0, g0, b0, 0x20);
            explosion_dome_spawn_us(obj, pos, &zero, fRange, 22, r1, (u8)g1, b1 + 0x50, 0x20);
        }
        explosion_dome_spawn_us(obj, pos, &zero, fRange, 30, (u8)r1, (u8)g1, b1, 0x30);
    }
    if (obj != 0 && 0.0f < fSize2) {
        explosion_dome_spawn_us(obj, pos, &zero, fSize2, 27, 0xFF, 0xFF, 0xFF, 0x20);
    }

    if (aC != 0) {
        SpawnExplosionEffectsView p;
        p = *(SpawnExplosionEffectsView *)pos;
        p.v[3] = 2.0f;
        if (sphere_frustum_classify_us(&p, 10.0f) != -1) {
            struct GameCamera *cam = &mp_game_cameras_us;
            if (dist < 20.0f) {
                *(f32 *)&cam->shake[0][0] = 0.4f - dist * 0.0175f;
            } else {
                *(f32 *)&cam->shake[0][0] = 0.050000012f;
            }
            mp_game_cameras_us.shake[0][2] = 25;
            mp_game_cameras_us.shake[0][3] = 0;
        }
    }

    if (obj != 0 && idArg != -1) {
        s32 slot = moby_play_sound_mp(idArg, 0, obj);
        if (slot != -1) {
            *(vu0_q *)&mp_sound_state_us.slots[slot].pos = *(vu0_q *)pos;
            mp_sound_state_us.slots[slot].unk_58 = 0;
            mp_sound_state_us.slots[slot].unk_1C = 0;
        }
    }

    if (fShake != 0.0f && mode == 0) {
        SpawnExplosionEffectsView p;
        p = *(SpawnExplosionEffectsView *)pos;
        p.v[3] = fShake;
        if (sphere_frustum_classify_us(&p, 100.0f) != -1) {
            if (0.0f < fShake) {
                D_L39_004997B0.f_shake2 = fShake;
                D_L39_004997B0.f_shake3 = fShake;
                D_L39_004997B0.f_shake = fShake;
            } else {
                D_L39_004997B0.f_shake2 = 15.0f;
                D_L39_004997B0.f_shake3 = 15.0f;
                D_L39_004997B0.f_shake = 15.0f;
            }
            if (col != 0) {
                light_moby_spawn((u8 *)&D_L39_00499800, (vu0_q *)pos, 0, 0);
            } else {
                light_moby_spawn((u8 *)&D_L39_004997B0, (vu0_q *)pos, 0, 0);
            }
        }
    }
}
/* localdecomp:end func_L39_005B69C0 */
