#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_00536EB0 */
#include "vu0.h"

typedef struct {
    u8 pad00[0x26];
    u8 f26;
    u8 pad27[7];
    u16 f2E;
    f32 f30;
    u8 pad34[0x1C];
} MineLauncherAnimEvent;

extern u8 hero_value_decode_table[];
extern f32 coll_hit_point_mp[4];
extern u8 mine_held_offset;
__asm__(".extern D_L39_0024AD60, 4");
extern u8 mine_throw_local_velocity;
__asm__(".extern D_L39_0024AD70, 4");
extern u8 mine_held_offset_throwing;
__asm__(".extern D_L39_0024AD80, 4");
extern s16 player_mine_lists_mp[][64];

extern void mp_player_find_by_moby(u8 *, u8 **);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void vec4_transform(void *, void *, void *);
extern s32 gadget_event_take(void *, s32, s32, void *);
extern u8 *player_shot_find(s32, s32);
extern s32 fast_subtract_rotations_cf(void *);
extern s32 timer_tick_short(void *);
extern void hero_fire_anim_start_mp(void *, s32);
extern void hero_play_sound_mp(void *, s32, s32);
extern void throw_velocity_solve_mp(void *, void *, void *, s32, f32, f32, f32, f32, s32);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern void vec_set_length(void *, void *, f32);
extern void hero_ammo_use_mp(void *, s32, s32);
extern void mine_throw(void *, void *, void *);
extern void moby_remove(void *);
extern void func_L01_0044BE50(void *, short *, short);
extern s32 hero_ammo_mp(void *, s32);
extern u8 *mine_spawn_held(void *, void *, void *, void *, u32);

typedef union {
    u8 b[8];
    u32 w[2];
} Buf_00536EB0;

/* Reads a scrambled value of the player: returns 0 when the byte at p is 0, otherwise rebuilds a
   32-bit word from the table `hero_value_decode_table` using the byte and its address. */
static __inline__ u32 decode_00536EB0(u8 *p) {
    Buf_00536EB0 buf;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*p == 0) {
        return 0;
    }
    n = *p;
    k = ((u32)p - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)p;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/* pos = `coll_hit_point_mp` + (target - pos) * 0.15f */
static __inline__ void approach_00536EB0(void *pos, void *target) {
    f32 v[4] __attribute__((aligned(16)));

    vec_sub_ba(v, target, pos);
    vec_set_length(v, v, 0.15f);
    vec_add_ba(v, coll_hit_point_mp, v);
    *(vu0_q *)pos = *(vu0_q *)v;
}

/* Per-tick update of the held weapon of item 6 (class 0x1098): keeps a shot in the player's
   hand, throws it when the player fires, follows the player's state and animation events, and
   removes the held shot when the weapon is put away. The shot is probably a mine. */
void mine_launcher_update_mp(u8 *moby) {
    u8 *pvars;
    u8 *player;
    s32 anim_event;
    f32 offset[4] __attribute__((aligned(16)));
    MineLauncherAnimEvent anim __attribute__((aligned(16)));

    if (moby == 0) return;
    pvars = *(u8 **)(moby + 0x68);
    if (moby[0x20] == 0) {
        mp_player_find_by_moby(moby, (u8 **)(pvars + 0x2C));
    }
    player = *(u8 **)(pvars + 0x2C);
    if (player == 0) return;
    *(vu0_q *)(pvars + 0x10) = *(vu0_q *)(player + 0x730);
    if (moby[0x20] == 3) {
        vec_rotate_by_matrix(offset, &mine_held_offset_throwing, moby + 0xC0);
    } else {
        vec_rotate_by_matrix(offset, &mine_held_offset, moby + 0xC0);
    }
    vec_add_ba(pvars + 0x10, pvars + 0x10, offset);
    vec4_transform(pvars, &mine_throw_local_velocity, player + 0x20);
    vec_add_ab(pvars, pvars, player + 0xA0);
    if (*(u8 **)(pvars + 0x20) != 0) {
        if (moby[0x20] == 3) {
            *(f32 *)(*(u8 **)(pvars + 0x20) + 0x2C) += *(f32 *)(*(u8 **)(*(u8 **)(pvars + 0x20) + 0x24) + 0x24) * 0.05f;
        } else {
            *(f32 *)(*(u8 **)(pvars + 0x20) + 0x2C) = *(f32 *)(*(u8 **)(*(u8 **)(pvars + 0x20) + 0x24) + 0x24) * 0.3f;
        }
        *(s32 *)(*(u8 **)(pvars + 0x20) + 0x9C) = 0;
    }
    if (*(u8 **)(pvars + 0x20) == 0 || (*(u8 **)(pvars + 0x20))[0x20] == 0xFE || (*(u8 **)(pvars + 0x20))[0x20] == 0xFD) {
        *(s32 *)(pvars + 0x20) = 0;
    }
    anim_event = gadget_event_take(player + 0x1A40, 0, 1, &anim);
    if (anim_event == 8) {
        pvars[0x27] = 0x11;
        *(s32 *)(pvars + 0x28) = anim.f2E;
        if (0.0f <= anim.f30) {
            u8 *m = player_shot_find(anim.f26, (s32)anim.f30);
            if (m != 0) {
                *(s32 *)(*(u8 **)(m + 0x68) + 0x5C) = -1;
                m[0x30] = 0xFF;
            }
        }
    }
    fast_subtract_rotations_cf(pvars + 0x26);
    if (fast_subtract_rotations_cf(pvars + 0x27) != 0) {
        player[0x1A0D] = 0;
    }
    if ((decode_00536EB0(player + 0x19E4) ^ 1) == 0) {
        (*(void (**)(void *, s32, s32, s32, s32))(*(u8 **)(player + 0x14) + 0x34))(player, 0x1D, 1, 0, 1);
    }
    if ((decode_00536EB0(player + 0x19E4) ^ 0x1D) == 0 && anim_event == 8) {
        hero_fire_anim_start_mp(player, -1);
        player[0x1A0D] = 1;
    }
    if ((player[0x1A07] != 0 && *(s32 *)(player + 0x30C) == 4) || ((decode_00536EB0(player + 0x19E4) ^ 0x22) == 0 && *(s32 *)(player + 0x2F0) == 4)) {
        moby[0x20] = 3;
    }
    if (pvars[0x26] == 0) {
        if (((decode_00536EB0(player + 0x19E4) ^ 0x22) != 0 && player[0x1A07] != 0 && *(s32 *)(player + 0x30C) == 0xE) ||
            ((decode_00536EB0(player + 0x19E4) ^ 0x22) == 0 && *(s32 *)(player + 0x2F0) == 0xD) ||
            (moby[0x20] == 3 && player[0x24FF] == 0 && player[0x1A07] == 0 && (decode_00536EB0(player + 0x19E4) ^ 0x22) != 0)) {
            ((s32 (*)(void *, s32, s32))hero_play_sound_mp)(player, 0x10, 0);
            moby[0x20] = 4;
        }
    }
    if (*(u8 **)(pvars + 0x20) != 0 && player[0x1A0C] == 0) {
        throw_velocity_solve_mp(player, *(u8 **)(*(u8 **)(pvars + 0x20) + 0x68), pvars, 0, 1.5f, 7.0f, 0.120000005f, 0.00472f, 0);
    }
    if (player != 0 && *(s32 *)(player + 0x474) == 3) {
        moby[0x20] = 7;
    }
    switch (moby[0x20]) {
    case 0:
        *(s32 *)(pvars + 0x20) = 0;
        *(s16 *)(pvars + 0x24) = 6;
        if (moby[0x60] & 2) {
            moby[0x20] = 2;
        } else {
            moby[0x20] = 1;
        }
    case 1:
        if (moby[0x60] & 2) {
            moby[0x20] = 2;
        }
        break;
    case 3:
        if (player[0x24FF] == 0) {
            break;
        }
        player[0x24FF] = 0;
        if (*(f32 *)(player + 0x18F0) != 0.0f) {
            *(vu0_q *)(pvars + 0x10) = *(vu0_q *)(player + 0x18F0);
        }
        if (coll_line(player + 0xE0, pvars + 0x10, 2, 0, 0) != 0) {
            approach_00536EB0(pvars + 0x10, player + 0xE0);
        }
        if (*(u8 **)(pvars + 0x20) != 0) {
            *(vu0_q *)(*(u8 **)(pvars + 0x20) + 0x10) = *(vu0_q *)(pvars + 0x10);
        }
        moby[0x20] = 4;
    case 4:
        if (*(u8 **)(pvars + 0x20) != 0) {
            hero_ammo_use_mp(player, 6, 1);
            {
                u8 *e = *(u8 **)(*(u8 **)(pvars + 0x20) + 0x68);
                *(u16 *)(e + 0x7E) = *(u16 *)(pvars + 0x28);
                mine_throw(pvars + 0x10, *(u8 **)(pvars + 0x20), e);
            }
            *(f32 *)(*(u8 **)(pvars + 0x20) + 0x2C) = *(f32 *)(*(u8 **)(*(u8 **)(pvars + 0x20) + 0x24) + 0x24);
            *(s32 *)(*(u8 **)(pvars + 0x20) + 0x9C) = 1;
            pvars[0x26] = 6;
            func_L01_0044BE50(*(u8 **)(pvars + 0x20), player_mine_lists_mp[*(s32 *)(player + 0x2544)], 0x3F);
            *(s32 *)(pvars + 0x20) = 0;
            *(s16 *)(pvars + 0x24) = 8;
            moby[0x20] = 5;
        }
        break;
    case 5:
        if (pvars[0x27] == 0) {
            player[0x1A0D] = 0;
            moby[0x20] = 2;
        }
        break;
    case 6:
        moby[0x20] = 7;
        break;
    case 7:
        if (*(u8 **)(pvars + 0x20) != 0) {
            moby_remove(*(u8 **)(pvars + 0x20));
            *(s32 *)(pvars + 0x20) = 0;
        }
        break;
    }
    timer_tick_short(pvars + 0x24);
    if (*(u8 **)(pvars + 0x20) != 0) {
        *(vu0_q *)(*(u8 **)(pvars + 0x20) + 0x10) = *(vu0_q *)(pvars + 0x10);
    } else if (*(s16 *)(pvars + 0x24) == 0) {
        if (hero_ammo_mp(player, -1) != 0) {
            f32 v[4] __attribute__((aligned(16)));

            qzero(v);
            *(u8 **)(pvars + 0x20) = mine_spawn_held(moby, player, pvars + 0x10, v, 0xFFFFFFFF);
        }
    }
}
/* localdecomp:end func_L39_00536EB0 */

/* localdecomp:start func_L39_00537738 */
__asm__(".extern D_L39_0024BF5C, 16");
extern u8 *mp_moby_instances;

/* Fills the fire message of the held weapon moby (only when its byte +3 is 8): packs the
   player's next shot number with two sequence bytes, and at +0xC writes the shot id of the
   player's oldest deployed shot if 8 or more are out, else -1. */
void mine_fire_message_fill(u8 *moby, u8 *message) {
    u8 *player;
    u8 *oldest;
    s32 oldest_tick;
    s32 count;
    s32 i;
    s32 b0;
    s32 b1;
    u8 *shot;
    u8 *shot_vars;
    u8 *owner;

    player = *(u8 **)(*(u8 **)(moby + 0x68) + 0x2C);
    owner = player;
    if (player == 0) {
        return;
    }
    if (player[0x1A14] == 0) {
        return;
    }
    b1 = player[0x44EE];
    b0 = player[0x44ED];
    if (b1 == 3) {
        b0 += 2;
    } else {
        b0 += 1;
    }
    b1 = (b1 + 1) % 4;
    b0 = b0 % 256;
    if (message[3] != 8) {
        return;
    }
    *(s32 *)(message + 8) = (*(s16 *)(player + 0x44F2) << 16) | (b0 << 8) | b1;
    count = 0;
    oldest = 0;
    oldest_tick = 0;
    *(s16 *)(player + 0x44F2) = (s16)(*(u16 *)(player + 0x44F2) + 1) % 0x2000;
    for (i = 1; i <= player_mine_lists_mp[*(s32 *)(player + 0x2544)][0]; i++) {
        shot = mp_moby_instances + player_mine_lists_mp[*(s32 *)(player + 0x2544)][i] * 256;
        if (shot != 0 && shot[0x20] != 0xFE && shot[0x20] != 0xFD) {
            shot_vars = *(u8 **)(shot + 0x68);
            if (shot_vars != 0 && *(s16 *)(shot_vars + 0x7C) == *(s32 *)(owner + 0x2544)) {
                if (oldest == 0 || *(s32 *)(shot_vars + 0x5C) < oldest_tick) {
                    oldest = shot;
                    oldest_tick = *(s32 *)(shot_vars + 0x5C);
                }
                count++;
            }
        }
    }
    if (count >= 8) {
        *(f32 *)(message + 0xC) = (f32) * (s16 *)(*(u8 **)(oldest + 0x68) + 0x7E);
    } else {
        *(f32 *)(message + 0xC) = -1.0f;
    }
}
/* localdecomp:end func_L39_00537738 */
