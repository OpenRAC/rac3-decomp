#include "common.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;
typedef struct Moby Moby;
typedef struct {
    u8 pad0[0x29C];
    s32 field_29C;
    u8 pad2A0[0x5C];
    s32 count;
    s32 field_300;
    s32 field_304;
    u8 pad308[8];
    Moby *items[1];
} Vars;
typedef struct {
    u8 pad0[0x354];
    s32 field_354;
    u8 pad358[8];
    Vec4 pos;
} VarsB;
struct Moby {
    u8 pad0[0x10];
    Vec4 pos;
    u8 field_20;
    u8 pad21[0x47];
    void *pVar;
};
typedef int u128_3F1460 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec4_003F1538;

/* localdecomp:start func_L40_003F0B28 */
typedef struct {
    s32 count;
    s32 id;
    s32 pad8[2];
    s32 items[8];
} SquadRecord;

extern u8 *squad_table[];

/* squad_table_add_member: Adds a squad bot to the squad whose id (the followed player's UID) is given. The 8 squads are the mobys at `squad_table`; each pVar holds count, id and a list of 8 members.
 * @param a0 the bot moby.
 * @param id the squad id.
 */
void squad_table_add_member(s32 unit, s32 id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        u8 *squad = squad_table[i];
        if (squad != 0) {
            SquadRecord *rec = *(SquadRecord **)(squad + 104);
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
extern u8 *squad_table[];
extern void players_scan_unused(Moby *);

/* squad_table_remove_member: Removes a squad bot from its squad and shifts the list down, then runs `players_scan_unused` on the bot (also when no squad had it).
 * @param m the bot moby.
 * @param id the squad id.
 */
void squad_table_remove_member(Moby *unit, s32 id) {
    s32 i;
    s32 j;

    for (i = 0; i < 8; i++) {
        u8 *squad_moby = squad_table[i];
        if (squad_moby != 0) {
            s32 *rec = *(s32 **)(squad_moby + 0x68);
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
extern u8 *squad_table[];
/* squad_table_member_count: @param id the squad id.
 * @return the member count of that squad, or 0.
 */
s32 squad_table_member_count(s32 id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        u8 *squad_moby = squad_table[i];
        if (squad_moby != 0) {
            s32 *rec = *(s32 **)(squad_moby + 104);
            if (rec[1] == id) {
                return rec[0];
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L40_003F0C68 */

/* localdecomp:start func_L40_003F0CB0 */
extern u8 *squad_table[];
extern s32 moby_trigger_once(u8 *a0);
/* squad_table_call_for_id: Looks up the squad moby with this id and returns what `moby_trigger_once` gives for it.
 * @param a0 the squad id.
 */
s32 squad_table_call_for_id(s32 id) {
    s32 i;
    for (i = 0; i < 8; i++) {
        u8 *squad_moby = squad_table[i];
        if (squad_moby != 0 && *(s32 *)(*(u8 **)(squad_moby + 104) + 4) == id) {
            return moby_trigger_once(squad_moby);
        }
    }
    return 0;
}
/* localdecomp:end func_L40_003F0CB0 */

/* localdecomp:start func_L40_003F0D10 */
/* squad_leader_set_followers_value: Sets pVar +0x26C of each follower of a squad leader to the given value and marks them (+0x33E = 1).
 * @param a0 the leader moby.
 * @param a1 the value.
 */
void squad_leader_set_followers_value(char *leader, int value)
{
    char *pvar = *(char **)(leader + 0x68);
    int i;
    for (i = 0; i < *(int *)(pvar + 0x2FC); i++) {
        char *follower_pvar = *(char **)(*(char **)(pvar + 0x310 + i * 4) + 0x68);
        *(int *)(follower_pvar + 0x26C) = value;
        *(char *)(follower_pvar + 0x33E) = 1;
    }
}
/* localdecomp:end func_L40_003F0D10 */

/* localdecomp:start func_L40_003F0D58 */





extern s32 guber_find_player(s32);
extern void squad_table_remove_member(Moby *, s32);

/* squad_leader_release_followers: Releases all followers of a squad leader. Each follower leaves the squad table, forgets the player it followed (+0x304, +0x29C), gets flag +0x33D set,
 * goes to state 1 and takes its current position as its destination.
 * @param self the leader moby.
 */
void squad_leader_release_followers(Moby *self) {
    Vars *pvar = self->pVar;
    s32 i;

    guber_find_player(pvar->field_304);
    for (i = 0; i < pvar->count; i++) {
        Vars *follower_pvar = pvar->items[i]->pVar;
        squad_table_remove_member(pvar->items[i], follower_pvar->field_304);
        ((u8 *)follower_pvar)[829] = 1;
        follower_pvar->field_304 = 0;
        follower_pvar->field_29C = 0;
        follower_pvar->field_300 = 1;
        ((u8 *)follower_pvar)[828] = 0;
        pvar->items[i]->field_20 = 1;
        ((VarsB *)follower_pvar)->pos = pvar->items[i]->pos;
        ((VarsB *)follower_pvar)->field_354 = 0;
    }
}
/* localdecomp:end func_L40_003F0D58 */
