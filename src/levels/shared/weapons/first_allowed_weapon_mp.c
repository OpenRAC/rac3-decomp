#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/first_allowed_weapon_mp.h"

/* localdecomp:start func_L39_00647A20 */
typedef struct {
    s32 ids[8];
} IdList;

extern IdList mp_first_weapon_order;
extern s32 mp_source_enabled(s32);

/* Returns the first of eight listed weapon ids that the match allows, or 10 when none is. */
s32 first_allowed_weapon_mp(void) {
    IdList list = mp_first_weapon_order;
    s32 *id = list.ids;
    s32 i;
    s32 weapon = 10;

    for (i = 0; i < 8; i++) {
        if (mp_source_enabled(*id) != 0) {
            weapon = *id;
            break;
        }
        id++;
    }
    return weapon;
}
/* localdecomp:end func_L39_00647A20 */

/* localdecomp:start func_L39_00647AD0 */
extern s32 mp_view_fov[] __attribute__((section(".sdata")));
__asm__(".extern D_001DA9A0_sda, 8");
extern s32 rand_below_mp(s32);
extern void mp_weapon_give(void *, s32, s32);
extern void mp_weapon_request_if_owned(void *, s32);
extern s32 first_allowed_weapon_mp(void);

/* Gives the hero up to max_weapons weapons the match allows, taken from a shuffled list, and
   equips the first one given (or weapon 1). If none is allowed it gives and equips the one
   first_allowed_weapon_mp picks. */
void hero_give_random_weapons_mp(u8 *ratchet, s32 max_weapons) {
    s32 i;
    s32 swaps;
    s32 count;
    s32 t;
    s32 j;

    swaps = rand_below_mp(4) + 3;
    for (i = 0; i < swaps; i++) {
        t = mp_view_fov[i];
        if (i < 3) {
            j = rand_below_mp(5) + 3;
        } else {
            j = rand_below_mp(8);
        }
        mp_view_fov[i] = mp_view_fov[j];
        mp_view_fov[j] = t;
    }
    count = 0;
    for (i = 0; i < 8; i++) {
        if (mp_source_enabled(mp_view_fov[i]) != 0) {
            u8 *g = ratchet + 0x1A40;
            mp_weapon_give(g, mp_view_fov[i], 1);
            if (count == 0 || mp_view_fov[i] == 1) {
                mp_weapon_request_if_owned(g, mp_view_fov[i]);
            }
            count++;
            if (count == max_weapons) {
                break;
            }
        }
    }
    if (count == 0) {
        u8 *g = ratchet + 0x1A40;
        s32 id = ((s32 (*)(void *))first_allowed_weapon_mp)(ratchet);
        mp_weapon_give(g, id, 1);
        mp_weapon_request_if_owned(g, id);
    }
}
/* localdecomp:end func_L39_00647AD0 */

/* localdecomp:start func_L39_00647C48 */
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 rand_range_mp(f32, f32);
extern s32 rand_below_mp(s32);
extern void particle_spawn_spinning_puff(void *, void *, void *, f32, f32);

/* Every time the counter at +0x354 passes threshold, spawns two effects on the water surface
   behind the hero, angled to either side, and restarts the counter (at random below period, if
   not 0). */
void hero_water_wake_mp(u8 *ratchet, s32 period, s32 threshold) {
    f32 vel[4];
    f32 pos[4];
    f32 angle;
    s32 i;
    s32 ticks = *(s32 *)(ratchet + 0x354) + 1;
    *(s32 *)(ratchet + 0x354) = ticks;
    if (threshold < ticks) {
        for (i = 0; i < 2; i++) {
            if (i == 0) {
                angle = angle_add(*(f32 *)(ratchet + 0xB8), 0.785398006f);
            } else {
                angle = angle_sub(*(f32 *)(ratchet + 0xB8), 0.785398006f);
            }
            vel[0] = fast_cos(angle) * 0.012000001f;
            vel[1] = fast_sin(angle) * 0.012000001f;
            pos[0] = *(f32 *)(ratchet + 0xA0) + vel[0] * 18.0f;
            pos[1] = *(f32 *)(ratchet + 0xA4) + vel[1] * 18.0f;
            pos[2] = *(f32 *)(ratchet + 0x2C0);
            vel[2] = 0;
            vel[0] -= fast_cos(*(f32 *)(ratchet + 0xB8)) * 0.030000001f;
            vel[1] -= fast_sin(*(f32 *)(ratchet + 0xB8)) * 0.030000001f;
            particle_spawn_spinning_puff(pos, vel, ratchet + 0x2C0, rand_range_mp(0.4f, 0.5f), i == 0 ? 2.0f : -2.0f);
            if (period != 0) {
                *(s32 *)(ratchet + 0x354) = rand_below_mp(period);
            } else {
                *(s32 *)(ratchet + 0x354) = 0;
            }
        }
    }
}
/* localdecomp:end func_L39_00647C48 */

/* localdecomp:start func_L39_00647E10 */
extern f32 rand_range_mp(f32 a, f32 b);
extern f32 rand_angle_mp(void);
extern f32 fast_cos(f32 a);
extern f32 fast_sin(f32 a);
extern s32 rand_int_mp(s32 a, s32 b);
extern void *particle_spawn_falling(void *a, void *b, s32 c, s32 d);
extern s32 rand_below_mp(s32 a);

/* Every time the counter at +0x358 passes threshold, throws one water drop from near the hero's
   feet in the direction of travel and restarts the counter at random below period. */
void hero_water_drips_mp(u8 *ratchet, s32 period, s32 threshold) {
    f32 position[4];
    f32 velocity[4];
    f32 angle;
    f32 radius;
    s32 lifetime;
    s32 ticks = *(s32 *)(ratchet + 0x358) + 1;
    *(s32 *)(ratchet + 0x358) = ticks;
    if (threshold < ticks) {
        position[0] = *(f32 *)(ratchet + 0xA0) + rand_range_mp(-0.15f, 0.15f) + *(f32 *)(ratchet + 0x140) * 8.0f;
        position[1] = *(f32 *)(ratchet + 0xA4) + rand_range_mp(-0.15f, 0.15f) + *(f32 *)(ratchet + 0x144) * 8.0f;
        position[2] = *(f32 *)(ratchet + 0x2C0) + 0.1f;
        angle = rand_angle_mp();
        radius = rand_range_mp(0.0f, 0.060000002f);
        velocity[0] = fast_cos(angle) * radius + *(f32 *)(ratchet + 0x140) * 0.75f;
        velocity[1] = fast_sin(angle) * radius + *(f32 *)(ratchet + 0x144) * 0.75f;
        velocity[2] = rand_range_mp(0.060000002f, 0.13000001f);
        lifetime = rand_int_mp(90, 120);
        if (*(f32 *)(ratchet + 0x2C0) - *(f32 *)(ratchet + 0xA8) < 0.25f) {
            particle_spawn_falling(position, velocity, 3, lifetime);
        } else {
            particle_spawn_falling(position, velocity, 1, lifetime);
        }
        *(s32 *)(ratchet + 0x358) = rand_below_mp(period);
    }
}
/* localdecomp:end func_L39_00647E10 */

/* localdecomp:start func_L39_00647FE0 */
typedef int u128_t __attribute__((mode(TI)));
extern void fx_ring_spawn_level(void *, s32, f32, f32);
extern u8 *func_L39_005CCB70(void *, s32, s32, f32, f32);

/* Water splash round the hero: puffs on the surface, drops thrown up and, when ring is set, a
   ring. */
void hero_water_splash_mp(u8 *ratchet, s32 puffs, s32 drops, s32 ring) {
    f32 vel[4];
    f32 pos[4];
    f32 angle, speed;
    s32 cnt;
    s32 life;
    if (ring != 0) {
        *(u128_t *)vel = *(u128_t *)(ratchet + 0xA0);
        vel[2] = *(f32 *)(ratchet + 0x2C0);
        fx_ring_spawn_level(vel, 3, 2.25f, 1.025f);
    }
    if (puffs > 0) do {
        puffs--;
        vel[0] = *(f32 *)(ratchet + 0xA0) + rand_range_mp(-0.3f, 0.3f);
        vel[1] = *(f32 *)(ratchet + 0xA4) + rand_range_mp(-0.3f, 0.3f);
        vel[2] = *(f32 *)(ratchet + 0x2C0);
        func_L39_005CCB70(vel, (s32)(ratchet + 0x2C0), -1, rand_range_mp(0.3f, 0.6f), 5250.0f);
    } while (puffs != 0);
    if (drops > 0) do {
        drops--;
        angle = rand_angle_mp();
        speed = rand_range_mp(0.0f, 0.060000002f);
        vel[0] = fast_cos(angle) * speed;
        vel[1] = fast_sin(angle) * speed;
        vel[2] = rand_range_mp(0.060000002f, 0.16000001f);
        pos[0] = *(f32 *)(ratchet + 0xA0) + vel[0] * 8.0f;
        pos[1] = *(f32 *)(ratchet + 0xA4) + vel[0] * 8.0f;
        pos[2] = *(f32 *)(ratchet + 0x2C0) - rand_range_mp(0.0f, 0.2f);
        cnt = rand_below_mp(2);
        life = rand_int_mp(90, 120);
        particle_spawn_falling(pos, vel, cnt, life);
    } while (drops != 0);
}
/* localdecomp:end func_L39_00647FE0 */

/* localdecomp:start func_L39_006481F8 */
typedef struct {
    u8 p0[0x128]; s32 w128; u8 p12C[0x170 - 0x12C]; s32 w170;
    u8 p174[0x6AD - 0x174]; u8 b6AD[0x7B0 - 0x6AD]; s32 w7B0[1];
} MpHeroHeardState;
extern MpHeroHeardState mp_network_state;

/* Returns 1 for a local player or while the global at +0x170 is set. For a remote one, returns
   whether its last recorded time is less than 126 ticks old, probably whether it is still being
   heard from. A null hero gives 0. */
s32 mp_hero_is_connected(u8 *ratchet) {
    MpHeroHeardState *game = &mp_network_state;
    s32 result = 0;

    if (game->w170 != 0) {
        return 1;
    }
    if (ratchet != 0) {
        result = 1;
        if (ratchet[0x1A14] == 0) {
            s32 *p = *(s32 **)(ratchet + 0x2558);
            s32 age = game->w128;
            u8 peer_index = game->b6AD[*p];
            age -= game->w7B0[peer_index];
            result = age < 0x7E;
        }
    }
    return result;
}
/* localdecomp:end func_L39_006481F8 */
