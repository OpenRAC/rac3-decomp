#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/shared_weapons_records.h"
#include "structs/weapons_types.h"

/* declared by functions of L39_00537998.c, which this file was cut from */
extern struct Moby *moby_spawn(s32, s32);
extern void moby_update_bounds(struct Moby *);
extern f32 rand_range_mp(f32, f32);
extern s32 frame_count_mp;
extern u8 *mp_player_objects[8] __attribute__((section(".sdata")));
extern void mine_aim_marker_draw(struct Moby *);

/* localdecomp:start func_L39_0053BA68 */
extern void spinning_decals_draw_mp(u8 *, u8 *, void *, s32, f32);
__asm__(".extern D_L39_0024CE20, 32");
extern s32 split_screen_view_index;

/* Draw callback: shows the landing marker of a shot still in the hand, only in the view of the
   player holding it. */
void mine_aim_marker_draw(struct Moby *moby) {
    struct MineAimMarkerVars *pvars;
    u8 *player;
    u16 player_index;

    if (moby == 0 || moby->state == 0xFE) {
        return;
    }
    if (moby->state == 0xFD) {
        return;
    }
    pvars = moby->pvar;
    if (pvars == 0) {
        return;
    }
    player_index = pvars->player_index;
    player = 0;
    if (player_index < 8) {
        player = mp_player_objects[(s16)player_index];
    }
    if (player == 0) {
        return;
    }
    if (player[0x24C9] != split_screen_view_index) {
        return;
    }
    if (pvars->unk_36 == 0) {
        spinning_decals_draw_mp(pvars->pos, pvars->normal, 0, 1, 1.0f);
    }
}
/* localdecomp:end func_L39_0053BA68 */

/* localdecomp:start func_L39_0053BB08 */
#include "vu0.h"


extern s16 player_mine_lists_mp[][64];
extern u8 *mp_moby_instances;
extern s32 D_L39_0024ADB0[] __attribute__((section(".sdata")));
extern s32 D_001D5BCC_sda;
extern s32 mine_coll_line_flags;
__asm__(".extern D_001D5BCC_sda, 4");
__asm__(".extern D_L39_0024ADA8, 4");
extern f32 vec_distance_squared(void *, void *);
extern s32 rand_below_mp(s32);


/* from `mine_spawn_lobbed` (same spawn sequence) */
struct Moby *mine_spawn_held(s32 owner, struct MpHero *player, vu0_q *pos) {
    struct Moby *moby;
    struct MineVars *pvars;
    struct MineSpawnHeldVictim *victim;
    s32 nearby;
    s32 victim_index;
    s32 list;
    s32 i;
    struct MineSpawnHeldOther *other;
    s32 idx;

    /* Spawns the shot held by player. When a local player already has more than 10 stuck shots
       close by, a random one of them is marked for destruction. */
    moby = moby_spawn(0x1099, 0x80);
    if (moby != 0) {
        pvars = moby->pvar;
        if (D_001D5BCC_sda == 0x30) {
            mine_coll_line_flags = 0x20;
        }
        moby->update_dist = 0xFF;
        moby->draw_dist = 0x40;
        moby->scale *= 0.5f;
        moby->in_view = 1;
        *(s32 *)&moby->parent = owner;
        moby->state = 0;
        pvars->unk_36 = 0;
        qzero(pvars);
        pvars->start_tick = 0;
        pvars->unk_51 = 0;
        pvars->player_index = (u16)player->player_index;
        *(s32 *)&moby->guber = player->collector_uid;
        idx = player->team;
        moby->mode_flags |= 0x10;
        moby->glow_color = D_L39_0024ADB0[idx];
        *(vu0_q *)&moby->position = *pos;
        pvars->unk_38 = rand_range_mp(0.020943953f, 0.06283186f);
        {
            s32 d;
            f32 t = rand_range_mp(0.020943953f, 0.06283186f);
            f32 z = 0.0f;
            d = frame_count_mp;
            pvars->unk_64 = z;
            pvars->unk_3C = t;
            pvars->unk_60 = z;
            pvars->unk_70 = z;
            pvars->unk_6C = z;
            pvars->unk_5C = d;
            pvars->unk_68 = -1;
        }
        moby->collision = 0;
        if (player != 0) {
            if ((*(unsigned long *)&player->wading & 0xFFFF0000) != 0 || player->look_cam_mode == 2 || player->unk_2488 != 0) {
                moby->mode_flags |= 0x41;
            }
        }
        if (player->is_local != 0) {
            victim = 0;
            nearby = 0;
            victim_index = rand_below_mp(10);
            for (list = 0; list < 8; list++) {
                for (i = 1; i <= player_mine_lists_mp[list][0]; i++) {
                    other = mp_moby_instances + player_mine_lists_mp[list][i] * 256;
                    if (other != 0 && other->unk_20 != 0xFE && other->unk_20 != 0xFD && other->unk_BC == 0
                        && ((MineSpawnHeldOtherUnk68 *)other->unk_68)->unk_5C != -1 && other != moby
                        && (*(unsigned long *)&other->unk_20 & 0x16) == 6) {
                        if (vec_distance_squared(&other->unk_10, &moby->position) < 900.0f) {
                            if (nearby == victim_index) {
                                victim = other;
                            }
                            nearby++;
                        }
                    }
                }
            }
            if (nearby > 10 && victim != 0) {
                ((MineSpawnHeldVictimUnk68 *)victim->unk_68)->unk_5C = -2;
                victim->unk_30 = 0xFF;
            }
        }
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L39_0053BB08 */

/* localdecomp:start func_L39_0053BE50 */

/* Returns the shot with shot id shot_id from player player_index's list of deployed mobys, or 0. */
struct Moby *player_shot_find(s32 player_index, s32 shot_id) {
    s32 i;
    struct Moby *moby;
    struct PlayerShotFindVars *pvars;

    for (i = 1; i <= player_mine_lists_mp[player_index][0]; i++) {
        moby = mp_moby_instances + player_mine_lists_mp[player_index][i] * 256;
        pvars = moby->pvar;
        if (pvars != 0 && pvars->unk_7E == shot_id) {
            return moby;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_0053BE50 */

/* localdecomp:start func_L39_0053BED0 */
typedef struct MineGuber MineGuber;
__asm__(".extern D_L39_0024CE20, 32");
extern f32 vec_distance(void *, void *);
extern MineGuber *guber_find(s32);
extern s32 moby_play_sound_mp(s32, s32, struct Moby *);
extern void hero_lost_mine_id_add_mp(u8 *, s32);
extern struct Moby *player_shot_find(s32, s32);

/* sets x up for target o: state, timer and the flag at 0x52; clears 0x40 */
static __inline__ void start_0053BED0(struct MineEventApplyVars *x, u8 *o, s32 timer, s16 n, s32 state) {
    x->target = o;
    x->state = state;
    x->timer = timer;
    x->unk_52 = n;
    x->unk_40 = 0;
}

/* Applies a network event about a shot: type 0x10 destroys it, 0x20 gives it a homing target
   (the earliest claim wins) and 0x40 says where it landed, destroying the local copy if it is
   more than 15 away (squared distance). */
void mine_event_apply(MineNetEvent *event) {
    s32 player_index;
    s32 shot_id;
    struct Moby *moby;
    struct MineEventApplyVars *pvars;
    u8 *target;
    MineGuber *guber;
    player_index = event->key >> 16;
    shot_id = event->key & 0xFFFF;
    moby = player_shot_find(player_index, shot_id);
    if (moby == 0) {
        if (event->type == 0x40 && mp_player_objects[player_index] != 0) {
            hero_lost_mine_id_add_mp(mp_player_objects[player_index], shot_id);
        }
        return;
    }
    pvars = moby->pvar;
    switch (event->type) {
    case 0x10:
        if (event->uid == 0) {
            moby->class_byte = 1;
        } else {
            pvars->unk_5C = -1;
        }
        moby->update_dist = 0xFF;
        break;
    case 0x20:
        if (pvars->unk_30 == 0 || pvars->unk_30 >= event->unk_0C) {
            pvars->unk_30 = event->unk_0C;
            guber = guber_find(event->uid);
            target = guber->vt->fn(guber);
            if (target != 0 && target[0x20] != 0xFE && target[0x20] != 0xFD) {
                if (!(vec_distance(&moby->position, target + 0x10) > 20.0f)) {
                    if (moby->state & 0x10) {
                        pvars->target = target;
                        pvars->timer = 500;
                    } else {
                        moby->state |= 0x10;
                        moby_play_sound_mp(0, 0, moby);
                        start_0053BED0(pvars, target, 500, 1, 6);
                    }
                }
            }
        }
        break;
    case 0x40: {
        f32 v[4];
        v[0] = event->x;
        v[1] = event->y;
        v[2] = event->z;
        v[3] = 0;
        if (vec_distance_squared(&moby->position, v) > 15.0f) {
            moby->class_byte = 1;
            moby->update_dist = 0xFF;
            if (mp_player_objects[player_index] != 0) {
                hero_lost_mine_id_add_mp(mp_player_objects[player_index], shot_id);
            }
        }
        break;
    }
    }
}
/* localdecomp:end func_L39_0053BED0 */
