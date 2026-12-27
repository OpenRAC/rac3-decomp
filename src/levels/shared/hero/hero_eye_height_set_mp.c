#include "common.h"
#include "structs/globals_vehicles.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/globals_network.h"
#include "structs/globals_ui.h"
#include "structs/globals_movie.h"
#include "structs/mp_match.h"
#include "structs/enemy.h"
#include "structs/moby.h"

/* localdecomp:start func_L39_00646980 */
extern u8 hero_value_decode_table[];

/*
 * Sets the hero's eye height at once from the camera mode and hero state: 2.0 in lock-strafe, 0.6
 * when low (state 4 or 0x15 in first person, or +0x24FD), 1.75 in state type 3, else 1.15.
 */
void hero_eye_height_set_mp(struct MpHero *ratchet) {
    u32 buf[2];
    s32 state;
    s32 state_2;
    s32 state_type;
    f32 height;

    if (ratchet->look_cam_mode == 1) {
        ratchet->look_eye_height = 2.0f;
        return;
    }
    {
        u8 *p = &ratchet->state;
        u8 *b;
        s32 m;
        s32 k;
        s32 n;
        s32 i;
        long t;

        t = *p;
        if (t == 0) {
            state = 0;
        } else {
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            state = buf[1];
        }
    }
    if ((state ^ 4) != 0) {
        u8 *p = &ratchet->state;
        u8 *b;
        s32 m;
        s32 k;
        s32 n;
        s32 i;
        long t;

        state_2 = 0;
        t = *p;
        if (t != 0) {
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            state_2 = buf[1];
        }
        if ((state_2 ^ 0x15) != 0) {
            goto L_chk;
        }
    }
    if (ratchet->look_cam_mode == 2) {
        goto L_six;
    }
L_chk:
    if (ratchet->unk_24FD != 0) {
L_six:
        height = 0.6f;
    } else {
        height = 1.15f;
    }
    ratchet->look_eye_height = height;
    {
        u8 *p = ratchet->state_type;
        u8 *b;
        s32 m;
        s32 k;
        s32 n;
        s32 i;
        long t;

        t = *p;
        if (t == 0) {
            state_type = 0;
        } else {
            n = *p;
            m = n + 1;
            k = ((s32)p - n) & 7;
            b = (u8 *)buf;
            for (i = 0; i < 40; i += 5) {
                *b++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
            }
            buf[0] ^= (u32)p;
            buf[1] ^= buf[0];
            state_type = buf[1];
        }
    }
    if ((state_type ^ 3) == 0) {
        ratchet->look_eye_height = 1.75f;
    }
}
/* localdecomp:end func_L39_00646980 */

/* localdecomp:start func_L39_00646B98 */
#include "vu0.h"

extern void hero_set_up_component_mp(void *, void *, void *, f32);
extern f32 hero_up_component_mp(struct MpHero *, f32 *);
extern f32 vec_distance(void *, void *);
extern void approach_eased(void *, f32, f32, f32, f32, void *);
extern void vec_set_length(void *, s32, f32);

typedef union Buf_00646B98 {
    u8 b[8];
    u32 w[2];
} Buf_00646B98;

/* Decodes the protected 32-bit value whose one-byte handle is at handle: gathers eight bytes
   from the table and removes the XOR mask made from the handle's address. An empty handle gives
   0. */
static __inline__ u32 Dec_00646B98(u8 *handle) {
    Buf_00646B98 buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)handle;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/* Returns whether the protected value at handle equals value. */
static __inline__ s32 DecEq_00646B98(u8 *handle, s32 value) {
    return Dec_00646B98(handle) == value;
}

/* eases the speed at 0x132C (rate at 0x1330) towards t, then the point at 0x1180 = direction * speed + 0xA0 */
static __inline__ void Move_00646B98(struct MpHero *o, f32 t) {
    approach_eased(&o->look_eye_height, t, 0.0128000006f, 0.0128000006f, 1.28000009f, o->unk_1330);
    vec_set_length(&o->look_eye, o->unk_1288 + 0x20, o->look_eye_height);
    __asm__ __volatile__(
        "lqc2 $vf1, 0x1180(%0)\n"
        "lqc2 $vf2, 0xA0(%0)\n"
        "vadd.xyz $vf1, $vf1, $vf2\n"
        "sqc2 $vf1, 0x1180(%0)\n"
        : : "r"(o) : "memory");
}

/*
 * Eases the hero's eye height towards the value for the camera mode and state and puts the eye
 * point that far up from the hero. In lock-strafe jumps it can also take away vertical speed, and
 * it keeps the eye above the water in some states.
 */
void hero_eye_update_mp(struct MpHero *ratchet) {
    f32 target_height;
    f32 drop;

    if (ratchet->look_eye_height == 0.0f) {
        ratchet->look_eye_height = 1.15f;
    }
    if (ratchet->look_cam_mode == 1) {
        target_height = 2.0f;
    } else {
        if (((DecEq_00646B98(&ratchet->state, 4) || DecEq_00646B98(&ratchet->state, 0x15)) && ratchet->look_cam_mode == 2) ||
            ratchet->unk_24FD != 0) {
            target_height = 0.6f;
        } else {
            target_height = 1.15f;
        }
        if (DecEq_00646B98(ratchet->state_type, 3)) {
            target_height = 1.75f;
        }
    }
    ratchet->outside_push2 = ratchet->outside_push;
    if (ratchet->look_cam_mode == 1) {
        if (!DecEq_00646B98(ratchet->state_type, 4)) {
            ratchet->unk_1334 = 0;
        } else if (!DecEq_00646B98(&ratchet->state, 0x83)) {
            if (ratchet->ground_distance < 3.0f && ratchet->unk_1334 == 0) {
                hero_set_up_component_mp(ratchet, &ratchet->outside_push2, &ratchet->outside_push, 0.0f);
                ratchet->look_eye_height -= hero_up_component_mp(ratchet, &ratchet->outside_push.x);
                drop = vec_distance(&ratchet->ground_point, &ratchet->position);
                if (drop > 1.0f) {
                    drop = ratchet->ground_distance;
                }
                target_height = 2.0f - drop;
            } else {
                ratchet->unk_1334 = 1;
            }
        } else {
            ratchet->unk_1334 = 0;
        }
    }
    Move_00646B98(ratchet, target_height);
    if (DecEq_00646B98(ratchet->state_type, 0x19) || DecEq_00646B98(&ratchet->state, 0x68)) {
        f32 f = ratchet->quicksand_height + 0.75f;
        if (ratchet->look_eye.z < f) {
            ratchet->look_eye.z = f;
        }
    }
}
/* localdecomp:end func_L39_00646B98 */

/* localdecomp:start func_L39_00647150 */
#include "vu0.h"

extern struct MpPlayerSettings mp_player_settings;

/* Sets the multiplayer hero's camera mode (0 follow, 1 lock-strafe, 2 first person): stores it
   and resets the camera's offset, eye height and pitch limits for it. */
void hero_camera_set_mp(struct MpHero *ratchet, s32 mode) {
    if (mode == 0) {
        mp_player_settings.time[ratchet->player_index] = 0;
        qzero(&ratchet->look_cam_offset);
        qzero(&ratchet->unk_1270);
        ratchet->look_eye_height = 1.15f;
        ratchet->look_cam_flags |= 1;
        ratchet->look_cam_limit_down = 1.5533431f;
        ratchet->look_cam_limit_up = -1.5533431f;
        ratchet->look_cam_mode = 0;
        ratchet->lockon_strafing = 0;
    } else {
        vec_set_length(&ratchet->look_cam_fwd_copy, (s32)ratchet->own_camera + 0x380, 1.0f);
        qzero(&ratchet->look_cam_offset);
        qzero(&ratchet->unk_1270);
        ratchet->look_cam_flags &= 0xFFFE;
        switch (mode) {
        case 2: {
            f32 p = 1.5533431f;
            f32 n = -1.5533431f;
            f32 c = 1.15f;
            mp_player_settings.time[ratchet->player_index] = mode;
            ratchet->look_cam_mode = mode;
            ratchet->look_cam_limit_down = p;
            ratchet->look_cam_limit_up = n;
            ratchet->look_eye_height = c;
            break;
        }
        case 1: {
            f32 a = -6.0f;
            f32 b = 6.0f;
            f32 c = 1.2217305f;
            f32 e = -1.2217305f;
            f32 g = 2.0f;
            mp_player_settings.time[ratchet->player_index] = mode;
            ratchet->look_eye_height = g;
            ratchet->look_cam_mode = mode;
            ratchet->look_cam_offset.x = a;
            ratchet->look_cam_offset_len = b;
            ratchet->look_cam_limit_down = c;
            ratchet->look_cam_limit_up = e;
            *(s32 *)&ratchet->look_cam_offset.z = 0;
            break;
        }
        }
    }
}
/* localdecomp:end func_L39_00647150 */

/* localdecomp:start func_L39_006472D0 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ u8 unk_20;
} M_00644AA0;
typedef struct {
    /* 0x0000 */ u8 unk_00[0x3E0];
    /* 0x03E0 */ M_00644AA0 *unk_3E0;
    /* 0x03E4 */ u8 unk_3E4[0x24E8 - 0x3E4];
    /* 0x24E8 */ void *unk_24E8;
    /* 0x24EC */ u8 unk_24EC[0x2544 - 0x24EC];
    /* 0x2544 */ s32 unk_2544;
    /* 0x2548 */ s32 unk_2548;
} HeroAimTargetState;

extern s32 frame_count_mp;
extern struct DamageRecord *moby_damage_record(M_00644AA0 *);
extern void *find_aim_target_in_list_mp(s32, s32, s32, void *, s32, s32, s32, f32, f32, f32, f32, f32, s32, s32, s32);

/* Returns the hero's aim target. The search runs only on frames matching the player's parity;
   otherwise the last result is returned, and a live target at +0x3E0 with health left is kept. */
void *hero_aim_target_mp(HeroAimTargetState *ratchet, s32 origin, s32 direction, f32 f0, f32 f1, f32 f2, f32 f3, f32 f4, s32 flag) {
    u8 buf[16];
    struct Moby *current;
    struct DamageRecord *health;

    if (ratchet->unk_2544 % 2 != frame_count_mp % 2) {
        return ratchet->unk_24E8;
    }
    current = ratchet->unk_3E0;
    if (current != 0 && current->state != 254 && current->state != 253) {
        health = moby_damage_record(current);
        if (health != 0 && health->health > 0.0f) {
            return ratchet->unk_3E0;
        }
    }
    ratchet->unk_24E8 = find_aim_target_in_list_mp(origin, direction, ratchet->unk_2548, buf, 0, 0, 0, f0, f1, f2, f3, f4, flag, 0, 1);
    return ratchet->unk_24E8;
}
/* localdecomp:end func_L39_006472D0 */

/* localdecomp:start func_L39_00647430 */
typedef struct S_00647430 S_00647430;
struct S_00647430 {
    /* 0x000 */ u8 unk_00[0x68];
    /* 0x068 */ S_00647430 *unk_68;
    /* 0x06C */ u8 unk_6C[0xAA - 0x6C];
    /* 0x0AA */ s16 unk_AA;
    /* 0x0AC */ u8 unk_AC[0x270 - 0xAC];
    /* 0x270 */ S_00647430 *unk_270;
};

extern struct MpHero *mp_player_objects[8] __attribute__((section(".sdata")));
extern struct NetUnits net_units[50];
extern void *mp_hero_team_moby_list[];

/* Builds and returns a zero-terminated list of the mobys belonging to the hero's team: team
   players' mobys (or their vehicles'), team entries in the 50-entry table, and the hero's own.
   Weapons probably use it as a list to ignore. */
void **hero_team_mobys_mp(struct MpHero *ratchet) {
    s32 team = ratchet->team;
    s32 count = 0;
    s32 i;
    s32 j;

    for (i = 0; i < 8; i++) {
        struct MpHero *p = mp_player_objects[i];
        if (p != 0 && p->team == team) {
            if (p->vehicle != 0) {
                mp_hero_team_moby_list[count++] = ((struct MpVehicles *)p->vehicle)->moby;
            } else {
                mp_hero_team_moby_list[count++] = p->body_moby;
            }
        }
    }
    for (j = 0; j < 50; j++) {
        if (net_units[j].active == 1 && net_units[j].unk_18 == team) {
            S_00647430 *q = (struct S_00647430 *)net_units[j].obj;
            if (q != 0) {
                mp_hero_team_moby_list[count++] = q;
                if (q->unk_AA == 0x109F && q->unk_68 != 0 && q->unk_68->unk_270 != 0 && q->unk_68->unk_270->unk_AA == 0x109E) {
                    mp_hero_team_moby_list[count++] = q->unk_68->unk_270;
                }
            }
        }
    }
    mp_hero_team_moby_list[count++] = ratchet->body_moby;
    if (ratchet->vehicle != 0) {
        mp_hero_team_moby_list[count++] = ((struct MpVehicles *)ratchet->vehicle)->moby;
        mp_hero_team_moby_list[count++] = 0;
    } else {
        mp_hero_team_moby_list[count++] = 0;
    }
    return mp_hero_team_moby_list;
}
/* localdecomp:end func_L39_00647430 */

/* localdecomp:start func_L39_00647588 */
extern f32 vec_length();

/* Returns the length of the stick vector capped at 1; The first argument is not used. */
f32 stick_magnitude_mp(s32 ratchet, s32 stick) {
    f32 length = vec_length(stick);
    if (1.0f < length) {
        length = 1.0f;
    }
    return length;
}
/* localdecomp:end func_L39_00647588 */

/* localdecomp:start func_L39_006475C0 */

extern s32 current_level_mp;
__asm__(".extern D_L39_00241640, 16");
extern struct MpMatchSettings *mp_match_settings_ptr;
extern s32 mp_profile_flag_test(void *, s32);
extern void help_show_mp(void *, s32);
extern void mp_help_show_by_camera(void *, s32, s32);

/* Shows the next multiplayer help message the player has not seen, one per call, in a fixed
   order; two of them depend on match settings and on the time. */
void hero_help_tips_mp(struct MpHero *ratchet) {
    if (mp_profile_flag_test(ratchet, 0) == 0) {
        help_show_mp(ratchet, 0);
        return;
    }
    if (mp_profile_flag_test(ratchet, 2) == 0 && mp_profile_flag_test(ratchet, 3) == 0) {
        mp_help_show_by_camera(ratchet, 2, 3);
        return;
    }
    if (mp_profile_flag_test(ratchet, 1) == 0) {
        help_show_mp(ratchet, 1);
        return;
    }
    if (mp_profile_flag_test(ratchet, 4) == 0 && mp_match_settings_ptr->options.nodes != 0) {
        help_show_mp(ratchet, 4);
        return;
    }
    if (current_level_mp % 10 < 6) {
        if (mp_profile_flag_test(ratchet, 5) == 0 && mp_match_settings_ptr->mode != 2) {
            help_show_mp(ratchet, 5);
            return;
        }
    }
    if (current_level_mp % 10 < 6) {
        if (mp_profile_flag_test(ratchet, 20) == 0 && mp_match_settings_ptr->mode != 2) {
            help_show_mp(ratchet, 20);
        }
    }
}
/* localdecomp:end func_L39_006475C0 */
