#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/shared_weapons_records.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L39_00536EB0 */
#include "vu0.h"


extern u8 hero_value_decode_table[];
extern f32 coll_hit_point_mp[4];
extern u8 mine_held_offset;
__asm__(".extern D_L39_0024AD60, 4");
extern u8 mine_throw_local_velocity;
__asm__(".extern D_L39_0024AD70, 4");
extern u8 mine_held_offset_throwing;
__asm__(".extern D_L39_0024AD80, 4");
extern s16 player_mine_lists_mp[][64];

extern void mp_player_find_by_moby(struct Moby *, u8 **);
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
extern void append_unique_moby_index(void *, short *, short);
extern s32 hero_ammo_mp(void *, s32);
extern u8 *mine_spawn_held(void *, void *, void *, void *, u32);


/* Reads a scrambled value of the player: returns 0 when the byte at p is 0, otherwise rebuilds a
   32-bit word from the table `hero_value_decode_table` using the byte and its address. */
static __inline__ u32 decode_00536EB0(u8 *p) {
    MineLauncherUpdateView buf;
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
void mine_launcher_update_mp(struct Moby *moby) {
    struct MineLauncherVars *pvars;
    struct MpHero *player;
    s32 anim_event;
    f32 offset[4] __attribute__((aligned(16)));
    MineLauncherAnimEvent anim __attribute__((aligned(16)));

    if (moby == 0) return;
    pvars = moby->pvar;
    if (moby->state == 0) {
        mp_player_find_by_moby(moby, (u8 **)&pvars->player);
    }
    player = pvars->player;
    if (player == 0) return;
    pvars->pos = player->unk_730;
    if (moby->state == 3) {
        vec_rotate_by_matrix(offset, &mine_held_offset_throwing, moby->matrix);
    } else {
        vec_rotate_by_matrix(offset, &mine_held_offset, moby->matrix);
    }
    vec_add_ba(&pvars->pos, &pvars->pos, offset);
    vec4_transform(pvars, &mine_throw_local_velocity, &player->matrix_x);
    vec_add_ab(pvars, pvars, &player->position);
    if (&pvars->unk_20->bsphere != 0) {
        if (moby->state == 3) {
            pvars->unk_20->scale += pvars->unk_20->pclass->scale * 0.05f;
        } else {
            pvars->unk_20->scale = pvars->unk_20->pclass->scale * 0.3f;
        }
        pvars->unk_20->ray_coll = 0;
    }
    if (&pvars->unk_20->bsphere == 0 || pvars->unk_20->state == 0xFE || pvars->unk_20->state == 0xFD) {
        pvars->unk_20 = 0;
    }
    anim_event = gadget_event_take(player->owned_items, 0, 1, &anim);
    if (anim_event == 8) {
        pvars->unk_27 = 0x11;
        pvars->unk_28 = anim.unk_2E;
        if (0.0f <= anim.shot_id) {
            struct Moby *m = player_shot_find(anim.player_index, (s32)anim.shot_id);
            if (m != 0) {
                ((struct MineFireMessageFillVars2 *)m->pvar)->unk_5C = -1;
                m->update_dist = 0xFF;
            }
        }
    }
    fast_subtract_rotations_cf(&pvars->unk_26);
    if (fast_subtract_rotations_cf(&pvars->unk_27) != 0) {
        player->unk_1A0D = 0;
    }
    if ((decode_00536EB0(&player->state) ^ 1) == 0) {
        (*(void (**)(void *, s32, s32, s32, s32))((u8 *)player->vtable + 0x34))(player, 0x1D, 1, 0, 1);
    }
    if ((decode_00536EB0(&player->state) ^ 0x1D) == 0 && anim_event == 8) {
        hero_fire_anim_start_mp(player, -1);
        player->unk_1A0D = 1;
    }
    if ((player->firing != 0 && player->unk_30C == 4) || ((decode_00536EB0(&player->state) ^ 0x22) == 0 && player->state_timer == 4)) {
        moby->state = 3;
    }
    if (pvars->unk_26 == 0) {
        if (((decode_00536EB0(&player->state) ^ 0x22) != 0 && player->firing != 0 && player->unk_30C == 0xE) ||
            ((decode_00536EB0(&player->state) ^ 0x22) == 0 && player->state_timer == 0xD) ||
            (moby->state == 3 && player->unk_24FF == 0 && player->firing == 0 && (decode_00536EB0(&player->state) ^ 0x22) != 0)) {
            ((s32 (*)(void *, s32, s32))hero_play_sound_mp)(player, 0x10, 0);
            moby->state = 4;
        }
    }
    if (&pvars->unk_20->bsphere != 0 && player->tilt_disabled == 0) {
        throw_velocity_solve_mp(player, pvars->unk_20->pvar, pvars, 0, 1.5f, 7.0f, 0.120000005f, 0.00472f, 0);
    }
    if (player != 0 && player->unk_474 == 3) {
        moby->state = 7;
    }
    switch (moby->state) {
    case 0:
        pvars->unk_20 = 0;
        pvars->timer = 6;
        if (moby->anim_flags & 2) {
            moby->state = 2;
        } else {
            moby->state = 1;
        }
    case 1:
        if (moby->anim_flags & 2) {
            moby->state = 2;
        }
        break;
    case 3:
        if (player->unk_24FF == 0) {
            break;
        }
        player->unk_24FF = 0;
        if (player->unk_18F0.x != 0.0f) {
            pvars->pos = player->unk_18F0;
        }
        if (coll_line(&player->body_center, &pvars->pos, 2, 0, 0) != 0) {
            approach_00536EB0(&pvars->pos, &player->body_center);
        }
        if (&pvars->unk_20->bsphere != 0) {
            pvars->unk_20->position = pvars->pos;
        }
        moby->state = 4;
    case 4:
        if (&pvars->unk_20->bsphere != 0) {
            hero_ammo_use_mp(player, 6, 1);
            {
                MineLauncherUpdateMpData *e = pvars->unk_20->pvar;
                e->unk_7E = pvars->unk_28;
                mine_throw(&pvars->pos, &pvars->unk_20->bsphere, e);
            }
            pvars->unk_20->scale = pvars->unk_20->pclass->scale;
            pvars->unk_20->ray_coll = 1;
            pvars->unk_26 = 6;
            append_unique_moby_index(&pvars->unk_20->bsphere, player_mine_lists_mp[player->player_index], 0x3F);
            pvars->unk_20 = 0;
            pvars->timer = 8;
            moby->state = 5;
        }
        break;
    case 5:
        if (pvars->unk_27 == 0) {
            player->unk_1A0D = 0;
            moby->state = 2;
        }
        break;
    case 6:
        moby->state = 7;
        break;
    case 7:
        if (&pvars->unk_20->bsphere != 0) {
            moby_remove(&pvars->unk_20->bsphere);
            pvars->unk_20 = 0;
        }
        break;
    }
    timer_tick_short(&pvars->timer);
    if (&pvars->unk_20->bsphere != 0) {
        pvars->unk_20->position = pvars->pos;
    } else if (pvars->timer == 0) {
        if (hero_ammo_mp(player, -1) != 0) {
            f32 v[4] __attribute__((aligned(16)));

            qzero(v);
            pvars->unk_20 = mine_spawn_held(moby, player, &pvars->pos, v, 0xFFFFFFFF);
        }
    }
}
/* localdecomp:end func_L39_00536EB0 */

/* localdecomp:start func_L39_00537738 */
__asm__(".extern D_L39_0024BF5C, 16");
extern u8 *mp_moby_instances;

/*
 * Fills the fire message of the held weapon moby (only when its byte +3 is 8): packs the player's
 * next shot number with two sequence bytes, and writes the shot id of the player's oldest deployed
 * shot if 8 or more are out, else -1.
 */
void mine_fire_message_fill(struct Moby *moby, struct MineFireMessageRecord *message) {
    struct MpHero *player;
    struct Moby *oldest;
    s32 oldest_tick;
    s32 count;
    s32 i;
    s32 b0;
    s32 b1;
    struct Moby *shot;
    struct MineFireMessageFillVars *shot_vars;
    struct MpHero *owner;

    player = ((struct MineFireMessageFillVars2 *)moby->pvar)->player;
    owner = player;
    if (player == 0) {
        return;
    }
    if (player->is_local == 0) {
        return;
    }
    b1 = player->unk_44EE;
    b0 = player->unk_44ED;
    if (b1 == 3) {
        b0 += 2;
    } else {
        b0 += 1;
    }
    b1 = (b1 + 1) % 4;
    b0 = b0 % 256;
    if (message->unk_03 != 8) {
        return;
    }
    message->unk_08 = (player->unk_44F2 << 16) | (b0 << 8) | b1;
    count = 0;
    oldest = 0;
    oldest_tick = 0;
    player->unk_44F2 = (s16)(player->unk_44F2 + 1) % 0x2000;
    for (i = 1; i <= player_mine_lists_mp[player->player_index][0]; i++) {
        shot = mp_moby_instances + player_mine_lists_mp[player->player_index][i] * 256;
        if (shot != 0 && shot->state != 0xFE && shot->state != 0xFD) {
            shot_vars = shot->pvar;
            if (shot_vars != 0 && shot_vars->unk_7C == owner->player_index) {
                if (oldest == 0 || shot_vars->oldest_tick < oldest_tick) {
                    oldest = shot;
                    oldest_tick = shot_vars->oldest_tick;
                }
                count++;
            }
        }
    }
    if (count >= 8) {
        message->unk_0C = (f32)((struct MineFireMessageFillVars *)oldest->pvar)->unk_7E;
    } else {
        message->unk_0C = -1.0f;
    }
}
/* localdecomp:end func_L39_00537738 */
