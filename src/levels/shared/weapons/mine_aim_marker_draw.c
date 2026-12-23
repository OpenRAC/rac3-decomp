#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* declared by functions of L39_00537998.c, which this file was cut from */
typedef int u128_t __attribute__((mode(TI)));
extern u8 *moby_spawn(s32, s32);
extern void moby_update_bounds(u8 *);
extern f32 rand_range_mp(f32, f32);
extern s32 frame_count_mp;
extern u8 *mp_player_objects[8] __attribute__((section(".sdata")));
extern void mine_aim_marker_draw(u8 *);

/* localdecomp:start func_L39_0053BA68 */
extern void spinning_decals_draw_mp(u8 *, u8 *, void *, s32, f32);
extern u8 *mp_player_objects[8] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024CE20, 32");
extern s32 split_screen_view_index;

/* Draw callback: shows the landing marker of a shot still in the hand, only in the view of the
   player holding it. */
void mine_aim_marker_draw(u8 *moby) {
    u8 *pvars;
    u8 *player;
    u16 player_index;

    if (moby == 0 || moby[0x20] == 0xFE) {
        return;
    }
    if (moby[0x20] == 0xFD) {
        return;
    }
    pvars = *(u8 **)(moby + 0x68);
    if (pvars == 0) {
        return;
    }
    player_index = *(u16 *)(pvars + 0x7C);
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
    if (*(s16 *)(pvars + 0x36) == 0) {
        spinning_decals_draw_mp(pvars + 0x10, pvars + 0x20, 0, 1, 1.0f);
    }
}
/* localdecomp:end func_L39_0053BA68 */

/* localdecomp:start func_L39_0053BB08 */
#include "vu0.h"


extern u8 *moby_spawn(s32, s32);
extern void moby_update_bounds(u8 *);
extern f32 rand_range_mp(f32, f32);
extern s32 frame_count_mp;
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
u8 *mine_spawn_held(s32 owner, u8 *player, u128_t *pos) {
    u8 *moby;
    u8 *pvars;
    u8 *victim;
    s32 nearby;
    s32 victim_index;
    s32 list;
    s32 i;
    u8 *other;
    s32 idx;

    /* Spawns the shot held by player. When a local player already has more than 10 stuck shots
       close by, a random one of them is marked for destruction. */
    moby = moby_spawn(0x1099, 0x80);
    if (moby != 0) {
        pvars = *(u8 **)(moby + 0x68);
        if (D_001D5BCC_sda == 0x30) {
            mine_coll_line_flags = 0x20;
        }
        moby[0x30] = 0xFF;
        *(s16 *)(moby + 0x32) = 0x40;
        *(f32 *)(moby + 0x2C) *= 0.5f;
        moby[0x31] = 1;
        *(s32 *)(moby + 0xB8) = owner;
        moby[0x20] = 0;
        *(s16 *)(pvars + 0x36) = 0;
        qzero(pvars);
        *(s32 *)(pvars + 0x74) = 0;
        pvars[0x51] = 0;
        *(u16 *)(pvars + 0x7C) = *(u16 *)(player + 0x2544);
        *(s32 *)(moby + 0x90) = *(s32 *)player;
        idx = *(s32 *)(player + 0x2548);
        *(u16 *)(moby + 0x34) |= 0x10;
        *(s32 *)(moby + 0x78) = D_L39_0024ADB0[idx];
        *(u128_t *)(moby + 0x10) = *pos;
        *(f32 *)(pvars + 0x38) = rand_range_mp(0.020943953f, 0.06283186f);
        {
            s32 d;
            f32 t = rand_range_mp(0.020943953f, 0.06283186f);
            f32 z = 0.0f;
            d = frame_count_mp;
            *(f32 *)(pvars + 0x64) = z;
            *(f32 *)(pvars + 0x3C) = t;
            *(f32 *)(pvars + 0x60) = z;
            *(f32 *)(pvars + 0x70) = z;
            *(f32 *)(pvars + 0x6C) = z;
            *(s32 *)(pvars + 0x5C) = d;
            *(s32 *)(pvars + 0x68) = -1;
        }
        *(s32 *)(moby + 0x98) = 0;
        if (player != 0) {
            if ((*(unsigned long *)(player + 0x1A08) & 0xFFFF0000) != 0 || *(s32 *)(player + 0x1310) == 2 || *(s16 *)(player + 0x2488) != 0) {
                *(u16 *)(moby + 0x34) |= 0x41;
            }
        }
        if (player[0x1A14] != 0) {
            victim = 0;
            nearby = 0;
            victim_index = rand_below_mp(10);
            for (list = 0; list < 8; list++) {
                for (i = 1; i <= player_mine_lists_mp[list][0]; i++) {
                    other = mp_moby_instances + player_mine_lists_mp[list][i] * 256;
                    if (other != 0 && other[0x20] != 0xFE && other[0x20] != 0xFD && other[0xBC] == 0
                        && *(s32 *)(*(u8 **)(other + 0x68) + 0x5C) != -1 && other != moby
                        && (*(unsigned long *)(other + 0x20) & 0x16) == 6) {
                        if (vec_distance_squared(other + 0x10, moby + 0x10) < 900.0f) {
                            if (nearby == victim_index) {
                                victim = other;
                            }
                            nearby++;
                        }
                    }
                }
            }
            if (nearby > 10 && victim != 0) {
                *(s32 *)(*(u8 **)(victim + 0x68) + 0x5C) = -2;
                victim[0x30] = 0xFF;
            }
        }
        moby_update_bounds(moby);
    }
    return moby;
}
/* localdecomp:end func_L39_0053BB08 */

/* localdecomp:start func_L39_0053BE50 */
extern s16 player_mine_lists_mp[][64];
extern u8 *mp_moby_instances;

/* Returns the shot with shot id shot_id from player player_index's list of deployed mobys, or 0. */
u8 *player_shot_find(s32 player_index, s32 shot_id) {
    s32 i;
    u8 *moby;
    u8 *pvars;

    for (i = 1; i <= player_mine_lists_mp[player_index][0]; i++) {
        moby = mp_moby_instances + player_mine_lists_mp[player_index][i] * 256;
        pvars = *(u8 **)(moby + 104);
        if (pvars != 0 && *(s16 *)(pvars + 126) == shot_id) {
            return moby;
        }
    }
    return 0;
}
/* localdecomp:end func_L39_0053BE50 */

/* localdecomp:start func_L39_0053BED0 */
typedef struct MineGuber MineGuber;
typedef struct {
    u8 pad0[16];
    u8 *(*fn)(MineGuber *);
} MineGuberVtable;
struct MineGuber {
    u8 pad0[20];
    MineGuberVtable *vt;
};
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    s32 w0C;
    u32 type;
    s32 w14;
    u32 key;
} MineNetEvent;
typedef struct {
    u8 pad0[0x40];
    s32 w40;
    u8 pad44[4];
    s32 w48;
    u8 pad4C[4];
    s32 w50;
} X_53BED0;
extern u8 *mp_player_objects[8] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024CE20, 32");
extern f32 vec_distance(void *, void *);
extern f32 vec_distance_squared(void *, void *);
extern MineGuber *guber_find(s32);
extern s32 moby_play_sound_mp(s32, s32, u8 *);
extern void hero_lost_mine_id_add_mp(u8 *, s32);
extern u8 *player_shot_find(s32, s32);

/* sets x up for target o: state, timer and the flag at 0x52; clears 0x40 */
static __inline__ void start_0053BED0(u8 *x, u8 *o, s32 timer, s16 n, s32 state) {
    *(u8 **)(x + 0x54) = o;
    *(s32 *)(x + 0x48) = state;
    *(s32 *)(x + 0x58) = timer;
    *(s16 *)(x + 0x52) = n;
    *(s32 *)(x + 0x40) = 0;
}

/* Applies a network event about a shot: type 0x10 destroys it, 0x20 gives it a homing target
   (the earliest claim wins) and 0x40 says where it landed, destroying the local copy if it is
   more than 15 away (squared distance). */
void mine_event_apply(MineNetEvent *event) {
    s32 player_index;
    s32 shot_id;
    u8 *moby;
    u8 *pvars;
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
    pvars = *(u8 **)(moby + 0x68);
    switch (event->type) {
    case 0x10:
        if (event->w14 == 0) {
            moby[0xBC] = 1;
        } else {
            *(s32 *)(pvars + 0x5C) = -1;
        }
        moby[0x30] = 0xFF;
        break;
    case 0x20:
        if (*(s32 *)(pvars + 0x30) == 0 || *(s32 *)(pvars + 0x30) >= event->w0C) {
            *(s32 *)(pvars + 0x30) = event->w0C;
            guber = guber_find(event->w14);
            target = guber->vt->fn(guber);
            if (target != 0 && target[0x20] != 0xFE && target[0x20] != 0xFD) {
                if (!(vec_distance(moby + 0x10, target + 0x10) > 20.0f)) {
                    if (moby[0x20] & 0x10) {
                        *(u8 **)(pvars + 0x54) = target;
                        *(s32 *)(pvars + 0x58) = 500;
                    } else {
                        moby[0x20] |= 0x10;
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
        if (vec_distance_squared(moby + 0x10, v) > 15.0f) {
            moby[0xBC] = 1;
            moby[0x30] = 0xFF;
            if (mp_player_objects[player_index] != 0) {
                hero_lost_mine_id_add_mp(mp_player_objects[player_index], shot_id);
            }
        }
        break;
    }
    }
}
/* localdecomp:end func_L39_0053BED0 */
