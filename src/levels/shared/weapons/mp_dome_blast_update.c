#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/shared_weapons_records.h"
#include "structs/globals_weapons.h"
#include "structs/weapons_types.h"


/* localdecomp:start func_L39_0051F740 */
#include "vu0.h"
extern MpDomeBlastCameraShake mp_game_cameras[];
extern u8 *mp_player_objects[8] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024CE20, 32");
extern u8 *coll_query_moby_list[];
extern struct MpWeaponTable mp_weapon_table[];
extern s32 entity_slot_is_held(s32, s32);
extern void moby_remove(struct Moby *);
extern s32 AcquireEntitySlot(void *, s32, void *);
extern char *entity_slot_data(s32, s32);
extern void mp_dome_blast_effects(void *, void *);
extern s32 sphere_in_view_mp(void *, s32, f32);
extern void player_moby_lists_coll_on(s32);
extern s32 ball_damage(void *, s32, void *, s32, f32);
extern void player_moby_lists_coll_off(void);
extern u8 *moby_damage_record(void *);
extern void vec_set_length(void *, void *, f32);
extern s32 hero_weapon_upgraded_mp(u8 *, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
extern s32 timer_tick(void *);
extern void draw_callback_add(void *, void *);
extern void mp_dome_blast_draw(char *);

/* Update of the second kind of multiplayer explosion (class 0x1091): as `mp_blast_update`, but
   with half the damage radius and no line-of-sight test, and it draws its shock dome. */
void mp_dome_blast_update(struct Moby *moby)
{
    vu0_v4 center;
    vu0_v4 tmp;
    MpDomeBlastDamage damage;
    u8 local[16];
    struct MpDomeBlastVars *pvars = moby->pvar;
    f32 fade;
    f32 radius;
    f32 time_left;
    s32 count;
    s32 player_id;
    s32 i;
    char *position;
    struct MpHero *player;
    struct MpWeaponTable *weapon;

    if (moby->state != 0 &&
        entity_slot_is_held(moby->oclass, pvars->slot) == 0) {
        moby_remove(moby);
        return;
    }
    switch (moby->state) {
    case 0:
        moby->state = 1;
        pvars->unk_10 = 0.0f;
        pvars->timer = 0x11;
        pvars->unk_18 = 0.80000007f;
        pvars->timer2 = 0x7F;
        pvars->unk_24 = 0x6F;
        pvars->slot = AcquireEntitySlot(moby, 0, local);
        entity_slot_data(moby->oclass, pvars->slot);
        center = moby->position;
        center.z += 1.0f;
        mp_dome_blast_effects(moby, &moby->position);
        if (pvars->owner != 0) {
            tmp = center;
            tmp.w = 2.0f;
            if (sphere_in_view_mp(&tmp, 0, 100.0f) != -1) {
                (mp_game_cameras + ((struct MpDomeBlastOwner *) pvars->owner)->unk_00[9417])->unk_20 = 0.45f;
                (mp_game_cameras + ((struct MpDomeBlastOwner *) pvars->owner)->unk_00[9417])->unk_28 = 0x21;
                (mp_game_cameras + ((struct MpDomeBlastOwner *) pvars->owner)->unk_00[9417])->unk_2C = 0;
            }
        }
    case 1:
        pvars->unk_24 -= 5;
        if (pvars->unk_24 < 0)
            pvars->unk_24 = 0;
        position = &moby->position;
        time_left = (f32)pvars->timer / 17.0f;
        pvars->unk_10 += pvars->unk_18;
        radius = (1.0f - time_left) * 6.0f + 0.001f;
        player_id = ((struct MpDomeBlastOwner *)pvars->owner)->unk_2544;
        player = mp_player_objects[player_id];
        player_id = player != 0 ? player->team : -1;
        player_moby_lists_coll_on(player_id);
        count = ball_damage(position, 0, moby, 0, radius);
        player_moby_lists_coll_off();
        for (i = 0; i < count; i++) {
            struct MpWeaponTable *tab = mp_weapon_table;
            struct MpWeaponTable *def = &mp_weapon_table[5];

            if (moby_damage_record(coll_query_moby_list[i]) == 0 && (((struct Moby *)coll_query_moby_list[i])->mode_flags & 0x4000) == 0)
                continue;
            if ((u8 *)(void *)pvars->owner == 0 || coll_query_moby_list[i] == ((struct MpDomeBlastOwner *)pvars->owner)->unk_2524) {
                if (((struct Moby *)coll_query_moby_list[i])->oclass != 0x1068)
                    continue;
            }
            if (((struct Moby *)coll_query_moby_list[i])->oclass == 0xA5A)
                continue;
            vec_sub_ba(&tmp, coll_query_moby_list[i] + 0x10, &moby->position);
            vec_set_length(&tmp, &tmp, 1.0f);
            vec_set_length(&damage, &damage, 1.0f);
            if (hero_weapon_upgraded_mp(pvars->owner, 5) != 0)
                weapon = &mp_weapon_table[def->mp_weapon_index2];
            else
                weapon = &tab[5];
            damage_info_fill(&damage, moby, 0x1030001, weapon->damage2, &tmp);
            damage.v = tmp;
            damage.unk_20 = 1;
            damage.v.w = 5627.925f;
            damage.unk_18 = 5;
            damage.unk_19 = 3;
            damage.oclass = ((struct Moby *)coll_query_moby_list[i])->oclass;
            damage.damage = pvars->damage_value;
            damage_queue(coll_query_moby_list[i], &damage);
        }
        if (timer_tick(&pvars->timer) != 0) {
            moby->state = 2;
            pvars->timer = 0x21;
        }
        break;
    case 2:
        pvars->unk_10 += pvars->unk_18;
        fade = (f32)pvars->timer / 40.0f;
        if (timer_tick(&pvars->timer) != 0) {
            if (pvars->timer2 != 0) {
                pvars->timer2 -= 1;
            } else {
                pvars->timer2 = 0;
                moby->state = 6;
            }
        } else {
            pvars->timer2 = (s32)(fade * 127.0f);
        }
        break;
    case 6:
        pvars->unk_10 += pvars->unk_18;
        moby_remove(moby);
        return;
    }
    draw_callback_add(mp_dome_blast_draw, moby);
}
/* localdecomp:end func_L39_0051F740 */
