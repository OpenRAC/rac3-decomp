#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_05.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L40_00430928 */
typedef int u128_00430928 __attribute__((mode(TI)));
typedef union CtfFlagDecodeBuffer {
    u8 b[8];
    u32 w[2];
} CtfFlagDecodeBuffer;
typedef struct CtfFlagRotation {
    f32 x, y, z, w;
} CtfFlagRotation __attribute__((aligned(16)));

typedef struct FlagCarrierVehicle {
    u8 pad0[0x2D8];
    struct FlagCarrierPlayer *p2D8;
} FlagCarrierVehicle;

typedef struct FlagCarrierPlayer {
    u8 pad0[0x19E4];
    u8 b19E4;
    u8 pad19E5;
    u8 b19E6;
    u8 pad19E7[0x1A14 - 0x19E7];
    u8 b1A14;
    u8 pad1A15[0x24C9 - 0x1A15];
    u8 b24C9;
    u8 pad24CA[0x251C - 0x24CA];
    void *p251C;
    u8 pad2520[0x2528 - 0x2520];
    FlagCarrierVehicle *p2528;
    u8 pad252C[0x2530 - 0x252C];
    u8 *p2530;
} FlagCarrierPlayer;

typedef struct CtfFlagVars {
    u128_00430928 q0;
    s32 w10;
    s16 h14;
    s16 h16;
    s32 w18;
    u8 pad1C[0x20 - 0x1C];
    u128_00430928 q20;
} CtfFlagVars;

typedef struct CtfFlagMoby {
    u8 pad0[0x10];
    u128_00430928 q10;
    u8 b20;
    u8 pad21[0x30 - 0x21];
    u8 b30;
    u8 pad31[0x34 - 0x31];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    CtfFlagVars *p68;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
    u8 padAC[0xC0 - 0xAC];
    u8 bC0[0x30];
    u128_00430928 qF0;
} CtfFlagMoby;

typedef struct CtfFlagGuber {
    u8 pad0[0x28];
    s32 w28;
} CtfFlagGuber;

typedef struct CtfMatchSettings {
    u8 pad0[0x180];
    s32 w180;
    u8 pad184[0x196 - 0x184];
    s8 b196;
} CtfMatchSettings;

__asm__(".extern D_L40_00241640, 16");
extern CtfMatchSettings *mp_match_settings_l40;
extern FlagCarrierPlayer *mp_player_table[] __attribute__((section(".sdata")));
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

/* ctf_flag_update: Moby update of a Capture the Flag flag (class 0x1C2F is team 1's, else team 0's; only when the game mode word `mp_match_settings_l40` +0x180 is 1, otherwise it removes itself). State 0 makes it a guber, stores its home position and facing and sets its team (+0x14);
 * state 1 is dropped on the ground (clears the carrier pointers); state 2 is carried: it follows the carrier (w10 = player slot), returns the flag when the carrier died, left or lost it, and when the carrier reaches its own base (`ctf_flag_touch_radius` radius) with its own flag home it scores
 * (`flag_event_send_return`), otherwise shows the hint text 0x1709.
 * The static decoders read values the game keeps scrambled in the player struct (+0x19E4, +0x19E6, +0x2476, +0x2554).
 * @param o the flag moby.
 */
void ctf_flag_update(CtfFlagMoby *flag) {
    s32 game_mode = mp_match_settings_l40->w180;
    CtfFlagVars *vars = flag->p68;
    FlagCarrierPlayer *carrier;
    u8 in_vehicle;
    f32 radius_squared;

    if (game_mode != 1) {
        moby_remove(flag);
        return;
    }
    switch (flag->b20) {
    case 0: {
        CtfFlagGuber *guber = (CtfFlagGuber *)moby_make_guber(flag, -1, 1);
        s32 team = 0;
        CtfFlagRotation home_rotation;
        if (flag->hAA == 0x1C2F) {
            team = 1;
        }
        vars->h16 = 0;
        vars->h14 = team;
        guber->w28 = team;
        flag->b30 = 0xFF;
        vars->q0 = flag->q10;
        vars->q20 = flag->qF0;
        vars->w10 = -1;
        flag->h34 |= 0x100;
        {
            *(u128_00430928 *)&home_rotation = vars->q20;
            home_rotation.y = home_rotation.y + -1.5707964f;
            mat3_from_euler_vu0(flag->bC0, &home_rotation);
            moby_set_state(flag, 1, -1);
        }
        break;
    }
    case 1: {
        s32 j;
        for (j = 0; j < 8; j++) {
            if (mp_player_table[j] != 0 && mp_player_table[j]->p251C == flag) {
                mp_player_table[j]->p251C = 0;
            }
        }
        break;
    }
    case 2:
        carrier = mp_player_table[vars->w10];
        if (carrier == 0) {
            if (flag_event_pending_drop((s32)flag) == 0) {
                flag_event_send_drop((u8 *)flag);
            }
            break;
        }
        if (carrier->b1A14 == 0) {
            break;
        }
        if (flag_event_pending_drop((s32)flag) == 0) {
            if ((dec_00430928(&carrier->b19E6) ^ 0x14) == 0 || (dec_00430928(&carrier->b19E4) ^ 0x7A) == 0
                || (in_vehicle = carrier->p2530 != 0 ? (carrier->p2530[0x27B] != 0 && (dec_00430928(&carrier->b19E4) ^ 0x31) == 0) : 0)
                || carrier->p251C == 0 || (carrier->p2528 != 0 && carrier->p2528->p2D8 == carrier)) {
                flag_event_send_drop((u8 *)flag);
            }
        }
        if (flag_event_pending_return((s32)flag) != 0) {
            break;
        }
        radius_squared = ctf_flag_touch_radius;
        radius_squared = radius_squared * radius_squared;
        if (vec_distance_squared(&flag->q10, level_cuboids_l40 + (vars->w18 << 7) + 0x30) < radius_squared) {
            u8 *own_flag = moby_array + ((vars->h14 == 0 ? ctf_flag_moby_indices[1] : ctf_flag_moby_indices[0]) << 8);
            if (mp_match_settings_l40->b196 == 1 || flag_is_at_home(own_flag) != 0) {
                flag_event_send_return((s32)flag, 1, vars->w10);
            } else {
                carrier = mp_player_table[vars->w10];
                if (carrier != 0 && carrier->b1A14 != 0) {
                    hud_label_show(text_get(0x1709), -1, carrier->b24C9);
                }
            }
        }
        break;
    }
}
/* localdecomp:end func_L40_00430928 */

/* localdecomp:start func_L40_00430DD0 */
#include "vu0.h"
/* from `explosion_l05_burst_spawn` (src/levels/05_daxx/L05_003AFC08.c), with its constants read from tuning globals */
extern void rand_direction(void *, f32, f32);
extern s32 rand_below_mp(s32);
extern s32 rand_int_mp(s32, s32);
extern f32 rand_range_mp(f32, f32);
extern void vec_scale(void *, void *, f32);
extern void fire_burst_spawn(void *, void *, f32, s32, f32, s32, f32, s32, s32, s32, s32);
extern u8 *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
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

/* explosion_burst_effect: spawns an explosion at a point: a flash (`fire_burst_spawn`), now and
   then a full explosion (chance 1 in explosion_chance, 0 for never) and n pairs of spinning
   sprites with random direction and size. Tuning values come from the globals `explosion_burst_flame_speed` to
   `explosion_burst_blend_odds`. scale sizes the whole effect, pos is where it goes off, n is the number of
   sprite pairs and flash_arg is passed on to the flash. */
void explosion_burst_effect(f32 scale, u8 *pos, s32 n, s32 flash_arg, s32 explosion_chance) {
    u8 velocity[0x10];
    u8 *sprite;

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
        u8 *tb = particle_texture_table;
        do {
            rand_direction(velocity, explosion_burst_spark_speed * 0.5f * 0.020000001f, explosion_burst_spark_speed * 0.020000001f);
            {
                s32 k = (explosion_burst_spark_life * 5 + 2) / 6;
                s32 m = rand_int_mp(-2, 2);
                f32 f20 = explosion_burst_spark_size * scale * 2.1e+05f;
                f32 t = rand_range_mp(explosion_burst_spark_gravity * 0.6f, explosion_burst_spark_gravity);
                sprite = particle_spawn_spinning_sprite(pos, velocity, k, m, 0x7F407FFF, 0x407FFF, f20, f20, t, 0);
                if (sprite != 0) {
                    sprite[9] = 0xF2;
                    sprite[3] = rand_below_mp(explosion_burst_blend_odds) ? 0x44 : 0x48;
                    sprite[2] = ((u8 *)*(u8 **)(tb + 0x184))[3];
                }
            }
            if (rand_below_mp(4)) {
                s32 k;
                s32 m;
                f32 s, f20, f21, t;
                vec_scale(velocity, velocity, explosion_burst_trail_speed_scale);
                *(f32 *)(velocity + 8) = fabs_asm(*(f32 *)(velocity + 8));
                k = (explosion_burst_trail_life * 5 + 2) / 6;
                m = rand_int_mp(-2, 2);
                s = explosion_burst_spark_size * scale;
                f20 = s * 0.3f * 2.1e+05f;
                f21 = s * 0.04f * 2.1e+05f;
                t = rand_range_mp(explosion_burst_trail_gravity * 0.6f, explosion_burst_trail_gravity);
                sprite = particle_spawn_spinning_sprite(pos, velocity, k, m, 0x7F0048FF, 0x48FF, f20, f21, t, 0);
                if (sprite != 0) {
                    sprite[9] = 0xF2;
                    sprite[3] = rand_below_mp(explosion_burst_blend_odds) ? 0x44 : 0x48;
                    sprite[2] = ((u8 *)*(u8 **)(tb + 0x184))[3];
                }
            }
            n--;
        } while (n != 0);
    }
}
/* localdecomp:end func_L40_00430DD0 */
