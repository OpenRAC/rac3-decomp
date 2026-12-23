#include "common.h"
#include "names/levels/frontbin.h"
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

/* declared by functions of L40_003EFDE0.c, which this file was cut from */
extern void squad_table_remove_member(Moby *, s32);

/* localdecomp:start func_L40_003F1568 */
extern u8 ranger_debris_pieces[];
extern void squad_promote_next_leader(Moby *);
extern void func_L01_00451FE0(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern s32 class_sound_play_mp(s32, s32, void *, s32);
extern void moby_point_position(void *, s32, void *);
extern void moby_sounds_stop_mp(void *, s32);

/* squad_bot_die_effects: Ends a squad bot's presence: if it led the squad the next member takes over (squad_promote_next_leader), it leaves the squad table, spawns debris,
 * plays its class sound and hides itself (+0x98 = 0, sounds stopped).
 * @param self the bot moby.
 */
void squad_bot_die_effects(Moby *moby) {
    u8 *pvar = moby->pVar;
    Vec4 tmp;

    if (*(s32 *)(pvar + 0x264) == 0x539) {
        squad_promote_next_leader(moby);
    }
    squad_table_remove_member(moby, *(s32 *)(pvar + 0x304));
    func_L01_00451FE0(moby, 0x3F, ranger_debris_pieces, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
    class_sound_play_mp(0xB, 0, moby, 0x109D);
    moby_point_position(moby, 0, &tmp);
    *(s32 *)((u8 *)moby + 0x98) = 0;
    *(u16 *)((u8 *)moby + 0x34) = (*(u16 *)((u8 *)moby + 0x34) | 0x41) & 0xEFFF;
    moby_sounds_stop_mp(moby, 1);
}
/* localdecomp:end func_L40_003F1568 */

/* localdecomp:start func_L40_003F1660 */
extern void moby_anim_blend(u8 *, s32);

/* moby_anim_blend_if_changed: Starts animation v on a moby unless it already plays it.
 * @param obj the moby.
 * @param v the animation index.
 */
void moby_anim_blend_if_changed(u8 *moby, s32 anim) {
    if (moby[67] != anim) {
        moby_anim_blend(moby, anim);
    }
}
/* localdecomp:end func_L40_003F1660 */

/* localdecomp:start func_L40_003F1688 */
/* moby_state_age_tick: Counts one more frame in the moby's current state (u16 at +0x96, saturating).
 * @param arg0 the moby.
 */
void moby_state_age_tick(void *moby) {
    u16 age;

    age = *(u16 *)((u8 *)moby + 0x96);
    if (age <= 0xFFFEU) {
        *(u16 *)((u8 *)moby + 0x96) = (u16) (age + 1);
    }
}
/* localdecomp:end func_L40_003F1688 */

/* localdecomp:start func_L40_003F16A8 */
extern u8 *unit_group_find(s32 a0);
extern u8 *unit_group_next(u8 *a0, s32 *a1);
extern f32 vec3_dot(void *, void *);

/* squad_hide_overlapping_members: Sets +0x98 to 0 on every other squad member whose velocity (pVar +0x110) points the same way as this bot's (positive dot product). squad_restore_members undoes it.
 * @param a0 the bot moby.
 */
void squad_hide_overlapping_members(u8 *moby) {
    s32 i;
    u8 *group_iter;
    u8 *entry;
    u8 *member;
    u8 *pv = *(u8 **)(moby + 104);
    f32 zero = 0.0f;

    group_iter = unit_group_find(*(s32 *)(pv + 684));
    for (i = 0; (entry = unit_group_next(group_iter, &i)) != 0 && (member = *(u8 **)(entry + 28)) != 0; i++) {
        if (member != moby) {
            if (zero < vec3_dot(pv + 272, *(u8 **)(member + 104) + 272)) {
                *(s32 *)(member + 152) = 0;
            }
        }
    }
}
/* localdecomp:end func_L40_003F16A8 */

/* localdecomp:start func_L40_003F1758 */
extern u8 *unit_group_find(s32 a0);
extern u8 *unit_group_next(u8 *a0, s32 *a1);
/* squad_restore_members: Gives every other member of this bot's group its +0x98 back from its class data (+0x10), undoing squad_hide_overlapping_members.
 * @param a0 the bot moby.
 */
void squad_restore_members(u8 *moby) {
    s32 i;
    u8 *group_iter;
    u8 *entry;
    u8 *member;
    group_iter = unit_group_find(*(s32 *)(*(u8 **)(moby + 104) + 684));
    for (i = 0; (entry = unit_group_next(group_iter, &i)) != 0 && (member = *(u8 **)(entry + 28)) != 0; i++) {
        if (member != moby) {
            *(s32 *)(member + 152) = *(s32 *)(*(u8 **)(member + 36) + 16);
        }
    }
}
/* localdecomp:end func_L40_003F1758 */

/* localdecomp:start func_L40_003F17E0 */
/* squad_leader_number_followers: Gives each live follower of a squad leader its place in the line (pVar +0x330 = 1, 2, 3...). Dead or hidden bots (states 0xFD, 0xFE, 0x25) are skipped.
 * @param self the leader moby.
 */
void squad_leader_number_followers(Moby *leader) {
    Vars *pvar = leader->pVar;
    s32 place = 1;
    s32 i;

    *(s32 *)((u8 *)pvar + 0x330) = 0;
    for (i = 0; i < pvar->count; i++) {
        Moby *member = pvar->items[i];
        u8 st = member->field_20;
        if (st == 0xFD || st == 0xFE || st == 0x25) {
            continue;
        }
        if (member->pVar != pvar) {
            *(s32 *)((u8 *)member->pVar + 0x330) = place++;
        }
    }
}
/* localdecomp:end func_L40_003F17E0 */

/* localdecomp:start func_L40_003F1858 */
/* squad_leader_prune_dead: Drops dead or hidden members (states 0xFD, 0xFE, 0x25) from a squad leader's member list.
 * @param self the leader moby.
 */
void squad_leader_prune_dead(Moby *leader) {
    Vars *pvar = leader->pVar;
    s32 i;
    s32 k;

    for (i = 0; i < pvar->count; i++) {
        u8 st = pvar->items[i]->field_20;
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
extern s32 coll_sphere_push(void *a0, s32 a1, u8 *a2, f32 f12);
/* unit_position_is_clear: Tests whether a unit would fit at a position: a sphere of its radius (pVar +0x70), raised by its height (+0x74), must not touch level collision.
 * @param a0 the unit moby.
 * @param a1 the position.
 * @return 1 when clear.
 */
s32 unit_position_is_clear(u8 *unit, u128_3F1460 *pos) {
    u128_3F1460 tmp = *pos;
    u8 *pvar = *(u8 **)(unit + 104);
    ((f32 *)&tmp)[2] += *(f32 *)(pvar + 116) + *(f32 *)(pvar + 112);
    return coll_sphere_push(&tmp, 16, unit, *(f32 *)(pvar + 112)) == 0;
}
/* localdecomp:end func_L40_003F1908 */
