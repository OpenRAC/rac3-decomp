#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L07_0030FF28 */
s32 timer_tick(void *);
void moby_remove(void *);
void draw_callback2_add(void *, void *);
void class_sounds_stop(s32, void *);
void cone_wave_damage(void *, void *);
extern u8 D_L07_00310558[];

/* Update of the cone-shaped wave attack (class 0xABE): ages it, damages what it reaches and
   queues its draw callback. After 120 frames it starts a 12-frame fade, then stops its sounds
   and removes itself. */
void cone_wave_update(void *moby) {
    void *pvars;

    pvars = *(void **)((u8 *)moby + 0x68);
    *(f32 *)((u8 *)pvars + 0x78) = (f32) ((*(f32 *)((u8 *)pvars + 0x78)) + 1.0f);
    if (((*(s32 *)((u8 *)pvars + 0x74)) != 0) && (timer_tick(pvars + 0x74) != 0)) {
        class_sounds_stop(0x10, moby);
        moby_remove(moby);
        return;
    }
    if (((*(f32 *)((u8 *)pvars + 0x78)) > 120.0f) && ((*(s32 *)((u8 *)pvars + 0x74)) == 0)) {
        *(s32 *)((u8 *)pvars + 0x74) = 0xC;
    } else {
        cone_wave_damage(moby, pvars);
    }
    draw_callback2_add(D_L07_00310558, moby);
}
/* localdecomp:end func_L07_0030FF28 */

/* localdecomp:start func_L07_0030FFE8 */
#include "vu0.h"

extern u8 *moby_spawn(s32, s32);
extern f32 rand_range(f32, f32);
extern void class_sound_play(s32, s32, void *, s32);

/* Spawns a cone wave (class 0xABE) for parent at pos, raised by 0.5 and heading along the given
   angle, with random jitter values for its draw effect. damage is stored for its hits. Returns
   the moby, or 0. */
u8 *cone_wave_spawn(u8 *parent, vu0_q *pos, u8 damage, f32 heading) {
    vu0_v4 position;
    u8 *moby;
    u8 *pvars;
    f32 *jitter;
    s32 i;

    *(vu0_q *)&position = *pos;
    moby = moby_spawn(0xABE, 0x80);
    if (moby != 0) {
        moby[0x30] = 0x7F;
        *(s16 *)(moby + 0x32) = 0x7F;
        moby[0x31] = 1;
        *(long *)(moby + 0x38) = *(long *)(parent + 0x38);
        pvars = *(u8 **)(moby + 0x68);
        *(vu0_q *)(moby + 0x10) = *(vu0_q *)&position;
        qzero(moby + 0xF0);
        *(f32 *)(moby + 0xF8) = heading;
        *(f32 *)(moby + 0x18) += 0.5f;
        *(f32 *)(pvars + 0x70) = 0.6f;
        *(u8 **)(moby + 0xB8) = parent;
        pvars[0x7C] = damage;
        *(s32 *)(pvars + 0x74) = 0;
        *(s32 *)(pvars + 0x78) = 0;
        jitter = (f32 *)pvars;
        for (i = 0; i < 28; i++) {
            jitter[i] = rand_range(-4.0f, 4.0f) * 0.4f / 100.0f;
            if (i == 0 || i == 27) {
                jitter[i] = 0.0f;
            }
        }
        class_sound_play(0x10, 4, moby, 0x1A1F);
        cone_wave_damage(moby, pvars);
    }
    return moby;
}
/* localdecomp:end func_L07_0030FFE8 */

/* localdecomp:start func_L07_00310160 */
#include "vu0.h"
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
} ConeWaveDamage;
typedef union {
    ConeWaveDamage hit;
    vu0_v4 v[4];
} ConeWaveWork;
extern u8 *sphere_hit_mobys_l07[];
typedef struct {
    f32 w[0x1C];
    f32 f70;
    s32 t74;
    f32 f78;
    u8 b7C;
} ConeWaveVars;
typedef struct { u8 p0[0x25C0]; u8 *moby; } ConeWaveHeroView;
extern ConeWaveHeroView hero;
extern f32 angle_wrap_front(f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void dir_from_angles(void *, f32, f32, f32);

static inline f32 Angle_00310160(u8 *e, u8 *m) {
    extern f32 fast_atan2(f32, f32);
    return fast_atan2(*(f32 *)(e + 0x10) - *(f32 *)(m + 0x10), *(f32 *)(e + 0x14) - *(f32 *)(m + 0x14));
}

/* Damages the mobys the wave's front has reached: within 42.5 degrees of its heading, from 2
   below to 0.2 above it, and beyond 95% of the current radius (speed times age). Each gets a
   damage record pushing it away. It then traces collision lines along the two halves of the arc;
   the results are not used further. */
void cone_wave_damage(void *moby, void *pvars) {
    extern s32 ball_damage(f32, void *, s32, void *, s32);
    extern f32 fast_atan2(f32, f32);
    extern f32 angle_between(f32, f32);
    extern f32 dist2_xy(void *, void *);
    extern void damage_queue(void *, void *);
    extern f32 angle_add(f32, f32);
    extern void moby_set_triggered(void *, s32);
    extern s32 coll_line(void *, void *, s32, void *, s32);
    ConeWaveWork work;
    u8 *wave = moby;
    ConeWaveVars *vars = pvars;
    f32 radius;
    f32 height_difference;
    f32 inner_radius;
    f32 push_angle;
    f32 side;
    f32 angle0;
    f32 angle1;
    s32 count;
    s32 i;
    s32 k;
    s32 j;

    radius = vars->f70 * vars->f78;
    if (radius < 0.75f) radius = 0.75f;
    count = ball_damage(radius, wave + 0x10, 0x10, *(void **)(wave + 0xB8), 0);
    for (i = 0; i < count; i++) {
        if (sphere_hit_mobys_l07[i] == *(u8 **)(wave + 0xB8)) continue;
        if (vars->f78 > 0.0f) {
            if (0.7417649f < angle_between(Angle_00310160(sphere_hit_mobys_l07[i], wave),
                                           *(f32 *)(wave + 0xF8))) continue;
            height_difference = *(f32 *)(sphere_hit_mobys_l07[i] + 0x18) - *(f32 *)(wave + 0x18);
            if (0.2f < height_difference) continue;
            if (height_difference < -2.0f) continue;
            inner_radius = radius * 0.95f;
            if (dist2_xy(wave + 0x10, sphere_hit_mobys_l07[i] + 0x10) < inner_radius * inner_radius) continue;
        }
        work.hit.owner = *(void **)(wave + 0xB8);
        work.hit.flags = 0x430001;
        work.hit.f = vars->b7C;
        work.hit.g = 0x430000;
        work.hit.a = 2;
        work.hit.b = 3;
        work.hit.id = *(u16 *)(wave + 0xAA);
        push_angle = Angle_00310160(sphere_hit_mobys_l07[i], wave);
        work.hit.dir.x = fast_cos(push_angle);
        work.hit.dir.y = fast_sin(push_angle);
        work.hit.dir.z = 1.0f;
        work.hit.dir.w = 5627.9248f;
        if (sphere_hit_mobys_l07[i] == hero.moby) {
            moby_set_triggered(*(void **)(wave + 0xB8), 1);
        }
        damage_queue(sphere_hit_mobys_l07[i], &work.hit);
    }
    for (k = 0; k < 2; k++) {
        side = (k & 1) ? 1.0f : -1.0f;
        j = 0;
        do {
            vu0_q centre, offset;
            angle0 = angle_wrap_front(j * side * 0.69813168f / 5.0f);
            angle1 = angle_wrap_front((j + 1) * side * 0.69813168f / 5.0f);
            dir_from_angles(&work.v[0], radius, angle_add(angle0, *(f32 *)(wave + 0xF8)), -*(f32 *)(wave + 0xF4));
            dir_from_angles(&work.v[1], radius, angle_add(angle1, *(f32 *)(wave + 0xF8)), -*(f32 *)(wave + 0xF4));
            __asm__("lqc2 %0, %1" : "=j"(centre) : "m"(*(vu0_v4 *)(wave + 0x10)));
            __asm__("lqc2 %0, %1" : "=j"(offset) : "m"(work.v[0]));
            *(vu0_q *)&work.v[3] = centre;
            __asm__("vadd.xyz %0, %1, %2" : "=j"(offset) : "j"(offset), "j"(centre));
            __asm__("sqc2 %1, %0" : "=m"(work.v[0]) : "j"(offset));
            *(vu0_q *)&work.v[2] = offset;
            __asm__("lqc2 %0, %1" : "=j"(centre) : "m"(work.v[1]));
            __asm__("lqc2 %0, %1" : "=j"(offset) : "m"(work.v[3]));
            __asm__("vadd.xyz %0, %1, %2" : "=j"(centre) : "j"(centre), "j"(offset));
            __asm__("sqc2 %1, %0" : "=m"(work.v[1]) : "j"(centre));
            *(vu0_q *)&work.v[2] = centre;
            if (coll_line(&work.v[0], &work.v[1], 0x12, *(void **)(wave + 0xB8), 0) != 0) {
                dir_from_angles(&work.v[2], 0.40000004f, *(f32 *)(wave + 0xF8), -*(f32 *)(wave + 0xF4));
            }
            j++;
        } while (j < 5);
    }
}
/* localdecomp:end func_L07_00310160 */

/* localdecomp:start func_L07_00310558 */
#include "vu0.h"
typedef struct {
    f32 w[0x1C];
    f32 f70;
    s32 t74;
    f32 f78;
    u8 b7C;
} S_00310558;
typedef struct {
    vu0_v4 m[4];
    s32 col[4];
    f32 uv[8];
    long x70, x78, x80, x88;
} __attribute__((aligned(16))) Q_00310558;

extern s32 annihilation_frame_counter;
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

/* Draw callback of the cone wave: draws a curved sheet of 5 by 10 quads at the wave's radius
   with a scrolling texture, fading with the fade timer, then three jittering lines of 28
   segments along the arc. */
void cone_wave_draw(u8 *moby) {
    Q_00310558 quad;
    vu0_v4 matrix[4];
    vu0_v4 angles;
    S_00310558 *pvars;
    f32 radius;
    f32 scroll;
    f32 pitch0, pitch1;
    f32 yaw0, yaw1;
    f32 alpha;
    f32 faded;
    f32 segment_start, segment_end, yaw, pitch, previous_yaw, previous_pitch;
    s32 alpha0, alpha1;
    s32 i, j, k, m;

    if (moby == 0 || moby[0x20] == 0xFE || moby[0x20] == 0xFD || *(s16 *)(moby + 0xAA) != 0xABE) {
        return;
    }
    pvars = *(S_00310558 **)(moby + 0x68);
    radius = pvars->f70 * pvars->f78;
    scroll = fast_fmod((f32)annihilation_frame_counter, 25.333334f) / 25.333334f;
    angles = *(vu0_v4 *)(moby + 0xF0);
    angles.x = 0.0f;
    matrix_from_angles(matrix, &angles);
    matrix[3] = *(vu0_v4 *)(moby + 0x10);
    quad.x78 = fx_tex0(0x15);
    quad.x80 = 0xFF9000000260L;
    quad.x88 = 0x8000000048L;
    quad.x70 = 0;
    for (i = 0; i < 5; i++) {
        pitch0 = (f32)i * 0.06981317f / 5.0f - 0.034906585f;
        pitch1 = (f32)(i + 1) * 0.06981317f / 5.0f - 0.034906585f;
        for (j = 0; j < 10; j++) {
            yaw0 = angle_wrap_front((f32)j * 1.3962634f / 10.0f) - 0.6981317f;
            yaw1 = angle_wrap_front((f32)(j + 1) * 1.3962634f / 10.0f) - 0.6981317f;
            quad.uv[0] = scroll + (fast_cos(yaw0) + 1.0f) * 0.5f;
            quad.uv[2] = scroll + (fast_cos(yaw1) + 1.0f) * 0.5f;
            quad.uv[4] = scroll + (fast_cos(yaw0) + 1.0f) * 0.5f;
            quad.uv[6] = scroll + (fast_cos(yaw1) + 1.0f) * 0.5f;
            quad.uv[1] = (fast_sin(pitch0) + 1.0f) * 0.5f;
            quad.uv[3] = (fast_sin(pitch0) + 1.0f) * 0.5f;
            quad.uv[5] = (fast_sin(pitch1) + 1.0f) * 0.5f;
            quad.uv[7] = (fast_sin(pitch1) + 1.0f) * 0.5f;
            if (pvars->t74 != 0) {
                alpha = (f32)pvars->t74 / 15.0f * 64.0f;
            } else {
                alpha = 64.0f;
            }
            alpha0 = (s32)(alpha * fast_sin((f32)i * 3.1415927f / 5.0f));
            alpha1 = (s32)(alpha * fast_sin((f32)(i + 1) * 3.1415927f / 5.0f));
            quad.col[0] = j != 0 ? (alpha0 << 24) | 0xA06060 : 0xA06060;
            quad.col[1] = j != 9 ? (alpha0 << 24) | 0xA06060 : 0xA06060;
            quad.col[2] = j != 0 ? (alpha1 << 24) | 0xA06060 : 0xA06060;
            quad.col[3] = j != 9 ? (alpha1 << 24) | 0xA06060 : 0xA06060;
            dir_from_angles(&quad.m[0], radius, yaw0, pitch0);
            dir_from_angles(&quad.m[1], radius, yaw1, pitch0);
            dir_from_angles(&quad.m[2], radius, yaw0, pitch1);
            dir_from_angles(&quad.m[3], radius, yaw1, pitch1);
            quad.m[0].w = 1.0f;
            quad.m[1].w = 1.0f;
            quad.m[2].w = 1.0f;
            quad.m[3].w = 1.0f;
            fx_quad_draw(&quad, matrix, 0);
        }
    }
    quad.x78 = fx_tex0(0xE);
    for (k = 0; k < 3; k++) {
        previous_pitch = previous_yaw = 0.0f;
        for (m = 0; m < 28; m++) {
            segment_start = angle_wrap_front((f32)m * 1.3962634f / 28.0f) - 0.6981317f;
            segment_end = angle_wrap_front((f32)(m + 1) * 1.3962634f / 28.0f) - 0.6981317f;
            yaw = rand_range(segment_start, segment_end);
            if (m == 0) {
                previous_yaw = segment_start;
            } else if (m == 27) {
                yaw = segment_end;
            }
            quad.uv[1] = 0.0f;
            quad.uv[3] = 0.0f;
            quad.uv[5] = 1.0f;
            quad.uv[7] = 1.0f;
            quad.uv[0] = (f32)m / 28.0f;
            quad.uv[4] = (f32)m / 28.0f;
            quad.uv[2] = (f32)(m + 1) / 28.0f;
            quad.uv[6] = (f32)(m + 1) / 28.0f;
            if (pvars->t74 != 0) {
                faded = quad.uv[5] - (f32)pvars->t74 / 15.0f;
            } else {
                faded = quad.uv[1];
            }
            if (faded < 0.0f) {
                faded = 0.0f;
            }
            quad.col[0] = quad.col[1] = quad.col[2] = quad.col[3] = colour_lerp(0x7FC04070, 0xFF0000, faded);
            pitch = pvars->w[m] * 0.017453292f * rand_range(-1.0f, 1.0f) * pvars->f78 * 3.0f;
            if (0.027925268f < pitch) {
                pitch = 0.027925268f;
            }
            if (pitch < -0.027925268f) {
                pitch = -0.027925268f;
            }
            if (m == 0) {
                previous_pitch = 0.0f;
            }
            dir_from_angles(&quad.m[0], radius, previous_yaw, previous_pitch);
            dir_from_angles(&quad.m[1], radius, yaw, pitch);
            dir_from_angles(&quad.m[2], radius, previous_yaw, previous_pitch);
            dir_from_angles(&quad.m[3], radius, yaw, pitch);
            previous_pitch = pitch;
            previous_yaw = yaw;
            quad.m[2].z -= 0.15f;
            quad.m[3].z -= 0.15f;
            quad.m[0].w = 1.0f;
            quad.m[1].w = 1.0f;
            quad.m[2].w = 1.0f;
            quad.m[3].w = 1.0f;
            fx_quad_draw(&quad, matrix, 0);
        }
    }
}
/* localdecomp:end func_L07_00310558 */
