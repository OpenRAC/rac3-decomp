#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"
#include "names/variants/levels/21_obani_draco/gameplay/obani_shockwave_spawn.h"
#include "vu0.h"

/* declared by functions of L21_003B0F18.c, which this file was cut from */
void obani_shockwave_damage(void *, void *);

/* localdecomp:start func_L21_003B1A00 */
extern u8 *moby_spawn(s32, s32);
extern f32 rand_range(f32, f32);

typedef unsigned long u_long_003B1A00;

typedef struct {
    f32 strand_jitter[0x1C];
    f32 growth;
    void *owner;
    s16 fade_timer;
    s16 age;
    f32 damage;
} ObaniShockwave;

/* Spawns an arc shock wave (class 0x1C6D) for owner at pos, heading a radians and doing b
   damage, with random jitter values for its 28 segments, and applies its first damage. Returns
   it, or 0. */
u8 *obani_shockwave_spawn(u8 *owner, vu0_v4 *pos, f32 heading, f32 damage) {
    vu0_v4 spawn_pos;
    u8 *moby;
    ObaniShockwave *pvars;
    s32 i;

    spawn_pos = *pos;
    moby = moby_spawn(0x1C6D, 0x80);
    if (moby != 0) {
        moby[0x30] = 0x7F;
        *(s16 *)(moby + 0x32) = 0x7F;
        moby[0x31] = 1;
        pvars = *(ObaniShockwave **)(moby + 0x68);
        *(u_long_003B1A00 *)(moby + 0x38) = *(u_long_003B1A00 *)(owner + 0x38);
        *(vu0_v4 *)(moby + 0x10) = spawn_pos;
        qzero(moby + 0xF0);
        *(f32 *)(moby + 0xF8) = heading;
        pvars->growth = 0.20000002f;
        pvars->owner = owner;
        pvars->damage = damage;
        pvars->fade_timer = 0;
        pvars->age = 0;
        for (i = 0; i < 0x1C; i++) {
            pvars->strand_jitter[i] = rand_range(-4.0f, 4.0f) * 0.4f / 100.0f;
            if (i == 0 || i == 0x1B) {
                pvars->strand_jitter[i] = 0.0f;
            }
        }
        obani_shockwave_damage(moby, pvars);
    }
    return moby;
}
/* localdecomp:end func_L21_003B1A00 */

/* localdecomp:start func_L21_003B1B58 */
#include "vu0.h"
typedef struct {
    vu0_v4 dir;
    void *owner;
    s32 flags;
    u8 a;
    u8 b;
    u16 id;
    f32 f;
    s32 g;
} ObaniShockwaveHit;
typedef union {
    ObaniShockwaveHit hit;
    vu0_v4 v[4];
} ObaniShockwaveScratch;
extern u8 *obani_boss_hit_mobys[];
extern f32 angle_wrap_front(f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void dir_from_angles(void *, f32, f32, f32);

static inline f32 Angle_003B1B58(u8 *e, u8 *m) {
    extern f32 fast_atan2(f32, f32);
    return fast_atan2(*(f32 *)(e + 0x10) - *(f32 *)(m + 0x10), *(f32 *)(e + 0x14) - *(f32 *)(m + 0x14));
}

/* Damages what the shock wave reaches this frame: its radius is the growth rate times its age
   (at least 0.75), and after the first frame only mobys near the rim, within 42.5 degrees of its
   heading and close to its height, are hit. */
void obani_shockwave_damage(void *moby_ptr, void *pvars_ptr) {
    extern s32 ball_damage(f32, void *, s32, void *, s32);
    extern f32 fast_atan2(f32, f32);
    extern f32 angle_between(f32, f32);
    extern f32 dist2_xy(void *, void *);
    extern void damage_queue(void *, void *);
    extern f32 angle_add(f32, f32);
    extern s32 coll_line(void *, void *, s32, void *, s32);
    ObaniShockwaveScratch scratch;
    u8 *moby = moby_ptr;
    ObaniShockwave *pvars = pvars_ptr;
    f32 radius;
    f32 dz;
    f32 inner_radius;
    f32 ang;
    f32 sgn;
    f32 a0;
    f32 a1;
    s32 hit_count;
    s32 i;
    s32 k;
    s32 j;

    radius = pvars->growth * pvars->age;
    if (radius < 0.75f) radius = 0.75f;
    hit_count = ball_damage(radius, moby + 0x10, 0x10, pvars->owner, 0);
    for (i = 0; i < hit_count; i++) {
        if (obani_boss_hit_mobys[i] == pvars->owner) continue;
        if (pvars->age > 0) {
            if (0.7417649f < angle_between(Angle_003B1B58(obani_boss_hit_mobys[i], moby),
                                           *(f32 *)(moby + 0xF8))) continue;
            dz = *(f32 *)(obani_boss_hit_mobys[i] + 0x18) - *(f32 *)(moby + 0x18);
            if (0.2f < dz) continue;
            if (dz < -2.0f) continue;
            inner_radius = radius * 0.95f;
            if (dist2_xy(moby + 0x10, obani_boss_hit_mobys[i] + 0x10) < inner_radius * inner_radius) continue;
        }
        scratch.hit.owner = pvars->owner;
        scratch.hit.flags = 0x430001;
        scratch.hit.f = pvars->damage;
        scratch.hit.g = 0x430000;
        scratch.hit.a = 2;
        scratch.hit.b = 3;
        scratch.hit.id = *(u16 *)(moby + 0xAA);
        ang = Angle_003B1B58(obani_boss_hit_mobys[i], moby);
        scratch.hit.dir.x = fast_cos(ang);
        scratch.hit.dir.y = fast_sin(ang);
        scratch.hit.dir.z = 1.0f;
        scratch.hit.dir.w = 5627.9248f;
        damage_queue(obani_boss_hit_mobys[i], &scratch.hit);
    }
    /* Walks the arc's chords on both sides and tests them against collision; the point computed
       on a hit is never read. */
    for (k = 0; k < 2; k++) {
        sgn = (k & 1) ? 1.0f : -1.0f;
        j = 0;
        do {
            vu0_q qp, qv;
            a0 = angle_wrap_front(j * sgn * 0.69813168f / 5.0f);
            a1 = angle_wrap_front((j + 1) * sgn * 0.69813168f / 5.0f);
            dir_from_angles(&scratch.v[0], radius, angle_add(a0, *(f32 *)(moby + 0xF8)), -*(f32 *)(moby + 0xF4));
            dir_from_angles(&scratch.v[1], radius, angle_add(a1, *(f32 *)(moby + 0xF8)), -*(f32 *)(moby + 0xF4));
            __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(*(vu0_v4 *)(moby + 0x10)));
            __asm__("lqc2 %0, %1" : "=j"(qv) : "m"(scratch.v[0]));
            *(vu0_q *)&scratch.v[3] = qp;
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qv) : "j"(qv), "j"(qp));
            __asm__("sqc2 %1, %0" : "=m"(scratch.v[0]) : "j"(qv));
            *(vu0_q *)&scratch.v[2] = qv;
            __asm__("lqc2 %0, %1" : "=j"(qp) : "m"(scratch.v[1]));
            __asm__("lqc2 %0, %1" : "=j"(qv) : "m"(scratch.v[3]));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(qp) : "j"(qp), "j"(qv));
            __asm__("sqc2 %1, %0" : "=m"(scratch.v[1]) : "j"(qp));
            *(vu0_q *)&scratch.v[2] = qp;
            if (coll_line(&scratch.v[0], &scratch.v[1], 0x12, pvars->owner, 0) != 0) {
                dir_from_angles(&scratch.v[2], 0.40000004f, *(f32 *)(moby + 0xF8), -*(f32 *)(moby + 0xF4));
            }
            j++;
        } while (j < 5);
    }
}
/* localdecomp:end func_L21_003B1B58 */

/* localdecomp:start func_L21_003B1F10 */
typedef struct {
    vu0_v4 m[4];
    s32 col[4];
    f32 uv[8];
    long x70, x78, x80, x88;
} __attribute__((aligned(16))) Q_003B1F10;

extern s32 level_frame_counter_obani_draco;
extern f32 fast_fmod(f32, f32);
extern void matrix_from_angles(void *, void *);
extern long fx_tex0(s32);
extern f32 angle_wrap_front(f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern void fx_quad_draw(void *, void *, s32);
extern s32 colour_lerp(s32, s32, f32);
extern f32 rand_range(f32, f32);

/* Draws the arc shock wave: a curved translucent sheet of 5 by 10 quads at its current radius,
   then three jittering strands of 28 segments, all fading with the fade timer. */
void obani_shockwave_draw(u8 *moby) {
    Q_003B1F10 quad;
    vu0_v4 mtx[4];
    vu0_v4 rot;
    ObaniShockwave *pvars;
    f32 radius;
    f32 scroll;
    f32 p0, p1;
    f32 y0, y1;
    f32 amp;
    f32 a;
    f32 lat0, lat1, lat, tilt, prevLat, prevTilt;
    s32 c0, c1;
    s32 i, j, k, m;

    pvars = *(ObaniShockwave **)(moby + 0x68);
    radius = pvars->growth * (f32)pvars->age;
    scroll = fast_fmod((f32)level_frame_counter_obani_draco, 25.333334f) / 25.333334f;
    rot = *(vu0_v4 *)(moby + 0xF0);
    rot.x = 0.0f;
    matrix_from_angles(mtx, &rot);
    mtx[3] = *(vu0_v4 *)(moby + 0x10);
    quad.x78 = fx_tex0(0xE);
    quad.x80 = 0xFF9000000260L;
    quad.x88 = 0x8000000048L;
    quad.x70 = 0;
    for (i = 0; i < 5; i++) {
        p0 = (f32)i * 0.06981317f / 5.0f - 0.034906585f;
        p1 = (f32)(i + 1) * 0.06981317f / 5.0f - 0.034906585f;
        for (j = 0; j < 10; j++) {
            y0 = angle_wrap_front((f32)j * 1.3962634f / 10.0f) - 0.6981317f;
            y1 = angle_wrap_front((f32)(j + 1) * 1.3962634f / 10.0f) - 0.6981317f;
            quad.uv[0] = scroll + (fast_cos(y0) + 1.0f) * 0.5f;
            quad.uv[2] = scroll + (fast_cos(y1) + 1.0f) * 0.5f;
            quad.uv[4] = scroll + (fast_cos(y0) + 1.0f) * 0.5f;
            quad.uv[6] = scroll + (fast_cos(y1) + 1.0f) * 0.5f;
            quad.uv[1] = (fast_sin(p0) + 1.0f) * 0.5f;
            quad.uv[3] = (fast_sin(p0) + 1.0f) * 0.5f;
            quad.uv[5] = (fast_sin(p1) + 1.0f) * 0.5f;
            quad.uv[7] = (fast_sin(p1) + 1.0f) * 0.5f;
            if (pvars->fade_timer != 0) {
                amp = (f32)pvars->fade_timer / 15.0f * 64.0f;
            } else {
                amp = 64.0f;
            }
            c0 = (s32)(amp * fast_sin((f32)i * 3.1415927f / 5.0f));
            c1 = (s32)(amp * fast_sin((f32)(i + 1) * 3.1415927f / 5.0f));
            quad.col[0] = j != 0 ? (c0 << 24) | 0x320078 : 0x320078;
            quad.col[1] = j != 9 ? (c0 << 24) | 0x320078 : 0x320078;
            quad.col[2] = j != 0 ? (c1 << 24) | 0x320078 : 0x320078;
            quad.col[3] = j != 9 ? (c1 << 24) | 0x320078 : 0x320078;
            dir_from_angles(&quad.m[0], radius, y0, p0);
            dir_from_angles(&quad.m[1], radius, y1, p0);
            dir_from_angles(&quad.m[2], radius, y0, p1);
            dir_from_angles(&quad.m[3], radius, y1, p1);
            quad.m[0].w = 1.0f;
            quad.m[1].w = 1.0f;
            quad.m[2].w = 1.0f;
            quad.m[3].w = 1.0f;
            fx_quad_draw(&quad, mtx, 0);
        }
    }
    quad.x78 = fx_tex0(0x38);
    for (k = 0; k < 3; k++) {
        prevTilt = prevLat = 0.0f;
        for (m = 0; m < 28; m++) {
            lat0 = angle_wrap_front((f32)m * 1.3962634f / 28.0f) - 0.6981317f;
            lat1 = angle_wrap_front((f32)(m + 1) * 1.3962634f / 28.0f) - 0.6981317f;
            lat = rand_range(lat0, lat1);
            if (m == 0) {
                prevLat = lat0;
            } else if (m == 27) {
                lat = lat1;
            }
            quad.uv[1] = 0.0f;
            quad.uv[3] = 0.0f;
            quad.uv[5] = 1.0f;
            quad.uv[7] = 1.0f;
            quad.uv[0] = (f32)m / 28.0f;
            quad.uv[4] = (f32)m / 28.0f;
            quad.uv[2] = (f32)(m + 1) / 28.0f;
            quad.uv[6] = (f32)(m + 1) / 28.0f;
            if (pvars->fade_timer != 0) {
                a = quad.uv[5] - (f32)pvars->fade_timer / 15.0f;
            } else {
                a = quad.uv[1];
            }
            if (a < 0.0f) {
                a = 0.0f;
            }
            quad.col[0] = quad.col[1] = quad.col[2] = quad.col[3] = colour_lerp(0xFF701050, 0xFF0000, a);
            tilt = pvars->strand_jitter[m] * 0.017453292f * rand_range(-1.0f, 1.0f) * (f32)pvars->age * 3.0f;
            if (0.027925268f < tilt) {
                tilt = 0.027925268f;
            }
            if (tilt < -0.027925268f) {
                tilt = -0.027925268f;
            }
            if (m == 0) {
                prevTilt = 0.0f;
            }
            dir_from_angles(&quad.m[0], radius, prevLat, prevTilt);
            dir_from_angles(&quad.m[1], radius, lat, tilt);
            dir_from_angles(&quad.m[2], radius, prevLat, prevTilt);
            dir_from_angles(&quad.m[3], radius, lat, tilt);
            prevTilt = tilt;
            prevLat = lat;
            quad.m[2].z -= 0.15f;
            quad.m[3].z -= 0.15f;
            quad.m[0].w = 1.0f;
            quad.m[1].w = 1.0f;
            quad.m[2].w = 1.0f;
            quad.m[3].w = 1.0f;
            fx_quad_draw(&quad, mtx, 0);
        }
    }
}
/* localdecomp:end func_L21_003B1F10 */

/* localdecomp:start func_L21_003B2688 */
extern s32 game_mode_current_splitters;
extern u8 sound_slots_base[];
extern s32 class_sound_play(s32, s32, void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void vec_scale(void *, void *, f32);
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern s32 ball_damage_pushed(void *, void *, s32, s32, s32, s32, f32, f32, f32);
extern void sound_stop(s32);
extern void moby_remove(void *);

typedef struct {
    vu0_v4 dir;
    s32 sound_slot;
    s32 lifetime;
} ObaniFlameShot;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 pad20[0x68 - 0x20];
    ObaniFlameShot *pvars;
    u8 pad6C[0x96 - 0x6C];
    u16 age;
} ChallengeChainMoby;

/* Update of a fire projectile: moves it 0.3 units along its direction, keeps its looping sound
   going, leaves three flame puffs and damages what it touches. After its lifetime it stops the
   sound and removes itself. */
void obani_flame_shot_update(ChallengeChainMoby *moby) {
    ObaniFlameShot *pvars;
    u8 *sound_entry;
    s32 slot;
    vu0_v4 step;
    vu0_v4 w[2];
    vu0_v4 flame_pos;

    pvars = moby->pvars;
    if (pvars->sound_slot == -1) {
        goto spawn;
    }
    sound_entry = sound_slots_base + (pvars->sound_slot << 7);
    if (*(ChallengeChainMoby **)(sound_entry + 0xDC) != moby || sound_entry[0xD0] == 0) {
spawn:
        if (game_mode_current_splitters != 2) {
            pvars->sound_slot = class_sound_play(0, 4, moby, 0x1A9C);
        }
    }
    vec_set_length(&step, pvars, 0.3f);
    vec_add_ba(&moby->pos, &moby->pos, &step);
    vec_scale(&w[0], &step, -0.5f);
    qzero(&w[1]);
    particle_spawn_flame(&moby->pos, w, 5, 0x808080, 3, 0x4F, 0,
                      rand_range(0.5f, 0.75f) * 210000.0f, rand_range(0.2f, 0.4f) * 210000.0f, 0.0f, 0);
    flame_pos = moby->pos;
    flame_pos.x += rand_range_signed(0.0f, 0.15f);
    flame_pos.y += rand_range_signed(0.0f, 0.15f);
    flame_pos.z += rand_range_signed(0.0f, 0.15f);
    particle_spawn_flame(&flame_pos, w, 5, 0x808080, 7, 0x5F, 0,
                      rand_range(0.5f, 0.75f) * 210000.0f, rand_range(0.1f, 0.3f) * 210000.0f, 0.0f, 0);
    flame_pos.x += rand_range_signed(0.0f, 0.15f);
    flame_pos.y += rand_range_signed(0.0f, 0.15f);
    flame_pos.z += rand_range_signed(0.0f, 0.15f);
    particle_spawn_flame(&flame_pos, w, 5, 0x808080, 0xC, 0x7F, 0,
                      rand_range(0.5f, 0.75f) * 210000.0f, rand_range(0.2f, 0.4f) * 210000.0f, 0.0f, 0);
    ball_damage_pushed(moby, &moby->pos, 1, 0, 1, 0, 0.2f, 20.0f, 0.5f);
    moby->age++;
    if ((pvars->lifetime * 5 + 2) / 6 < moby->age) {
        slot = pvars->sound_slot;
        if (slot != -1) {
            sound_entry = sound_slots_base + (slot << 7);
            if (*(ChallengeChainMoby **)(sound_entry + 0xDC) == moby && sound_entry[0xD0] != 0) {
                sound_stop(slot);
            }
        }
        pvars->sound_slot = -1;
        moby_remove(moby);
    }
}
/* localdecomp:end func_L21_003B2688 */
