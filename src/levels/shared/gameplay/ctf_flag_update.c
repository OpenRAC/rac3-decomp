#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/globals_network.h"
#include "structs/mp_match.h"
#include "structs/particle.h"

/* localdecomp:start func_L40_00430928 */
typedef int u128_00430928 __attribute__((mode(TI)));
typedef union CtfFlagDecodeBuffer {
    u8 b[8];
    u32 w[2];
} CtfFlagDecodeBuffer;
typedef struct CtfFlagRotation {
    f32 x, y, z, w;
} CtfFlagRotation __attribute__((aligned(16)));


typedef struct CtfFlagVars {
    u128_00430928 unk_00;
    s32 mp_player_index;
    s16 team;
    s16 unk_16;
    s32 cuboid_index;
    u8 pad1C[0x20 - 0x1C];
    u128_00430928 unk_20;
} CtfFlagVars;


typedef struct CtfFlagGuber {
    u8 pad0[0x28];
    s32 team;
} CtfFlagGuber;


__asm__(".extern D_L40_00241640, 16");
extern struct MpMatchSettings *mp_match_settings_l40;
extern struct MpPlayerTable *mp_player_table[] __attribute__((section(".sdata")));
extern u8 scramble_table[];
__asm__(".extern D_L40_00248500, 16");
extern u8 *level_cuboids_l40;
__asm__(".extern D_L40_0024845C, 16");
extern u8 *moby_array;
extern s32 *ctf_flag_moby_indices __attribute__((section(".data")));
__asm__(".extern D_L40_002479D0, 4");
extern f32 ctf_flag_touch_radius;
extern void moby_remove(void *);
extern s32 moby_make_guber(void *, s32, s32);
extern void mat3_from_euler_vu0(void *, void *);
extern void moby_set_state(void *, s32, s32);
extern s32 flag_event_pending_drop(s32);
extern void flag_event_send_drop(u8 *);
extern s32 flag_event_pending_return(s32);
extern f32 vec_distance_squared(void *, void *);
extern s32 flag_is_at_home(void *);
extern void flag_event_send_return(s32, s32, u8);
extern s32 text_get(s32);
extern void hud_label_show(s32, s32, s32);

/* the 5-step byte decode of an obfuscated u32, as in matched `mp_is_valid_target` */
static __inline__ u32 dec_00430928(u8 *scrambled) {
    CtfFlagDecodeBuffer buf;
    u32 low_word;
    u32 high_word;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*scrambled == 0) {
        return 0;
    }
    n = *scrambled;
    k = ((u32)scrambled - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = scramble_table[m + ((k + i) & 7) * 255];
    }
    low_word = buf.w[0] ^ (u32)scrambled;
    high_word = buf.w[1] ^ low_word;
    buf.w[0] = low_word;
    buf.w[1] = high_word;
    return high_word;
}

/*
 * Moby update of a Capture the Flag flag (class 0x1C2F is team 1's, else team 0's; only when the
 * game mode word `mp_match_settings_l40` +0x180 is 1, otherwise it removes itself). State 0 makes
 * it a guber, stores its home position and facing and sets its team; state 1 is dropped on the
 * ground (clears the carrier pointers); state 2 is carried: it follows the carrier (w10 = player
 * slot), returns the flag when the carrier died, left or lost it, and when the carrier reaches its
 * own base (`ctf_flag_touch_radius` radius) with its own flag home it scores
 * (`flag_event_send_return`), otherwise shows the hint text 0x1709. The static decoders read
 * values the game keeps scrambled in the player struct.
 * @param o the flag moby.
 */
void ctf_flag_update(struct Moby *flag) {
    s32 game_mode = mp_match_settings_l40->mode;
    CtfFlagVars *vars = *(struct CtfFlagVars **)&flag->pvar;
    struct MpPlayerTable *carrier;
    u8 in_vehicle;
    f32 radius_squared;

    if (game_mode != 1) {
        moby_remove(flag);
        return;
    }
    switch (flag->state) {
    case 0: {
        CtfFlagGuber *guber = (CtfFlagGuber *)moby_make_guber(flag, -1, 1);
        s32 team = 0;
        CtfFlagRotation home_rotation;
        if (flag->oclass == 0x1C2F) {
            team = 1;
        }
        vars->unk_16 = 0;
        vars->team = team;
        guber->team = team;
        flag->update_dist = 0xFF;
        vars->unk_00 = *(vu0_q *)&flag->position;
        vars->unk_20 = *(vu0_q *)&flag->rotation;
        vars->mp_player_index = -1;
        flag->mode_flags |= 0x100;
        {
            *(u128_00430928 *)&home_rotation = vars->unk_20;
            home_rotation.y = home_rotation.y + -DEG_TO_RAD(90.0f);
            mat3_from_euler_vu0(flag->matrix, &home_rotation);
            moby_set_state(flag, 1, -1);
        }
        break;
    }
    case 1: {
        s32 j;
        for (j = 0; j < 8; j++) {
            if (mp_player_table[j] != 0 && mp_player_table[j]->unk_251C == flag) {
                mp_player_table[j]->unk_251C = 0;
            }
        }
        break;
    }
    case 2:
        carrier = mp_player_table[vars->mp_player_index];
        if (carrier == 0) {
            if (flag_event_pending_drop((s32)flag) == 0) {
                flag_event_send_drop((u8 *)flag);
            }
            break;
        }
        if (carrier->unk_1A14 == 0) {
            break;
        }
        if (flag_event_pending_drop((s32)flag) == 0) {
            if ((dec_00430928(&carrier->unk_19E6) ^ 0x14) == 0 || (dec_00430928(&carrier->unk_19E4) ^ 0x7A) == 0
                || (in_vehicle = carrier->unk_2530 != 0 ? (carrier->unk_2530[0x27B] != 0 && (dec_00430928(&carrier->unk_19E4) ^ 0x31) == 0) : 0)
                || carrier->unk_251C == 0 || (carrier->unk_2528 != 0 && carrier->unk_2528->unk_2D8 == carrier)) {
                flag_event_send_drop((u8 *)flag);
            }
        }
        if (flag_event_pending_return((s32)flag) != 0) {
            break;
        }
        radius_squared = ctf_flag_touch_radius;
        radius_squared = radius_squared * radius_squared;
        if (vec_distance_squared(&*(vu0_q *)&flag->position, level_cuboids_l40 + (vars->cuboid_index << 7) + 0x30) < radius_squared) {
            u8 *own_flag = moby_array + ((vars->team == 0 ? ctf_flag_moby_indices[1] : ctf_flag_moby_indices[0]) << 8);
            if (mp_match_settings_l40->options.variant == 1 || flag_is_at_home(own_flag) != 0) {
                flag_event_send_return((s32)flag, 1, vars->mp_player_index);
            } else {
                carrier = mp_player_table[vars->mp_player_index];
                if (carrier != 0 && carrier->unk_1A14 != 0) {
                    hud_label_show(text_get(0x1709), -1, carrier->player);
                }
            }
        }
        break;
    }
}
/* localdecomp:end func_L40_00430928 */

/* localdecomp:start func_L40_00430DD0 */
#include "vu0.h"
/* from `explosion_l05_burst_spawn` (src/levels/05_daxx/effects/explosion_l05_burst_spawn.c), with its constants read from tuning globals */
extern void rand_direction(void *, f32, f32);
extern s32 rand_below_mp(s32);
extern s32 rand_int_mp(s32, s32);
extern f32 rand_range_mp(f32, f32);
extern void vec_scale(void *, void *, f32);
extern void fire_burst_spawn(void *, void *, f32, s32, f32, s32, f32, s32, s32, s32, s32);
extern struct Particle *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern void explosion_spawn(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern u8 particle_texture_table[];
__asm__(".extern D_L40_0029AF58, 16");
extern f32 explosion_burst_flame_speed;
extern s32 explosion_burst_flame_count;
extern s32 explosion_burst_flame_life;
extern f32 explosion_burst_flame_radius;
extern f32 explosion_burst_spark_speed;
extern f32 explosion_burst_trail_speed_scale;
extern f32 explosion_burst_spark_size;
extern s32 explosion_burst_spark_life;
extern s32 explosion_burst_trail_life;
extern f32 explosion_burst_spark_gravity;
extern f32 explosion_burst_trail_gravity;
extern s32 explosion_burst_blend_odds;

typedef struct {
    /* 0x000 */ u8 pad_00[0x184];
    /* 0x184 */ u8 *unk_184;
} CtfFlagUpdateData;

__asm__(".extern D_L40_002479D4, 4");
__asm__(".extern D_L40_002479D8, 4");
__asm__(".extern D_L40_002479DC, 4");
__asm__(".extern D_L40_002479E0, 4");
__asm__(".extern D_L40_002479E4, 4");
__asm__(".extern D_L40_002479E8, 4");
__asm__(".extern D_L40_002479EC, 4");
__asm__(".extern D_L40_002479F0, 4");
__asm__(".extern D_L40_002479F4, 4");
__asm__(".extern D_L40_002479F8, 4");
__asm__(".extern D_L40_002479FC, 4");
__asm__(".extern D_L40_00247A00, 4");

/*
 * Spawns an explosion at a point: a flash (`fire_burst_spawn`), now and then a full explosion
 * (chance 1 in explosion_chance, 0 for never) and n pairs of spinning sprites with random
 * direction and size. Tuning values come from the globals `explosion_burst_flame_speed` to
 * `explosion_burst_blend_odds`. scale sizes the whole effect, pos is where it goes off, n is the
 * number of sprite pairs and flash_arg is passed on to the flash.
 */
void explosion_burst_effect(f32 scale, u8 *pos, s32 n, s32 flash_arg, s32 explosion_chance) {
    u8 velocity[0x10];
    struct Particle *sprite;

    rand_direction(velocity, explosion_burst_flame_speed * 0.5f * 0.020000001f, explosion_burst_flame_speed * 0.020000001f);
    fire_burst_spawn(pos, velocity, -1e+05f, explosion_burst_flame_life, scale * explosion_burst_flame_radius, 7, -5.0f, 5, explosion_burst_flame_count, flash_arg, 0);
    if (explosion_chance > 0) {
        if (rand_below_mp(explosion_chance) == 0) {
            explosion_spawn(pos, scale * 0.6f, 0, 2, 2, 2, 1, 2, 1, 0.0f, 0.0f, 0.0f,
                0, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF,
                0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        }
    }
    if (n > 0) {
        CtfFlagUpdateData *tb = particle_texture_table;
        do {
            rand_direction(velocity, explosion_burst_spark_speed * 0.5f * 0.020000001f, explosion_burst_spark_speed * 0.020000001f);
            {
                s32 k = (explosion_burst_spark_life * 5 + 2) / 6;
                s32 m = rand_int_mp(-2, 2);
                f32 f20 = explosion_burst_spark_size * scale * 2.1e+05f;
                f32 t = rand_range_mp(explosion_burst_spark_gravity * 0.6f, explosion_burst_spark_gravity);
                sprite = particle_spawn_spinning_sprite(pos, velocity, k, m, 0x7F407FFF, 0x407FFF, f20, f20, t, 0);
                if (sprite != 0) {
                    sprite->draw_range = 0xF2;
                    sprite->blend = rand_below_mp(explosion_burst_blend_odds) ? 0x44 : 0x48;
                    sprite->texture = ((u8 *)tb->unk_184)[3];
                }
            }
            if (rand_below_mp(4)) {
                s32 k;
                s32 m;
                f32 s, f20, f21, t;
                vec_scale(velocity, velocity, explosion_burst_trail_speed_scale);
                ((vu0_v4 *)velocity)->z = fabs_asm(((vu0_v4 *)velocity)->z);
                k = (explosion_burst_trail_life * 5 + 2) / 6;
                m = rand_int_mp(-2, 2);
                s = explosion_burst_spark_size * scale;
                f20 = s * 0.3f * 2.1e+05f;
                f21 = s * 0.04f * 2.1e+05f;
                t = rand_range_mp(explosion_burst_trail_gravity * 0.6f, explosion_burst_trail_gravity);
                sprite = particle_spawn_spinning_sprite(pos, velocity, k, m, 0x7F0048FF, 0x48FF, f20, f21, t, 0);
                if (sprite != 0) {
                    sprite->draw_range = 0xF2;
                    sprite->blend = rand_below_mp(explosion_burst_blend_odds) ? 0x44 : 0x48;
                    sprite->texture = ((u8 *)tb->unk_184)[3];
                }
            }
            n--;
        } while (n != 0);
    }
}
/* localdecomp:end func_L40_00430DD0 */
