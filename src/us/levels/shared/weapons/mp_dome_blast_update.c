#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/shared_weapons_records.h"
#include "structs/globals_weapons.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L39_0051F2D8 */
#include "vu0.h"
extern MpDomeBlastCameraShake mp_game_cameras_us[];
extern u8 *mp_player_objects_us[8] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024CF20, 32");
extern u8 *coll_query_moby_list_us[];
extern struct MpWeaponTable mp_weapon_table_us[];
extern s32 entity_slot_is_held(s32, s32);
extern void moby_remove_us(struct Moby *);
extern s32 AcquireEntitySlot(void *, s32, void *);
extern char *entity_slot_data(s32, s32);
extern void mp_dome_blast_effects_us(void *, void *);
extern s32 sphere_in_view_mp(void *, s32, f32);
extern void player_moby_lists_coll_on(s32);
extern s32 ball_damage_us(void *, s32, void *, s32, f32);
extern void player_moby_lists_coll_off(void);
extern u8 *moby_damage_record_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern s32 hero_weapon_upgraded_mp_us(u8 *, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
extern s32 timer_tick_us(void *);
extern void draw_callback_add(void *, void *);
extern void mp_dome_blast_draw(char *);

/* Update of the second kind of multiplayer explosion (class 0x1091): as `mp_blast_update`, but
   with half the damage radius and no line-of-sight test, and it draws its shock dome. */
void mp_dome_blast_update_us(struct Moby *obj)
{
    vu0_v4 pos;
    vu0_v4 t;
    MpDomeBlastDamage dmg;
    u8 local[16];
    struct MpDomeBlastVars *data = obj->pvar;
    f32 f;
    f32 k;
    f32 g;
    s32 n;
    s32 id;
    s32 i;
    char *at;
    struct MpHero *p;
    struct MpWeaponTable *e;

    if (obj->state != 0 &&
        entity_slot_is_held(obj->oclass, data->slot) == 0) {
        moby_remove_us(obj);
        return;
    }
    switch (obj->state) {
    case 0:
        obj->state = 1;
        data->unk_10 = 0.0f;
        data->timer = 0x14;
        data->unk_18 = 0.6666667f;
        data->timer2 = 0x7F;
        data->unk_24 = 0x6F;
        data->slot = AcquireEntitySlot(obj, 0, local);
        entity_slot_data(obj->oclass, data->slot);
        pos = obj->position;
        pos.z += 1.0f;
        mp_dome_blast_effects_us(obj, &obj->position);
        if (data->owner != 0) {
            t = pos;
            t.w = 2.0f;
            if (sphere_in_view_mp(&t, 0, 100.0f) != -1) {
                (mp_game_cameras_us + ((struct MpDomeBlastOwner *) data->owner)->unk_00[9417])->unk_20 = 0.45f;
                (mp_game_cameras_us + ((struct MpDomeBlastOwner *) data->owner)->unk_00[9417])->unk_28 = 0x28;
                (mp_game_cameras_us + ((struct MpDomeBlastOwner *) data->owner)->unk_00[9417])->unk_2C = 0;
            }
        }
    case 1:
        data->unk_24 -= 5;
        if (data->unk_24 < 0)
            data->unk_24 = 0;
        at = &obj->position;
        g = (f32)data->timer / 20.0f;
        data->unk_10 += data->unk_18;
        k = (1.0f - g) * 6.0f + 0.001f;
        id = ((struct MpDomeBlastOwner *)data->owner)->unk_2544;
        p = mp_player_objects_us[id];
        id = p != 0 ? p->team : -1;
        player_moby_lists_coll_on(id);
        n = ball_damage_us(at, 0, obj, 0, k);
        player_moby_lists_coll_off();
        for (i = 0; i < n; i++) {
            struct MpWeaponTable *tab = mp_weapon_table_us;
            struct MpWeaponTable *def = &mp_weapon_table_us[5];

            if (moby_damage_record_us(coll_query_moby_list_us[i]) == 0 && (((struct Moby *)coll_query_moby_list_us[i])->mode_flags & 0x4000) == 0)
                continue;
            if ((u8 *)(void *)data->owner == 0 || coll_query_moby_list_us[i] == ((struct MpDomeBlastOwner *)data->owner)->unk_2524) {
                if (((struct Moby *)coll_query_moby_list_us[i])->oclass != 0x1068)
                    continue;
            }
            if (((struct Moby *)coll_query_moby_list_us[i])->oclass == 0xA5A)
                continue;
            vec_sub_ba(&t, coll_query_moby_list_us[i] + 0x10, &obj->position);
            vec_set_length_us(&t, &t, 1.0f);
            vec_set_length_us(&dmg, &dmg, 1.0f);
            if (hero_weapon_upgraded_mp_us(data->owner, 5) != 0)
                e = &mp_weapon_table_us[def->mp_weapon_index2];
            else
                e = &tab[5];
            damage_info_fill(&dmg, obj, 0x1030001, e->damage2, &t);
            dmg.v = t;
            dmg.unk_20 = 1;
            dmg.v.w = 5627.925f;
            dmg.unk_18 = 5;
            dmg.unk_19 = 3;
            dmg.oclass = ((struct Moby *)coll_query_moby_list_us[i])->oclass;
            dmg.damage = data->damage_value;
            damage_queue(coll_query_moby_list_us[i], &dmg);
        }
        if (timer_tick_us(&data->timer) != 0) {
            obj->state = 2;
            data->timer = 0x28;
        }
        break;
    case 2:
        data->unk_10 += data->unk_18;
        f = (f32)data->timer / 40.0f;
        if (timer_tick_us(&data->timer) != 0) {
            if (data->timer2 != 0) {
                data->timer2 -= 1;
            } else {
                data->timer2 = 0;
                obj->state = 6;
            }
        } else {
            data->timer2 = (s32)(f * 127.0f);
        }
        break;
    case 6:
        data->unk_10 += data->unk_18;
        moby_remove_us(obj);
        return;
    }
    draw_callback_add(mp_dome_blast_draw, obj);
}
/* localdecomp:end func_L39_0051F2D8 */
