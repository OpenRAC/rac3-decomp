#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/hero_types.h"


/* declared by functions of L39_0062D7C8.c, which this file was cut from */
extern u8 hero_value_decode_table[];

/* localdecomp:start func_L39_00631100 */
#include "vu0.h"


extern f32 hero_up_component_mp(struct MpHero *, f32 *);
extern f32 vec_distance_xy(void *, void *);
extern void vec_spring(void *, void *, s32 *, f32, f32, f32);
extern void game_spring(f32 *, s32 *, f32, f32, f32, f32);

/* Settles the multiplayer hero onto the ground: close to it, his height (or in other gravity
   modes his position) is snapped or sprung onto the ground point. While he is at rest it also
   damps small up-and-down jitter in his height. */
void hero_ground_settle_mp(struct MpHero *ratchet) {
    HeroValueDecodeBuffer buf;

    if (ratchet->gravity_mode != 0) {
        if (ratchet->air_frames == 0 && ratchet->ground_distance < 0.0f) {
            f32 gap = fabs_asm(ratchet->ground_distance);
            f32 reach = fabs_asm(hero_up_component_mp(ratchet, &ratchet->velocity.x)) + 0.01f;
            if (gap < reach) {
                u8 *position = &ratchet->position;
                if (ratchet->wall_hit == 0 || vec_distance_xy(&ratchet->wall_contact_point, position) > ratchet->radius * 0.5f) {
                    *(vu0_q *)position = *(vu0_q *)&ratchet->ground_point;
                    return;
                }
                vec_spring(position, &ratchet->ground_point, &ratchet->ground_spring_velocity, 0.072000004f, 0.3024f, 0.10000001f);
            } else {
                vec_spring(&ratchet->position, &ratchet->ground_point, &ratchet->ground_spring_velocity, 0.072000004f, 0.3024f, 0.10000001f);
            }
        } else {
            ratchet->ground_spring_velocity = 0;
        }
        return;
    }
    if (ratchet->air_frames == 0 && ratchet->position.z < ratchet->ground_z) {
        f32 z = ratchet->position.z;
        f32 ground_z = ratchet->ground_z;
        if (fabs_asm(z - ground_z) < fabs_asm(ratchet->velocity.z) + 0.01f) {
            if (ratchet->wall_hit == 0 || vec_distance_xy(&ratchet->wall_contact_point, &ratchet->position) > ratchet->radius * 0.5f) {
                ratchet->position.z = ratchet->ground_z;
            } else {
                game_spring(&ratchet->position.z, &ratchet->ground_spring_velocity, ratchet->ground_z, 0.072000004f, 0.24480002f, 0.10000001f);
            }
        } else {
            if (ratchet->resolved_velocity.z < 0.0f) {
                ratchet->position.z = z - ratchet->resolved_velocity.z;
                if (ground_z < ratchet->position.z) {
                    ratchet->position.z = ground_z;
                }
            }
            game_spring(&ratchet->position.z, &ratchet->ground_spring_velocity, ratchet->ground_z, 0.072000004f, 0.24480002f, 0.10000001f);
        }
    } else {
        ratchet->ground_spring_velocity = 0;
    }
    {
    u8 *type_handle = ratchet->state_type;
    u32 type_value;
    if (*type_handle == 0) {
        type_value = 0;
    } else {
        u32 a;
        u32 b;
        s32 n;
        s32 k;
        s32 m;
        s32 i;
        u8 *d;

        n = *type_handle;
        k = ((u32)type_handle - n) & 7;
        m = n + 1;
        d = buf.b;
        for (i = 0; i < 40; i += 5) {
            *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
        }
        a = buf.w[0] ^ (u32)type_handle;
        b = buf.w[1] ^ a;
        buf.w[0] = a;
        buf.w[1] = b;
        type_value = b;
    }
    if (type_value != 0) {
        u8 *state_handle = &ratchet->state;
        u32 state_value;
        s32 eq;
        if (*state_handle == 0) {
            state_value = 0;
        } else {
            u32 a;
            u32 b;
            s32 n;
            s32 k;
            s32 m;
            s32 i;
            u8 *d;

            n = *state_handle;
            k = ((u32)state_handle - n) & 7;
            m = n + 1;
            d = buf.b;
            for (i = 0; i < 40; i += 5) {
                *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            a = buf.w[0] ^ (u32)state_handle;
            b = buf.w[1] ^ a;
            buf.w[0] = a;
            buf.w[1] = b;
            state_value = b;
        }
        eq = state_value == 2;
        if (!eq) {
            goto zero;
        }
    }
    if (ratchet->flat_speed == 0.0f) {
        f32 high_z = ratchet->high_z;
        f32 current_z = ratchet->position.z;
        if (high_z < current_z) {
            ratchet->high_z = current_z;
        } else {
            f32 low_z = ratchet->current_z;
            if (current_z < low_z) {
                ratchet->current_z = current_z;
            } else if (low_z == 0.0f) {
                ratchet->current_z = current_z;
            } else if (high_z - low_z < 0.03f) {
                ratchet->position.z = high_z;
                ratchet->unk_2E0 = 1;
            } else {
                ratchet->unk_2E0 = 0;
                ratchet->high_z = 0.0f;
                ratchet->current_z = 0.0f;
            }
        }
    } else {
    zero:
        ratchet->unk_2E0 = 0;
        ratchet->high_z = 0.0f;
        ratchet->current_z = 0.0f;
    }
    }
}
/* localdecomp:end func_L39_00631100 */
