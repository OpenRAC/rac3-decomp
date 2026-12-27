#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_gameplay_records.h"

typedef struct MobyLocal Moby;
typedef struct {
    /* 0x00 */ u8 pad0[0x29C];
    /* 0x29C */ s32 unk_29C;
    /* 0x2A0 */ u8 pad2A0[0x5C];
    /* 0x2FC */ s32 count;
    /* 0x300 */ s32 unk_300;
    /* 0x304 */ s32 unk_304;
    /* 0x308 */ u8 pad308[8];
    /* 0x310 */ Moby *items[1];
    /* 0x314 */ u8 unk_314[0x28];
    /* 0x33C */ u8 unk_33C;
    /* 0x33D */ u8 unk_33D;
} Vars;
typedef struct {
    u8 pad0[0x354];
    s32 unk_354;
    u8 pad358[8];
    vu0_v4 pos;
} VarsB;
struct MobyLocal {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[0x47];
    void *pVar;
};

/* localdecomp:start func_L40_003F0B28 */
typedef struct {
    s32 count;
    s32 id;
    s32 pad8[2];
    s32 items[8];
} SquadRecord;

extern u8 *squad_table[];

/*
 * Adds a squad bot to the squad whose id (the followed player's UID) is given. The 8 squads are
 * the mobys at `squad_table`; each pVar holds count, id and a list of 8 members.
 * @param a0 the bot moby.
 * @param id the squad id.
 */
void squad_table_add_member(s32 unit, s32 id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        struct Moby *squad = (struct Moby *)squad_table[i];
        if (squad != 0) {
            SquadRecord *rec = squad->pvar;
            if (rec->id == id) {
                if (rec->count < 8) {
                    rec->items[rec->count] = unit;
                    rec->count++;
                }
                return;
            }
        }
    }
}
/* localdecomp:end func_L40_003F0B28 */

/* localdecomp:start func_L40_003F0B90 */
extern void players_scan_unused(Moby *);

/*
 * Removes a squad bot from its squad and shifts the list down, then runs `players_scan_unused` on
 * the bot (also when no squad had it).
 * @param m the bot moby.
 * @param id the squad id.
 */
void squad_table_remove_member(Moby *unit, s32 id) {
    s32 i;
    s32 j;

    for (i = 0; i < 8; i++) {
        struct Moby *squad_moby = squad_table[i];
        if (squad_moby != 0) {
            s32 *rec = squad_moby->pvar;
            if (rec[1] == id) {
                for (j = 0; j < rec[0]; j++) {
                    Moby **members = (Moby **)(rec + 4);
                    if (members[j] == unit) {
                        s32 k;
                        for (k = j + 1; k < rec[0]; k++) {
                            members[k - 1] = members[k];
                        }
                        rec[0]--;
                        players_scan_unused(unit);
                        return;
                    }
                }
            }
        }
    }
    players_scan_unused(unit);
}
/* localdecomp:end func_L40_003F0B90 */

/* localdecomp:start func_L40_003F0C68 */
/*
 * @param id the squad id.
 * @return the member count of that squad, or 0.
 */
s32 squad_table_member_count(s32 id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        struct Moby *squad_moby = squad_table[i];
        if (squad_moby != 0) {
            s32 *rec = squad_moby->pvar;
            if (rec[1] == id) {
                return rec[0];
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L40_003F0C68 */

/* localdecomp:start func_L40_003F0CB0 */
extern s32 moby_trigger_once(u8 *a0);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s32 unk_04;
} SquadTableCallForIdVars;

/*
 * Looks up the squad moby with this id and returns what `moby_trigger_once` gives for it.
 * @param a0 the squad id.
 */
s32 squad_table_call_for_id(s32 id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        struct Moby *squad_moby = squad_table[i];
        if (squad_moby != 0 && ((SquadTableCallForIdVars *)squad_moby->pvar)->unk_04 == id) {
            return moby_trigger_once(squad_moby);
        }
    }
    return 0;
}
/* localdecomp:end func_L40_003F0CB0 */

/* localdecomp:start func_L40_003F0D10 */
/*
 * Sets pVar +0x26C of each follower of a squad leader to the given value and marks them (+0x33E =
 * 1).
 * @param a0 the leader moby.
 * @param a1 the value.
 */
void squad_leader_set_followers_value(struct Moby *leader, int value)
{
    struct SquadVars *pvar = leader->pvar;
    int i;
    for (i = 0; i < pvar->count; i++) {
        struct SquadFollowerVars *follower_pvar = ((struct Moby *)((char **)(&pvar->unk_30C[4]))[i])->pvar;
        follower_pvar->unk_26C = value;
        follower_pvar->unk_33E = 1;
    }
}
/* localdecomp:end func_L40_003F0D10 */

/* localdecomp:start func_L40_003F0D58 */


extern s32 guber_find_player(s32);
extern void squad_table_remove_member(Moby *, s32);

/*
 * Releases all followers of a squad leader. Each follower leaves the squad table, forgets the
 * player it followed, gets flag +0x33D set, goes to state 1 and takes its current position as its
 * destination.
 * @param self the leader moby.
 */
void squad_leader_release_followers(Moby *self) {
    Vars *pvar = self->pVar;
    s32 i;

    guber_find_player(pvar->unk_304);
    for (i = 0; i < pvar->count; i++) {
        Vars *follower_pvar = pvar->items[i]->pVar;
        squad_table_remove_member(pvar->items[i], follower_pvar->unk_304);
        follower_pvar->unk_33D = 1;
        follower_pvar->unk_304 = 0;
        follower_pvar->unk_29C = 0;
        follower_pvar->unk_300 = 1;
        follower_pvar->unk_33C = 0;
        pvar->items[i]->state = 1;
        ((VarsB *)follower_pvar)->pos = pvar->items[i]->pos;
        ((VarsB *)follower_pvar)->unk_354 = 0;
    }
}
/* localdecomp:end func_L40_003F0D58 */
