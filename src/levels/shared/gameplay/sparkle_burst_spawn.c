#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/sparkle_burst_spawn.h"
#include "vu0.h"

typedef int u128_t __attribute__((mode(TI)));

typedef struct { s32 pad[0x14 / 4]; s32 i14; s32 i18; } GlowSequencePvars;
typedef struct { u8 pad[0x42]; u8 f42; u8 pad43[0x25]; GlowSequencePvars *p68; } GlowSequenceMoby;
typedef struct { u8 pad[0x70]; u128_t v70; } GlowSequenceCuboid;

typedef struct { f32 x, y, z, w; } SparkleBurstVector;

/* localdecomp:start func_L02_003B4A98 */
typedef struct { u8 pad0[0x24]; u8 *p24; u8 pad28[4]; f32 f2C; } GlowDrawMoby;
extern s32 level_frame_count;
extern u8 camera_position[];
extern f32 glow_particle_speed_min;
__asm__(".extern D_L02_001DDF14, 4");
extern f32 glow_particle_speed_max;
__asm__(".extern D_L02_001DDF18, 4");
extern f32 glow_particle_jitter_min;
__asm__(".extern D_L02_001DDF1C, 4");
extern f32 glow_particle_jitter_max;
__asm__(".extern D_L02_001DDF20, 4");
extern s32 glow_particle_life;
__asm__(".extern D_L02_001DDF24, 4");
extern s32 glow_particle_color;
__asm__(".extern D_L02_001DDF28, 4");
extern s32 glow_particle_second_color;
__asm__(".extern D_L02_001DDF2C, 4");
extern f32 glow_particle_size;
__asm__(".extern D_L02_001DDF30, 4");
extern f32 glow_particle_second_size;
__asm__(".extern D_L02_001DDF34, 4");
extern s32 glow_ring_color_from;
__asm__(".extern D_L02_001DDF38, 4");
extern s32 glow_ring_color_to;
__asm__(".extern D_L02_001DDF3C, 4");
extern f32 glow_ring_base_size;
__asm__(".extern D_L02_001DDF40, 4");
extern f32 glow_ring_size_step;
__asm__(".extern D_L02_001DDF44, 4");
extern s32 D_L02_001DDF48;
__asm__(".extern D_L02_001DDF48, 4");
extern s32 D_L02_001DDF4C;
__asm__(".extern D_L02_001DDF4C, 4");
extern s32 glow_collectible_glow_offset;
__asm__(".extern D_L02_001DDF50, 4");
extern void vec_rotate_by_matrix(void *, void *, void *);
extern s32 rand_below(s32);
extern void vec_random_direction_length(void *, f32, f32);
extern void particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern s32 colour_lerp(s32, s32, f32);
extern void particle_spawn_still(void *, s32, s32, s32, s32, s32, s32, s32, f32);


/* Ring sprites of the PAL build: the ring brightness runs on (t * 5 + 2) / 6, the 50 Hz time
   of the NTSC-U (0xFF - t) / 255. The helpers are the original's: inline and macro scopes put the
   ring loop over haifa's 100-insn region limit (notes count), so sched1 keeps every block on its
   own (no interblock motion) and loop.c leaves 255 in the loop (the alpha flip stays a branch). */
static inline s32 pal_time(s32 t) { return (t * 5 + 2) / 6; }
/* Returns ring j's color blend (0 to 0.5), pulsing with the frame counter `level_frame_count`. */
static inline f32 pulse(s32 j) {
    s32 phase = (level_frame_count + j * 20) & 0xFF;
    {
        s32 remaining = 212 - pal_time(phase);
        {
            f32 wave = 0.5f - (f32)remaining / 212.0f;
            return fabs_asm(wave);
        }
    }
}
/* Returns ring j's sprite size, scaled by the moby's scale relative to its class. */
static inline f32 ring_scale(GlowDrawMoby *moby, s32 j) {
    f32 base = glow_ring_base_size + (f32)j * glow_ring_size_step;
    {
        f32 moby_scale = moby->f2C / *(f32 *)(moby->p24 + 0x24);
        return base * moby_scale;
    }
}
#define LERPCOL(a, b, t) ({ s32 _a = (a), _b = (b); f32 _t = (t); func_0038DBD8(_a, _b, _t); })
#define SPRITE(p, c, al, x, y, s) ({ s32 _c = (c), _al = (al); f32 _s = (s); func_L01_0046C2E8(p, _c, _al, x, y, 2, 0, 0, _s); })
/* Adds the step b to a. */
static inline void vstep(vu0_v4 *position, vu0_v4 *step) { vec_add_ab(position, position, step); }
/* Returns ring j's alpha byte from the frame counter: doubled for rings 2 and 3, inverted for
   odd rings. */
static inline s32 ring_alpha(s32 j) {
    s32 alpha = (u8)level_frame_count;
    if (j & 2) alpha = alpha << 1;
    if (j & 1) alpha = 255 - alpha;
    return alpha & 0xFF;
}

/* Draws the object's glow: now and then sends out drifting particles from a point in front of
   it, then draws four pulsing ring sprites stepped away from the camera. */
void glow_collectible_florana_draw(GlowDrawMoby *moby) {
    vu0_v4 pos;
    vu0_v4 vel;
    vu0_v4 jitter;
    vu0_v4 ring_pos;
    vu0_v4 ring_step;
    s32 i;
    s32 j;

    vec_rotate_by_matrix(&pos, &glow_collectible_glow_offset, (u8 *)moby + 0xC0);
    vec_add_ab(&pos, &pos, (u8 *)moby + 0x10);
    if (rand_below(4) == 0) {
        vec_random_direction_length(&vel, glow_particle_speed_min * 0.020000001f, glow_particle_speed_max * 0.020000001f);
        particle_spawn_drift(&pos, &vel, glow_particle_color, glow_particle_size, glow_particle_life, rand_below(0xFF) & 0xFF, 0, 0x40, 0);
        for (i = 0; i < 3; i++) {
            vec_random_direction_length(&jitter, glow_particle_jitter_min * 0.020000001f, glow_particle_jitter_max * 0.020000001f);
            vec_add_ab(&vel, &vel, &jitter);
            particle_spawn_drift(&pos, &vel, glow_particle_second_color, glow_particle_second_size, glow_particle_life, rand_below(0xFF) & 0xFF, 0, 0x40, 0);
        }
    }
    vec_sub_ba(&ring_pos, camera_position, &pos);
    vec_set_length(&ring_pos, &ring_pos, -0.300000012f);
    vec_set_length(&ring_step, &ring_pos, 0.100000001f);
    vec_add_ab(&ring_pos, &ring_pos, &pos);
    for (j = 0; j < 4; j++) {
        s32 color = LERPCOL(glow_ring_color_from, glow_ring_color_to, pulse(j));
        SPRITE(&ring_pos, color, ring_alpha(j), D_L02_001DDF4C, D_L02_001DDF48, ring_scale(moby, j));
        vstep(&ring_pos, &ring_step);
    }
}
/* localdecomp:end func_L02_003B4A98 */

/* localdecomp:start func_L02_003B4D68 */
extern u8 hero[];
extern u8 mirror_mode_enabled;
extern s32 titanium_bolt_sequence_active;
#include "structs/phoenix_class.h"
extern void moby_update_bounds(void *);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern void fade_to_black(s32);
extern void hero_body_restore(s32);
extern void hero_teleport(void *, void *, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern void stream_voice_request(s32, s32);
extern void stream_voice_play_preloaded(void);
/* Starts this object's sequence when the hero reaches it: fades to black, teleports him next to
   it, sets up the scripted camera behind him, starts his animation and puts the moby in state 2
   with a 50-frame timer. */
void glow_collectible_florana_sequence_start(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 hero_pos[4];
    f32 hero_angles[4];
    f32 camera_pos[4];
    f32 camera_angles[4];
    u8 *ratchet;
    *(s32 *)(moby + 0x98) = 0;
    moby_update_bounds(moby);
    hero_pos[0] = fast_cos(*(f32 *)(vars + 0x2C)) * 2.5f;
    hero_pos[1] = fast_sin(*(f32 *)(vars + 0x2C)) * 2.5f;
    hero_pos[2] = 0.0f;
    vec_add_ab(hero_pos, hero_pos, vars + 0x20);
    qzero(hero_angles);
    hero_angles[2] = angle_add(*(f32 *)(vars + 0x2C), 3.1415927f);
    fade_to_black(8);
    ratchet = hero;
    if (ratchet[0x25E4] == 3) {
        hero_body_restore(0);
    }
    hero_teleport(hero_pos, hero_angles, 0x74, 0);
    moby_play_sound(0, 0, moby);
    camera_pos[0] = fast_cos(*(f32 *)(vars + 0x2C)) * 1.25f;
    camera_pos[1] = fast_sin(*(f32 *)(vars + 0x2C)) * 1.25f;
    camera_pos[2] = 0.0f;
    camera_pos[0] = camera_pos[0] + fast_cos(angle_add(*(f32 *)(vars + 0x2C), 1.5707964f)) * 4.0f;
    camera_pos[1] = camera_pos[1] + fast_sin(angle_add(*(f32 *)(vars + 0x2C), 1.5707964f)) * 4.0f;
    vec_add_ab(camera_pos, camera_pos, vars + 0x20);
    camera_pos[2] = camera_pos[2] + 1.0f;
    qzero(camera_angles);
    camera_angles[2] = angle_sub(*(f32 *)(vars + 0x2C), 1.5707964f);
    camera_scripted_set(0, camera_pos, camera_angles, 1, 0, 0);
    camera_scripted_set_position(0, camera_pos);
    camera_scripted_set_angles(0, camera_angles);
    *(u128_t *)(moby + 0x10) = *(u128_t *)(ratchet + 0x80);
    *(u128_t *)(moby + 0xF0) = *(u128_t *)(ratchet + 0x90);
    if (moby[0x43] != 1) {
        moby_anim_blend(moby, 1, 0, 0);
    }
    hero_anim_set(0x66, 0, 0.0f);
    if (mirror_mode_enabled != 0) {
        *(u16 *)(moby + 0x34) |= 0x8000;
    }
    ratchet[0x25F0] = 1;
    titanium_bolt_sequence_active = 1;
    moby[0x20] = 2;
    *(s32 *)(vars + 0x7C) = 0x32;
    if (sound_stream_state.i6C == 0) {
        if (sound_stream_state.i24 == -1 && sound_stream_state.i94 == 0) {
            stream_voice_request(0xEB8, 0);
        }
    }
    if (sound_stream_state.h76 == 0 && sound_stream_state.h9E == 3 && sound_stream_state.h98 < 0x1B58) {
        stream_voice_play_preloaded();
    }
}
/* localdecomp:end func_L02_003B4D68 */

/* localdecomp:start func_L02_003B5060 */
#include "vu0.h"

extern u8 hero[];
extern GlowSequenceCuboid *cuboids;
extern f32 moby_anim_frame_number(void *);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec3_lerp(f32 *, f32 *, f32 *, f32);
extern void camera_scripted_set_position(s32, void *);
extern void camera_scripted_set_angles(s32, void *);
/* Moves the scripted camera during the object's sequence, by the animation progress: between the
   two cuboids named in its pvars, or, if either is missing, in a 40-degree arc 5 units from the
   hero. */
void glow_collectible_florana_sequence_camera(GlowSequenceMoby *moby) {
    GlowSequencePvars *vars = moby->p68;
    f32 camera_pos[4];
    f32 camera_angles[4];
    f32 from_angles[4];
    f32 to_angles[4];
    f32 progress;
    f32 anim_frame;
    if (moby->f42 == 1) {
        anim_frame = moby_anim_frame_number(moby);
    } else {
        anim_frame = 170.0f;
    }
    progress = anim_frame / 170.0f;
    if (vars->i14 == -1 || vars->i18 == -1) {
        u8 *ratchet = hero;
        f32 bearing = angle_add(progress * 0.6981317f - 0.34906584f, *(f32 *)(ratchet + 0x98));
        camera_pos[0] = fast_cos(bearing) * 5.0f;
        camera_pos[1] = fast_sin(bearing) * 5.0f;
        camera_pos[2] = 0.0f;
        vec_add_ba(camera_pos, camera_pos, ratchet + 0x80);
        camera_pos[2] = camera_pos[2] + 1.0f;
        qzero(camera_angles);
        camera_angles[2] = angle_add(bearing, 3.14159f);
        camera_angles[1] = progress * -0.17f;
    } else {
        vec3_lerp(camera_pos, (f32 *)((u8 *)cuboids + (vars->i14 << 7) + 0x30), (f32 *)((u8 *)cuboids + (vars->i18 << 7) + 0x30), progress);
        *(u128_t *)from_angles = cuboids[vars->i14].v70;
        *(u128_t *)to_angles = cuboids[vars->i18].v70;
        camera_angles[2] = angle_add(angle_sub(to_angles[2], from_angles[2]) * progress, from_angles[2]);
        camera_angles[1] = angle_add(angle_sub(to_angles[1], from_angles[1]) * progress, from_angles[1]);
        camera_angles[0] = angle_add(angle_sub(to_angles[0], from_angles[0]) * progress, from_angles[0]);
    }
    camera_scripted_set_position(0, camera_pos);
    camera_scripted_set_angles(0, camera_angles);
}
/* localdecomp:end func_L02_003B5060 */

/* localdecomp:start func_L02_003B5268 */
typedef struct {
    u8 pad0[0x80];
    vu0_v4 f80;
    vu0_v4 f90;
    u8 padA0[0x1DC - 0xA0];
    s16 f1DC;
    u8 pad1DE[0xC08 - 0x1DE];
    u32 fC08;
} GlowSequenceHero;

extern u8 hero[];
extern s32 level_current_holostar;
__asm__(".extern D_001D545C_sda, 4");
extern f32 glow_collectible_trigger_distance;
__asm__(".extern D_L02_001DDF10, 4");
extern s32 titanium_bolt_sequence_active;
__asm__(".extern D_L02_001DE2DC, 4");
extern u8 glow_collectible_florana_taken[];
__asm__(".extern D_00142790, 16");
extern f32 coll_hit_point_florana[];
__asm__(".extern D_L02_001E8060, 16");
extern s32 D_L02_001DE6B8;
__asm__(".extern D_L02_001DE6B8, 16");
extern u8 hero_position[];
extern u16 help_slots[];

extern s32 coll_line(void *, void *, s32, void *, void *);
extern f32 rand_angle(void);
extern void moby_set_state(void *, s32, s32);
extern f32 vec_distance(void *, void *);
extern void glow_collectible_florana_sequence_start(u8 *);
extern f32 angle_add(f32, f32);
extern void glow_collectible_florana_draw(GlowDrawMoby *);
extern void moby_bob(void *, void *, void *, f32, f32, f32);
extern void stream_voice_play_preloaded(void);
extern void glow_collectible_florana_sequence_camera(GlowSequenceMoby *);
extern s32 rand_below(s32);
extern void moby_anim_blend(void *, s32, s32, s32);
extern void hero_anim_set(s32, s32, f32);
extern s32 timer_tick(void *);
extern void hero_teleport(void *, void *, s32, s32);
extern void camera_end_current(s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void sparkle_burst_spawn(f32 *, s32);
extern void message_show(s32, s32, s32);
extern void objectives_refresh_all(void);
extern s32 autosave_request(s32, s32);
extern void help_show(s32, s32);
extern void moby_sounds_stop(void *, s32);
extern void moby_remove(void *);

/* Update of the class 0x1D4D object: on setup drops it to the ground; state 1 spins and glows
   until the hero comes near; state 2 plays the sequence, then hides the object, hands control
   back, shows a message and sets a saved flag. Level 3 uses a simpler path. */
void glow_collectible_florana_update(u8 *moby) {
    u8 *vars;
    u8 *save_data;
    vu0_v4 probe_low;
    vu0_v4 probe_high;
    s32 i;

    vars = *(u8 **)(moby + 0x68);
    if (vars != 0) {
        if (level_current_holostar != 3) {
            if (moby[0x20] == 0) {
                if (glow_collectible_florana_taken[0] != 0) {
                    moby_remove(moby);
                    return;
                }
                *(vu0_v4 *)(vars + 0x20) = *(vu0_v4 *)(moby + 0x10);
                *(f32 *)(vars + 0x2C) = *(f32 *)(moby + 0xF8);
                probe_low = *(vu0_v4 *)(moby + 0x10);
                probe_high = *(vu0_v4 *)(moby + 0x10);
                probe_high.z += 1.0f;
                probe_low.z -= 1.0f;
                if (coll_line(&probe_high, &probe_low, 2, moby, 0) != 0) {
                    *(f32 *)(moby + 0x18) = coll_hit_point_florana[2] + 0.5f;
                }
                *(f32 *)(moby + 0xF0) = rand_angle();
                *(f32 *)(moby + 0xF4) = rand_angle();
                *(f32 *)(moby + 0xF8) = rand_angle();
                *(f32 *)(moby + 0xFC) = rand_angle();
                *(f32 *)(vars + 8) = *(f32 *)(moby + 0x18);
                moby_set_state(moby, 1, -1);
            } else if (moby[0x20] == 1) {
                if (vec_distance(hero_position, moby + 0x10) <= glow_collectible_trigger_distance) {
                    glow_collectible_florana_sequence_start(moby);
                }
            }
            if (moby[0x20] == 1) {
                *(f32 *)(moby + 0xF0) = angle_add(*(f32 *)(moby + 0xF0), 0.041887905f);
                *(f32 *)(moby + 0xF4) = angle_add(*(f32 *)(moby + 0xF4), 0.013962635f);
                *(f32 *)(moby + 0xF8) = angle_add(*(f32 *)(moby + 0xF8), 0.0069813174f);
                *(f32 *)(moby + 0xFC) = angle_add(*(f32 *)(moby + 0xFC), 0.03141593f);
                glow_collectible_florana_draw((GlowDrawMoby *)moby);
                moby_bob(moby, vars, vars + 4, 0.25f, 0.02792527f, *(f32 *)(vars + 8));
                *(u16 *)(moby + 0x96) = 0;
            } else if (moby[0x20] == 2) {
                if (sound_stream_state.h76 == 0 && sound_stream_state.h9E == 3 && sound_stream_state.h98 < 0x1B58) {
                    stream_voice_play_preloaded();
                }
                D_L02_001DE6B8 = 1;
                ((GlowSequenceHero *)hero)->f1DC = 3;
                glow_collectible_florana_sequence_camera((GlowSequenceMoby *)moby);
                *(vu0_v4 *)(moby + 0x10) = ((GlowSequenceHero *)hero)->f80;
                *(vu0_v4 *)(moby + 0xF0) = ((GlowSequenceHero *)hero)->f90;
                if (moby[0x42] == 1) {
                    if (rand_below(10) == 0) {
                        glow_collectible_florana_draw((GlowDrawMoby *)moby);
                    }
                    if (moby[0x60] & 2) {
                        if (moby[0x43] != 0) {
                            moby_anim_blend(moby, 0, 0, 0);
                        }
                        moby[0x31] = 0;
                        *(u16 *)(moby + 0x34) |= 1;
                        for (i = 3; i >= 0; i--) {
                            glow_collectible_florana_draw((GlowDrawMoby *)moby);
                        }
                    }
                }
                if (((GlowSequenceHero *)hero)->fC08 & 2) {
                    hero_anim_set(0, 0, 25.0f);
                }
                if (moby[0x42] == 0) {
                    if (timer_tick(vars + 0x7C) != 0) {
                        titanium_bolt_sequence_active = 0;
                        hero_teleport(&((GlowSequenceHero *)hero)->f80, &((GlowSequenceHero *)hero)->f90, 0, 0);
                        camera_end_current(0, 0);
                        moby_play_sound(0, 0, moby);
                        sparkle_burst_spawn((f32 *)(moby + 0x10), 10);
                        message_show(0x12A7, 417, 0);
                        glow_collectible_florana_taken[0] = 1;
                        objectives_refresh_all();
                        autosave_request(0, -1);
                        save_data = (u8 *)help_slots;
                        if (*(u16 *)(save_data + 0xC540) == 0) {
                            help_show(0x1070, 0xDF);
                        }
                        *(s32 *)(moby + 0x98) = 0;
                        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
                        moby_sounds_stop(moby, 1);
                        moby_remove(moby);
                    }
                }
            }
        } else if (moby[0x20] == 0) {
            moby[0x20] = 1;
            if (glow_collectible_florana_taken[0] == 0) {
                *(s32 *)(moby + 0x98) = 0;
                *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
                moby_sounds_stop(moby, 1);
            } else {
                *(f32 *)(moby + 0xF4) = angle_add(*(f32 *)(moby + 0xF4), 1.5707964f);
                *(f32 *)(moby + 0x18) = *(f32 *)(moby + 0x18) + 0.35f;
                *(u16 *)(moby + 0x34) &= 0xFFBE;
                *(u16 *)(moby + 0x34) |= *(u16 *)(*(u8 **)(moby + 0x24) + 0x44) & 0x1000;
                *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
            }
        }
    }
}
/* localdecomp:end func_L02_003B5268 */

/* localdecomp:start func_L02_003B5710 */
#include "vu0.h"
extern u8 camera_position[];
extern void vec_set_length(void *, void *, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern f32 rand_range(f32, f32);
extern s32 rand_below(s32);
extern f32 rand_range_signed(f32, f32);
extern u8 *particle_spawn_sparkle(f32 *, f32, s32, f32, f32, s32, s32, s32, f32 *, s32);


/* Throws a burst of count pairs of sparkle particles from just in front of pos (toward the
   camera), fanned within 60 degrees of the camera direction and rising. Also jitters pos itself
   by up to 0.15 units an axis. */
void sparkle_burst_spawn(f32 *pos, s32 count) {
    f32 velocity[4], origin[4];
    SparkleBurstVector to_camera;
    SparkleBurstVector up_axis;
    f32 camera_offset[4];
    f32 size, zero, angle, frame_step;
    s32 spin_sign;
    s32 i;
    u8 *particle;

    vec_sub_ab(&to_camera, camera_position, pos);
    vec_set_length(camera_offset, &to_camera, 0.3f);
    to_camera.z = 0;
    up_axis.x = 0;
    up_axis.y = 0;
    up_axis.z = 1.0f;
    up_axis.w = 1.0f;
    i = 0;
    if (count > 0) {
    frame_step = 0.020000001f;
    zero = to_camera.z;
    for (; i < count; i++) {
        size = rand_range(0.5f, 2.0f);
        spin_sign = rand_below(2);
        if (!spin_sign) spin_sign--;
        angle = rand_range(-1.0471976f, 1.0471976f);
        vec_rotate_axis(velocity, &to_camera, &up_axis, angle);
        vec_set_length(velocity, velocity, rand_range(0.05f, 3.0f) * frame_step);
        velocity[2] = rand_range(1.0f, 5.0f) * frame_step;
        vec_add_ab(origin, pos, camera_offset);
        pos[0] += rand_range_signed(zero, 0.15f);
        pos[1] += rand_range_signed(zero, 0.15f);
        pos[2] += rand_range_signed(zero, 0.15f);
        particle = particle_spawn_sparkle(origin, size * 0.1f, 0x32, size, 0.0028800003f, 0xDD10FFFF, 0, spin_sign, velocity, 0);
        if (particle) particle[9] = 0x74;
        particle = particle_spawn_sparkle(origin, size * 0.07f, 0x32, size * 0.7f, 0.0028800003f, 0xDD10FFFF, 1, -spin_sign, velocity, 0);
        if (particle) particle[9] = 0x74;
    }
    }
}
/* localdecomp:end func_L02_003B5710 */
