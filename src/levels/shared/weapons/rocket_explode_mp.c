#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"
#include "vu0.h"
#include "structs/globals_weapons.h"
#include "structs/moby.h"

/* declared by functions of L39_0054A250.c, which this file was cut from */
extern s32 hero_weapon_upgraded_mp(void *, s32);
extern struct MpWeaponTable mp_weapon_table[];

/* localdecomp:start func_L39_0054C2B0 */

typedef struct {
    u8 pad0[0x54];
    s32 push_out;
    struct MpHero *ratchet;
} RocketExplodeVarsMp;
typedef struct {
    u8 pad0[0x21];
    s8 mp_weapon_index;
    u8 pad22[0x34 - 0x22];
    f32 splash_radius;
    u8 pad38[0x80 - 0x38];
} RocketBlastWeaponRowMp;

extern void vec_scale(vu0_q *, vu0_q *, f32);
extern void player_moby_lists_coll_on(s32);
extern void player_moby_lists_coll_off(void);
extern s32 ball_damage(void *, f32, s32, void *, s32);
extern void blast_damage_apply(void *, void *, void *, s32, void *, s32, s32, s32, s32, f32, f32, f32);
extern struct MpHero *mp_player_objects[2];
__asm__(".extern D_L39_0024CE20, 16");
extern u8 coll_query_moby_list[];

/* Returns the weapon table row of weapon_id, or its upgraded row when the hero has the upgrade. */
static inline RocketBlastWeaponRowMp *TabGet_0054C2B0(struct MpHero *ratchet, s32 weapon_id) {
    RocketBlastWeaponRowMp *row;
    if (hero_weapon_upgraded_mp(ratchet, weapon_id)) {
        row = &((RocketBlastWeaponRowMp *)mp_weapon_table)[((RocketBlastWeaponRowMp *)((u8 *)mp_weapon_table + (weapon_id << 7)))->mp_weapon_index];
    } else {
        row = (RocketBlastWeaponRowMp *)((u8 *)mp_weapon_table + (weapon_id << 7));
    }
    return row;
}

/* from `ryno_missile_blast` */
/* Explodes a rocket: gathers the mobys within 4 units and applies blast damage, with the splash
   radius from the weapon table. remote_forced non-zero clears bit 0 of the damage flags. */
void rocket_explode_mp(struct Moby *rocket, vu0_q *up, void *hit_moby, s32 remote_forced) {
    vu0_q back;
    vu0_q centre;
    RocketExplodeVarsMp *pvars = *(RocketExplodeVarsMp **)&rocket->pvar;
    vu0_q *pos;
    struct MpHero *player;
    f32 splash_radius;
    s32 count;
    s32 player_index;
    s32 damage_flags;
    vu0_q *cp;

    vec_scale(&back, up, -3.0f);
    splash_radius = TabGet_0054C2B0(pvars->ratchet, 4)->splash_radius;
    pos = &*(vu0_q *)&rocket->position;
    player_index = pvars->ratchet->player_index;
    player = mp_player_objects[player_index];
    player_index = -1;
    if (player != 0) {
        player_index = player->team;
    }
    player_moby_lists_coll_on(player_index);
    count = ball_damage(pos, 4.0f, 0x10, rocket, 0);
    player_moby_lists_coll_off();
    cp = &centre;
    centre = *(vu0_q *)&rocket->position;
    damage_flags = remote_forced ? 0x1010000 : 0x1010001;
    blast_damage_apply(rocket, cp, coll_query_moby_list, count, hit_moby, damage_flags, 3, 1, -1, splash_radius, (f32)pvars->push_out, 1.0f);
}
/* localdecomp:end func_L39_0054C2B0 */
