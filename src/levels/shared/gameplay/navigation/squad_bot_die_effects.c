#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/gameplay_types.h"

typedef struct Moby Moby;

/* declared by functions of L40_003EFDE0.c, which this file was cut from */
extern void squad_table_remove_member(Moby *, s32);

/* localdecomp:start func_L40_003F1568 */
extern u8 ranger_debris_pieces[];
extern void squad_promote_next_leader(Moby *);
extern void crate_debris_spawn(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern s32 class_sound_play_mp(s32, s32, void *, s32);
extern void moby_point_position(void *, s32, void *);
extern void moby_sounds_stop_mp(void *, s32);

/*
 * Ends a squad bot's presence: if it led the squad the next member takes over
 * (squad_promote_next_leader), it leaves the squad table, spawns debris, plays its class sound and
 * hides itself (+0x98 = 0, sounds stopped).
 * @param self the bot moby.
 */
void squad_bot_die_effects(Moby *moby) {
    struct SquadVars *pvar = moby->pvar;
    vu0_v4 tmp;

    if (pvar->unk_264 == 0x539) {
        squad_promote_next_leader(moby);
    }
    squad_table_remove_member(moby, pvar->unk_304);
    crate_debris_spawn(moby, 0x3F, ranger_debris_pieces, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
    class_sound_play_mp(0xB, 0, moby, 0x109D);
    moby_point_position(moby, 0, &tmp);
    moby->collision = 0;
    moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
    moby_sounds_stop_mp(moby, 1);
}
/* localdecomp:end func_L40_003F1568 */

/* localdecomp:start func_L40_003F1660 */
extern void moby_anim_blend(struct Moby *, s32);

/*
 * Starts animation v on a moby unless it already plays it.
 * @param obj the moby.
 * @param v the animation index.
 */
void moby_anim_blend_if_changed(struct Moby *moby, s32 anim) {
    if (moby->cur_seq != anim) {
        moby_anim_blend(moby, anim);
    }
}
/* localdecomp:end func_L40_003F1660 */

/* localdecomp:start func_L40_003F1688 */
/*
 * Counts one more frame in the moby's current state (u16, saturating).
 * @param arg0 the moby.
 */
void moby_state_age_tick(struct Moby *moby) {
    u16 age;

    age = moby->state_time;
    if (age <= 0xFFFEU) {
        moby->state_time = (u16) (age + 1);
    }
}
/* localdecomp:end func_L40_003F1688 */

/* localdecomp:start func_L40_003F16A8 */
extern u8 *unit_group_find(s32 a0);
extern u8 *unit_group_next(u8 *a0, s32 *a1);
extern f32 vec3_dot(void *, void *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x1C];
    /* 0x1C */ u8 *member;
} SquadBotDieEffectsEntry;


/*
 * Sets +0x98 to 0 on every other squad member whose velocity (pVar +0x110) points the same way as
 * this bot's (positive dot product). squad_restore_members undoes it.
 * @param a0 the bot moby.
 */
void squad_hide_overlapping_members(struct Moby *moby) {
    s32 i;
    u8 *group_iter;
    SquadBotDieEffectsEntry *entry;
    struct Moby *member;
    struct SquadHideOverlappingMembersVars *pv = moby->pvar;
    f32 zero = 0.0f;

    group_iter = unit_group_find(pv->group_id);
    for (i = 0; (entry = unit_group_next(group_iter, &i)) != 0 && (member = entry->member) != 0; i++) {
        if (member != moby) {
            if (zero < vec3_dot(pv->unk_110, ((u8 *)member->pvar) + 272)) {
                member->collision = 0;
            }
        }
    }
}
/* localdecomp:end func_L40_003F16A8 */

/* localdecomp:start func_L40_003F1758 */
/*
 * Gives every other member of this bot's group its +0x98 back from its class data, undoing
 * squad_hide_overlapping_members.
 * @param a0 the bot moby.
 */
void squad_restore_members(struct Moby *moby) {
    s32 i;
    u8 *group_iter;
    SquadBotDieEffectsEntry *entry;
    struct Moby *member;
    group_iter = unit_group_find(((struct SquadVars *)moby->pvar)->group_id);
    for (i = 0; (entry = unit_group_next(group_iter, &i)) != 0 && (member = entry->member) != 0; i++) {
        if (member != moby) {
            member->collision = member->pclass->collision;
        }
    }
}
/* localdecomp:end func_L40_003F1758 */

/* localdecomp:start func_L40_003F17E0 */
/*
 * Gives each live follower of a squad leader its place in the line (pVar +0x330 = 1, 2, 3...).
 * Dead or hidden bots (states 0xFD, 0xFE, 0x25) are skipped.
 * @param self the leader moby.
 */
void squad_leader_number_followers(Moby *leader) {
    SquadBotDieEffectsVars *pvar = leader->pvar;
    s32 place = 1;
    s32 i;

    pvar->items[8] = 0;
    for (i = 0; i < pvar->count; i++) {
        Moby *member = pvar->items[i];
        u8 st = member->state;
        if (st == 0xFD || st == 0xFE || st == 0x25) {
            continue;
        }
        if (member->pvar != pvar) {
            ((struct SquadVars *)member->pvar)->unk_330 = place++;
        }
    }
}
/* localdecomp:end func_L40_003F17E0 */

/* localdecomp:start func_L40_003F1858 */
/*
 * Drops dead or hidden members (states 0xFD, 0xFE, 0x25) from a squad leader's member list.
 * @param self the leader moby.
 */
void squad_leader_prune_dead(Moby *leader) {
    SquadBotDieEffectsVars *pvar = leader->pvar;
    s32 i;
    s32 k;

    for (i = 0; i < pvar->count; i++) {
        u8 st = pvar->items[i]->state;
        if (st == 0xFD || st == 0xFE || st == 0x25) {
            for (k = i + 1; k < pvar->count; k++) {
                pvar->items[k - 1] = pvar->items[k];
            }
            pvar->count--;
        }
    }
}
/* localdecomp:end func_L40_003F1858 */

/* localdecomp:start func_L40_003F1908 */
extern s32 coll_sphere_push(void *a0, s32 a1, struct Moby *a2, f32 f12);
/*
 * Tests whether a unit would fit at a position: a sphere of its radius (pVar +0x70), raised by its
 * height, must not touch level collision.
 * @param a0 the unit moby.
 * @param a1 the position.
 * @return 1 when clear.
 */
s32 unit_position_is_clear(struct Moby *unit, vu0_q *pos) {
    vu0_q tmp = *pos;
    struct SquadVars *pvar = unit->pvar;
    ((vu0_v4 *) &tmp)->z += pvar->unk_74 + pvar->unk_70;
    return coll_sphere_push(&tmp, 16, unit, pvar->unk_70) == 0;
}
/* localdecomp:end func_L40_003F1908 */
