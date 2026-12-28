#include "common.h"
#include "names/levels/data_24.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/moby/moby_dissolve_update.h"
#include "pvars/shared_moby.h"
#include "structs/moby.h"
#include "structs/vector.h"

/* localdecomp:start func_L24_003A97D8 */
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ u8 *ghosts[4];
    /* 0x14 */ s32 ghost_start[4];
    /* 0x24 */ f32 ghost_tint[4];
    /* 0x34 */ s32 spawn_timer;
    /* 0x38 */ s32 total;
    /* 0x3C */ s32 frames_left;
    /* 0x40 */ f32 progress;
    /* 0x44 */ s32 active;
    /* 0x48 */ s32 unk_48;
    /* 0x4C */ u8 colour[4];
} DissolveVars;

extern void get_moby_color(s32, s32 *, s32 *, s32 *);
extern s32 colour_lerp(s32, s32, f32);
extern s32 timer_tick(void *);
extern void moby_set_state(void *, s32, s32);
extern void particle_l03_emitter_update(void *, void *);
extern void draw_callback_add(void *, void *);
extern void moby_set_colour(void *, s32, s32, s32);
extern f32 rand_range(f32, f32);
extern void moby_remove(void *);
extern void moby_dissolve_init(struct Moby *);
extern void moby_dissolve_ghosts_update(struct Moby *);
extern u8 *moby_ghost_create(struct Moby *);
extern void dissolve_streaks_draw(struct Moby *);
extern const s32 dissolve_color_003A97D8;
__asm__(".extern D_L24_001DE430_003A97D8, 4");
extern const s32 dissolve_ghost_spawn_interval;
__asm__(".extern D_L24_001DE440, 4");
extern const f32 dissolve_opacity_003A97D8;
__asm__(".extern D_L24_001DE444_003A97D8, 4");
extern s32 frame_counter;
extern u8 dissolve_particle_emitter[] __attribute__((section(".sdata")));

/* Update function of a dissolving effect moby: over a countdown it tints and fades itself, keeps
   up to four drifting copies of itself alive and draws particles and streaks. After the
   countdown it waits for the copies to end, then removes itself. */
void moby_dissolve_update(struct Moby *moby) {
    DissolveVars *pvars = moby->pvar;
    s32 rgb[3];
    s32 i;
    s32 spawned;
    f32 remaining;
    s32 own_colour;
    s32 end_colour;

    if (pvars->active == 0) {
        return;
    }
    switch (moby->state) {
    case 0:
        moby_dissolve_init(moby);
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        pvars->progress = 1.0f - (f32)pvars->frames_left / (f32)pvars->total;
        get_moby_color(pvars->unk_00, &rgb[0], &rgb[1], &rgb[2]);
        end_colour = dissolve_color_003A97D8;
        own_colour = (rgb[2] << 16) | (rgb[1] << 8) | rgb[0];
        *(s32 *)pvars->colour = own_colour;
        *(s32 *)pvars->colour = colour_lerp(own_colour, end_colour, pvars->progress);
        remaining = 1.0f - pvars->progress;
        moby->opacity = dissolve_opacity_003A97D8 * remaining * remaining;
        moby_set_colour(moby, pvars->colour[0], pvars->colour[1], pvars->colour[2]);
        if (timer_tick(&pvars->spawn_timer)) {
            pvars->spawn_timer = dissolve_ghost_spawn_interval;
            spawned = 0;
            for (i = 0; i < 4 && !spawned; i++) {
                if (pvars->ghosts[i] == 0) {
                    spawned = 1;
                    if ((pvars->ghosts[i] = moby_ghost_create(moby)) != 0) {
                        pvars->ghost_start[i] = frame_counter;
                        pvars->ghost_tint[i] = rand_range(0.0f, 1.0f);
                    }
                }
            }
        }
        if (timer_tick(&pvars->frames_left)) {
            moby_set_state(moby, 2, -1);
        }
        particle_l03_emitter_update(dissolve_particle_emitter, moby);
        draw_callback_add(dissolve_streaks_draw, moby);
        break;
    case 2: {
        u8 **p = pvars->ghosts;
        s32 n;
        s32 all_gone = 1;
        for (n = 3; n >= 0; n--) {
            if (*p++ != 0) {
                all_gone = 0;
            }
        }
        if (all_gone) {
            moby_remove(moby);
            return;
        }
        break;
    }
    }
    moby_dissolve_ghosts_update(moby);
}
/* localdecomp:end func_L24_003A97D8 */

/* localdecomp:start func_L24_003A9A48 */
extern s32 dissolve_ghost_lifetime;
extern f32 dissolve_opacity;
extern s32 dissolve_color;
extern s32 dissolve_ghost_color_second;
extern f32 dissolve_ghost_stretch;
__asm__(".extern D_L24_001DE438, 4");
__asm__(".extern D_L24_001DE444, 4");
__asm__(".extern D_L24_001DE430, 4");
__asm__(".extern D_L24_001DE434, 4");
__asm__(".extern D_L24_001DE460, 4");
extern void mat3_from_euler_vu0(void *, void *);
extern void vec_scale(void *, void *, f32);

typedef struct {
    u8 pad0[4];
    u8 *ghosts[4];
    s32 ghost_start[4];
    f32 ghost_tint[4];
    u8 pad34[0xC];
    f32 progress;
    u8 pad44[8];
    s32 colour;
} DissolveGhostVars;

/* Ages the dissolve effect's ghost copies: removes those past their lifetime and fades, recolors
   and stretches the rest, alternating between stretching the first and the third matrix axis. */
void moby_dissolve_ghosts_update(struct Moby *moby)
{
    DissolveGhostVars *pvars = moby->pvar;
    s32 i;
    f32 age;
    u32 colour;

    for (i = 0; i < 4; i++) {
        if (pvars->ghosts[i] != 0) {
            age = (f32)(frame_counter - pvars->ghost_start[i]) / (f32)dissolve_ghost_lifetime;
            if (age > 1.0f) {
                moby_remove(pvars->ghosts[i]);
                pvars->ghosts[i] = 0;
            } else {
                pvars->ghosts[i][0x23] = dissolve_opacity * (1.0f - pvars->progress) * (1.0f - age);
                colour = colour_lerp(dissolve_color, dissolve_ghost_color_second, pvars->ghost_tint[i]);
                colour = colour_lerp(pvars->colour, colour, pvars->progress * age);
                moby_set_colour(pvars->ghosts[i], colour & 0xFF, (colour & 0xFF00) >> 8, (colour >> 16) & 0xFF);
                mat3_from_euler_vu0(pvars->ghosts[i] + 0xC0, &moby->rotation);
                if (!(i & 1)) {
                    vec_scale(pvars->ghosts[i] + 0xC0, pvars->ghosts[i] + 0xC0, 1.0f - pvars->progress * age);
                    vec_scale(pvars->ghosts[i] + 0xE0, pvars->ghosts[i] + 0xE0, pvars->progress * dissolve_ghost_stretch * age + 1.0f);
                } else {
                    vec_scale(pvars->ghosts[i] + 0xE0, pvars->ghosts[i] + 0xE0, 1.0f - pvars->progress * age);
                    vec_scale(pvars->ghosts[i] + 0xC0, pvars->ghosts[i] + 0xC0, pvars->progress * dissolve_ghost_stretch * age + 1.0f);
                }
            }
        }
    }
}
/* localdecomp:end func_L24_003A9A48 */

/* localdecomp:start func_L24_003A9C10 */
#include "vu0.h"
extern f32 dissolve_spread_radius;
extern f32 dissolve_particle_height_range;
extern f32 dissolve_particle_drift_base;
extern f32 dissolve_particle_drift_random;
extern f32 dissolve_particle_spin_random;
extern s32 dissolve_particle_color;
extern f32 D_L24_001DE47C_003A9C10;
extern f32 dissolve_particle_size_min;
__asm__(".extern D_L24_001DE464, 4");
__asm__(".extern D_L24_001DE468, 4");
__asm__(".extern D_L24_001DE46C, 4");
__asm__(".extern D_L24_001DE470, 4");
__asm__(".extern D_L24_001DE474, 4");
__asm__(".extern D_L24_001DE478, 4");
__asm__(".extern D_L24_001DE47C_003A9C10, 4");
__asm__(".extern D_L24_001DE480, 4");
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 color;
    /* 0x08 */ s8 unk_08;
    /* 0x09 */ u8 pad9;
    /* 0x0A */ s16 unk_0A;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ f32 unk_1C;
} DissolveParticle;
typedef struct {
    /* 0x00 */ u8 *moby;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s16 total;
    /* 0x0A */ u16 unk_0A;
    /* 0x0C */ u16 unk_0C;
    /* 0x0E */ u16 unk_0E;
} DissolveEmitterState;
/* Particle update callback of the dissolve effect's emitter: places a new particle around the
   moby at random, drifts it sideways, and sets its size and color from the particle's age. */
void dissolve_particle_update(DissolveParticle *particle, DissolveEmitterState *state) {
    extern f32 rand_range(f32, f32);
    extern f32 progress_ease_in(s32, s32, f32);
    extern f32 lerp(f32, f32, f32);
    extern s32 colour_lerp(s32, s32, f32);
    struct Moby *moby;
    u16 hw;
    f32 size, e, k, h, x;
    s32 col;
    s32 on;

    if (state == 0) {
        return;
    }
    moby = state->moby;
    on = state->unk_04;
    if (moby == 0 || on == 0) {
        return;
    }
    {
        size = moby->bsphere.w * 0.0009765625f;
        if (state->unk_0A & 1) {
            *(vu0_q *)&particle->unk_10 = *(vu0_q *)&moby->position;
#ifdef VERSION_KR
            particle->unk_10 += rand_range(dissolve_spread_radius * -size, dissolve_spread_radius * size);
#else
            particle->unk_10 += rand_range(-dissolve_spread_radius * size, dissolve_spread_radius * size);
#endif
            particle->unk_18 += rand_range(0.0f, dissolve_particle_height_range * size);
        }
        hw = state->unk_0C;
        if (hw & 1) {
            particle->unk_10 = particle->unk_10 + (dissolve_particle_drift_base + dissolve_particle_drift_random * (f32)(hw & 0xFF) * 0.00390625f);
        } else {
            particle->unk_10 = particle->unk_10 - (dissolve_particle_drift_base + dissolve_particle_drift_random * (f32)(hw & 0xFF) * 0.00390625f);
        }
        e = (f32)(state->unk_0E & 0xFF);
        h = e + (e + dissolve_particle_spin_random * (f32)state->total * (f32)(state->unk_0E >> 8) * 0.00390625f);
        particle->unk_08 = (s32)lerp(e, h, progress_ease_in(particle->unk_0A, state->total, 0.0f)) % 256;
        col = dissolve_particle_color & 0xFFFFFF;
        x = progress_ease_in(particle->unk_0A, state->total, 0.0f);
        particle->color = colour_lerp(dissolve_particle_color, col, x);
        if (state->unk_0A & 1) {
            particle->unk_0C = rand_range(dissolve_particle_size_min, D_L24_001DE47C_003A9C10);
        }
    }
}
/* localdecomp:end func_L24_003A9C10 */

/* localdecomp:start func_L24_003A9E20 */
extern s32 dissolve_emitter_registered;
extern f32 dissolve_streak_min_spacing;
__asm__(".extern D_L24_001DE43C, 4");
__asm__(".extern D_L24_001DE448, 4");
extern u8 dissolve_streak_draw_settings[] __attribute__((section(".sdata")));
extern s32 dissolve_streak_draw_mode;
extern void particle_emitter_init(u8 *, s32, s32, f32, s32, void *);
extern void quad_settings_init(u8 *);
extern void dissolve_particle_update();

typedef struct {
    u8 pad0[4];
    s32 ghosts[4];
    u8 pad14[0x50 - 0x14];
    f32 streak_pos[12];
} DissolveStreakInitVars;

/* Initializes the dissolve effect: registers its particle emitter the first time, picks 12
   random positions from 0 to 1 for the streaks, each kept at least `dissolve_streak_min_spacing` from the one
   before, prepares the quad settings and clears the ghost slots. */
void moby_dissolve_init(struct Moby *moby) {
    DissolveStreakInitVars *pvars = moby->pvar;
    s32 i;

    if (dissolve_emitter_registered == 0) {
        dissolve_emitter_registered = 1;
        particle_emitter_init(dissolve_particle_emitter, 100, 50, 2.2f, 4, dissolve_particle_update);
    }
    pvars->streak_pos[0] = rand_range(0.0f, 1.0f);
    for (i = 1; i < 12; i++) {
        pvars->streak_pos[i] = (1.0f - (dissolve_streak_min_spacing < pvars->streak_pos[i - 1] ? dissolve_streak_min_spacing : pvars->streak_pos[i - 1])) - (dissolve_streak_min_spacing < 1.0f - pvars->streak_pos[i - 1] ? dissolve_streak_min_spacing : 1.0f - pvars->streak_pos[i - 1]);
        pvars->streak_pos[i] = rand_range(0.0f, pvars->streak_pos[i]);
        if (pvars->streak_pos[i - 1] - (dissolve_streak_min_spacing < pvars->streak_pos[i - 1] ? dissolve_streak_min_spacing : pvars->streak_pos[i - 1]) < pvars->streak_pos[i]) {
            pvars->streak_pos[i] += (dissolve_streak_min_spacing < pvars->streak_pos[i - 1] ? dissolve_streak_min_spacing : pvars->streak_pos[i - 1]) + (dissolve_streak_min_spacing < 1.0f - pvars->streak_pos[i - 1] ? dissolve_streak_min_spacing : 1.0f - pvars->streak_pos[i - 1]);
        }
    }
    quad_settings_init(dissolve_streak_draw_settings);
    dissolve_streak_draw_mode = 0x65;
    for (i = 3; i >= 0; i--) {
        pvars->ghosts[i] = 0;
    }
}
/* localdecomp:end func_L24_003A9E20 */

/* localdecomp:start func_L24_003AA000 */
typedef struct {
    /* 0x00 */ Vec4f v[4];
    /* 0x40 */ u32 col[4];
    /* 0x50 */ u8 pad50[0x40];
} DissolveStreakQuad;

extern DissolveStreakQuad dissolve_streak_quad;
__asm__(".extern D_L24_001DE44C, 4");
__asm__(".extern D_L24_001DE450, 4");
__asm__(".extern D_L24_001DE454, 4");
__asm__(".extern D_L24_001DE458, 4");
__asm__(".extern D_L24_001DE45C, 4");
__asm__(".extern D_L24_001DE464, 4");
extern f32 dissolve_streak_height_max;
extern f32 dissolve_streak_height_min;
extern f32 dissolve_streak_length_ratio;
extern f32 dissolve_streak_window;
extern f32 dissolve_streak_width;
extern f32 angle_wrap_front(f32);
extern f32 fast_sin(f32);
extern f32 lerp(f32, f32, f32);
extern void quad_set_rect(f32 *m, s32 a1, f32 a, f32 b, f32 c, f32 d, f32 e);
extern void quad_apply_settings(void *, void *);
extern void fx_quad_draw(void *, void *, s32);

/* Draw callback of the dissolve effect: draws up to 12 vertical streak quads that rise from the
   moby as the effect progresses, each at its own random sideways position. */
void dissolve_streaks_draw(struct Moby *moby) {
    struct DissolveStreaksVars *pvars = moby->pvar;
    s32 i;
    s32 k;
    f32 window_start, window_end, window_t, height, streak_x, streak_z, half_width, progress;
    f32 *offset;
    Vec4f *vp;
    u32 grey = 0x808080;

    for (i = 0; i < 12; i++) {
        window_start = (1.0f - dissolve_streak_window) * (f32)i * 0.125f;
        window_end = window_start + dissolve_streak_window;
        progress = pvars->progress;
        if (window_end < progress || progress < window_start) {
            continue;
        }
        offset = (f32 *)(pvars->unk_50);
        offset += i;
        window_t = (progress - window_start) / (window_end - window_start);
        height = dissolve_streak_height_min + fast_sin(angle_wrap_front(*offset * 3.1415927f)) * (dissolve_streak_height_max - dissolve_streak_height_min);
        half_width = dissolve_spread_radius * moby->bsphere.w;
        streak_x = lerp(moby->position.x + half_width * -0.0009765f, moby->position.x + half_width * 0.0009765f, *offset);
        streak_z = lerp(moby->position.z - dissolve_streak_length_ratio * 0.5f * height,
                          moby->position.z + height + dissolve_streak_length_ratio * 0.5f * height, window_t);
        for (k = 0; k < 4; k++) {
            vp = &dissolve_streak_quad.v[k];
            vp->y = moby->position.y;
            vp->w = 1.0f;
        }

        dissolve_streak_quad.v[0].x = streak_x - dissolve_streak_width * 0.5f;
        dissolve_streak_quad.v[1].x = streak_x + dissolve_streak_width * 0.5f;
        dissolve_streak_quad.v[2].x = streak_x - dissolve_streak_width * 0.5f;
        dissolve_streak_quad.v[3].x = streak_x + dissolve_streak_width * 0.5f;
        dissolve_streak_quad.v[0].z = streak_z + dissolve_streak_length_ratio * 0.5f * height;
        if (moby->position.z + height < dissolve_streak_quad.v[0].z) {
            dissolve_streak_quad.v[0].z = moby->position.z + height;
        } else if (dissolve_streak_quad.v[0].z < moby->position.z) {
            dissolve_streak_quad.v[0].z = moby->position.z;
        }
        dissolve_streak_quad.v[1].z = streak_z + dissolve_streak_length_ratio * 0.5f * height;
        if (moby->position.z + height < dissolve_streak_quad.v[1].z) {
            dissolve_streak_quad.v[1].z = moby->position.z + height;
        } else if (dissolve_streak_quad.v[1].z < moby->position.z) {
            dissolve_streak_quad.v[1].z = moby->position.z;
        }
        dissolve_streak_quad.v[2].z = streak_z - dissolve_streak_length_ratio * 0.5f * height;
        if (moby->position.z + height < dissolve_streak_quad.v[2].z) {
            dissolve_streak_quad.v[2].z = moby->position.z + height;
        } else if (dissolve_streak_quad.v[2].z < moby->position.z) {
            dissolve_streak_quad.v[2].z = moby->position.z;
        }
        dissolve_streak_quad.v[3].z = streak_z - dissolve_streak_length_ratio * 0.5f * height;
        if (moby->position.z + height < dissolve_streak_quad.v[3].z) {
            dissolve_streak_quad.v[3].z = moby->position.z + height;
        } else if (dissolve_streak_quad.v[3].z < moby->position.z) {
            dissolve_streak_quad.v[3].z = moby->position.z;
        }
        for (k = 3; k >= 0; k--) {
            dissolve_streak_quad.col[k] = 0x80808080;
        }
        dissolve_streak_quad.col[0] = grey;
        dissolve_streak_quad.col[1] = grey;
        ((void (*)(f32 *, f32, f32, f32, f32, f32, s32))quad_set_rect)((f32 *)&dissolve_streak_quad, 0.0f, 1.0f, 0.0f, 1.0f, 0.0f, 1);
        quad_apply_settings(dissolve_streak_draw_settings, &dissolve_streak_quad);
        fx_quad_draw(&dissolve_streak_quad, 0, 0);
    }
}
/* localdecomp:end func_L24_003AA000 */
