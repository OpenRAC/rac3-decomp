#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "pvars/shared_moby.h"
#include "structs/moby.h"
#include "structs/shared_gameplay_records.h"
#include "structs/mp_match.h"

/* declared by functions of L40_00420998.c, which this file was cut from */
extern s32 moby_is_class_1f1e(struct Moby *a0);

/* localdecomp:start func_L40_00422678 */
extern void moby_set_state(u8 *, s32, s32);
extern void moby_remove_attached(u8 *);
extern s32 moby_is_class_1af2(struct Moby *);
extern void moby_spawn_attached_child(struct Moby *);

/*
 * Puts a structure moby back to its idle, visible state: state 1, class flags and hit mask
 * restored, attached child removed, health at pVar +0x30 set to 1.0; a class 0x1AF2 moby also runs
 * `moby_spawn_attached_child`. Ignores mobys in state 0xFE or 0xFD.
 * @param moby the moby.
 */
void moby_revive_to_idle(struct Moby *moby) {
    struct MobyReviveToIdleVars *vars;

    if (moby == 0) {
        return;
    }
    if (moby->state == 254) {
        return;
    }
    if (moby->state == 253) {
        return;
    }
    vars = moby->pvar;
    moby_set_state(moby, 1, -1);
    moby->mode_flags &= 0xFFBE;
    moby->mode_flags |= moby->pclass->mode_flags & 0x1000;
    moby->collision = moby->pclass->collision;
    moby->hit = 255;
    moby_remove_attached(moby);
    vars->unk_30 = 1.0f;
    moby->mode_flags |= 0x1000;
    if (moby_is_class_1af2(moby) != 0) {
        moby_spawn_attached_child(moby);
    }
}
/* localdecomp:end func_L40_00422678 */

/* localdecomp:start func_L40_00422730 */
extern void moby_revive_to_idle(struct Moby *);
extern s32 moby_enabled_in_game_mode(struct Moby *);

/*
 * When `moby_enabled_in_game_mode` allows it, marks pVar +0x84 and sets the revive delay (+0x70,
 * 30000 for a moby already running, else 30); a running moby is also revived at once
 * (moby_revive_to_idle). Ignores mobys in state 0xFE or 0xFD.
 * @param moby the moby.
 */
void moby_try_revive(struct Moby *moby, s32 arg1, s32 arg2) {
    struct MobyReviveToIdleVars *vars;

    if (moby == 0) {
        return;
    }
    if (moby->state == 254) {
        return;
    }
    if (moby->state == 253) {
        return;
    }
    vars = moby->pvar;
    if (moby->state == 254) {
        return;
    }
    if (moby->state == 253) {
        return;
    }
    if (moby_enabled_in_game_mode(moby) == 0) {
        return;
    }
    vars->unk_84 = 1;
    if (moby_is_class_1af2(moby) != 0) {
        moby_spawn_attached_child(moby);
    }
    if (moby->state != 0) {
        vars->unk_70 = 30000;
        ((void (*)(u8 *, s32, s32))moby_revive_to_idle)(moby, arg1, arg2);
    } else {
        vars->unk_70 = 30;
    }
}
/* localdecomp:end func_L40_00422730 */

/* localdecomp:start func_L40_004227F8 */
extern s32 D_L40_00247718[2] __attribute__((section(".sdata")));
extern s32 D_L40_00247720[2] __attribute__((section(".sdata")));
/*
 * A net-sync table callback: for var id 0x4027571 returns the table D_L40_00247718, for 0x4027572
 * D_L40_00247720 (size 4 in *out_size); else 0.
 * @return the table pointer, or 0.
 */
s32 *moby_net_var_lookup(struct Moby *moby, s32 var_id, s32 *out_size) {
    s32 *r = 0;
    switch (var_id) {
    case 0x4027571:
        r = D_L40_00247718;
        *out_size = 4;
        break;
    case 0x4027572:
        r = D_L40_00247720;
        *out_size = 4;
        break;
    }
    return r;
}
/* localdecomp:end func_L40_004227F8 */

/* localdecomp:start func_L40_00422848 */
extern s32 moby_guber_event_find(s32, s32, s32);
/*
 * Same as moby_event_pending_kind0 (`moby_event_pending_kind0`), a second copy of the test.
 * @return 1 or 0.
 */
s32 moby_event_pending_kind0_copy(s32 moby) {
    return moby_guber_event_find(moby, 0, 0) != 0;
}
/* localdecomp:end func_L40_00422848 */

/* localdecomp:start func_L40_00422870 */
extern f32 vec_distance_squared(void *, void *);
extern s32 moby_guber_event_new(s32 a0, s32 a1, s32 a2, s32 a3);
extern s32 match_enabled_player_count(void);
extern s32 mp_source_enabled(s32);
extern s32 mp_rand(void);
extern s32 mp_source_to_stat_slot(u32);
extern s32 mp_stat_slot_to_source(s32);
extern void guber_event_write(s32 a0, void *a1, s32 a2);
extern u8 *mp_player_table[8] __attribute__((section(".sdata")));
extern struct MpMatchSettings *mp_match_settings_l40;

/*
 * Queues a kind-0 event on the moby with a delay of 250 when the player is not within 2 of it, or
 * another player is within about 4.5 of that player, else 0. For a class 0x1F1E moby it also
 * writes one extra byte: a random other player slot picked from the match setting byte
 * `mp_match_settings_l40` +0x199.
 * @param moby the moby
 * @param player the user.
 */
void moby_send_use_event(struct Moby *moby, u8 *player) {
    s32 delay = 0;
    s32 i;
    s32 j;
    struct MpPlayerTableRecord *other_player;
    s32 event;
    u8 allowed_bits;
    s32 k;
    s32 n;
    s32 me;
    u8 buf[1];

    if (player == 0 || !(vec_distance_squared(player + 0xA0, &moby->position) < 4.0f)) {
        delay = 250;
    } else {
        for (i = 0; i < 8; i++) {
            other_player = mp_player_table[i];
            if (other_player != 0 && other_player != player && vec_distance_squared(player + 0xA0, &other_player->unk_A0) < 20.0f) {
                delay = 250;
                break;
            }
        }
    }
    event = moby_guber_event_new((s32)moby, 0, 0, delay);
    if (moby_is_class_1f1e(moby) != 0) {
        allowed_bits = mp_match_settings_l40->options.weapon_mask;
        k = 0;
        n = match_enabled_player_count();
        if (mp_source_enabled(1) != 0) {
            n--;
        }
        if (n >= 2) {
            k = mp_rand() % n;
        }
        me = mp_source_to_stat_slot(1);
        for (j = 0; j < 8; j++) {
            if (j != me && ((allowed_bits >> j) & 1)) {
                if (k == 0) {
                    break;
                }
                k--;
            }
        }
        buf[0] = mp_stat_slot_to_source(j);
        guber_event_write(event, buf, 1);
    }
}
/* localdecomp:end func_L40_00422870 */
