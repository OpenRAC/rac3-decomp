#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* declared by functions of L39_0054A250.c, which this file was cut from */
typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad22[0x28 - 0x22];
    f32 f28;
    u8 pad2C[0x80 - 0x2C];
} T_0054A250;
extern s32 hero_weapon_upgraded_mp(void *, s32);
extern T_0054A250 mp_weapon_table[];

/* localdecomp:start func_L39_0054C2B0 */
typedef int u128_0054C2B0 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x2544];
    s32 w2544;
} RocketOwnerHeroMp;
typedef struct {
    u8 pad0[0x2548];
    s32 w2548;
} RocketOwnerPlayerMp;
typedef struct {
    u8 pad0[0x54];
    s32 w54;
    RocketOwnerHeroMp *p58;
} RocketExplodeVarsMp;
typedef struct {
    u8 pad0[0x10];
    u128_0054C2B0 pos;
    u8 pad20[0x68 - 0x20];
    RocketExplodeVarsMp *p68;
} RocketExplodeMobyMp;
typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad22[0x34 - 0x22];
    f32 f34;
    u8 pad38[0x80 - 0x38];
} RocketBlastWeaponRowMp;

extern void vec_scale(u128_0054C2B0 *, u128_0054C2B0 *, f32);
extern void player_moby_lists_coll_on(s32);
extern void player_moby_lists_coll_off(void);
extern s32 ball_damage(void *, f32, s32, void *, s32);
extern void blast_damage_apply(void *, void *, void *, s32, void *, s32, s32, s32, s32, f32, f32, f32);
extern RocketOwnerPlayerMp *mp_player_objects[2];
__asm__(".extern D_L39_0024CE20, 16");
extern u8 coll_query_moby_list[];

/* Returns the weapon table row of weapon_id, or its upgraded row when the hero has the upgrade. */
static inline RocketBlastWeaponRowMp *TabGet_0054C2B0(void *ratchet, s32 weapon_id) {
    RocketBlastWeaponRowMp *row;
    if (hero_weapon_upgraded_mp(ratchet, weapon_id)) {
        row = &((RocketBlastWeaponRowMp *)mp_weapon_table)[((RocketBlastWeaponRowMp *)((u8 *)mp_weapon_table + (weapon_id << 7)))->b21];
    } else {
        row = (RocketBlastWeaponRowMp *)((u8 *)mp_weapon_table + (weapon_id << 7));
    }
    return row;
}

/* from `ryno_missile_blast` */
/* Explodes a rocket: gathers the mobys within 4 units and applies blast damage, with the splash
   radius from the weapon table. remote_forced non-zero clears bit 0 of the damage flags. */
void rocket_explode_mp(RocketExplodeMobyMp *rocket, u128_0054C2B0 *up, void *hit_moby, s32 remote_forced) {
    u128_0054C2B0 back;
    u128_0054C2B0 centre;
    RocketExplodeVarsMp *pvars = rocket->p68;
    u128_0054C2B0 *pos;
    RocketOwnerPlayerMp *player;
    f32 splash_radius;
    s32 count;
    s32 player_index;
    s32 damage_flags;
    u128_0054C2B0 *cp;

    vec_scale(&back, up, -3.0f);
    splash_radius = TabGet_0054C2B0(pvars->p58, 4)->f34;
    pos = &rocket->pos;
    player_index = pvars->p58->w2544;
    player = mp_player_objects[player_index];
    player_index = -1;
    if (player != 0) {
        player_index = player->w2548;
    }
    player_moby_lists_coll_on(player_index);
    count = ball_damage(pos, 4.0f, 0x10, rocket, 0);
    player_moby_lists_coll_off();
    cp = &centre;
    centre = rocket->pos;
    damage_flags = remote_forced ? 0x1010000 : 0x1010001;
    blast_damage_apply(rocket, cp, coll_query_moby_list, count, hit_moby, damage_flags, 3, 1, -1, splash_radius, (f32)pvars->w54, 1.0f);
}
/* localdecomp:end func_L39_0054C2B0 */
