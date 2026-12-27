#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/globals_weapons.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L39_0051E370 */
#include "vu0.h"


extern s32 entity_slot_is_held(s32, s32);
extern void moby_remove(void *);
extern s32 AcquireEntitySlot(void *, s32, void *);
extern char *entity_slot_data(s32, s32);
extern void mp_blast_effects(void *, void *);
extern s32 sphere_in_view_mp(void *, s32, f32);
extern void vec_set_length(void *, void *, f32);
extern void player_moby_lists_coll_on(s32);
extern s32 ball_damage(s32, s32, f32, s32, s32);
extern void player_moby_lists_coll_off(void);
extern u8 *moby_damage_record(void *);
extern s32 moby_damageable(char *);
extern s32 coll_line(void *, void *, s32, void *, s32);
extern s32 hero_weapon_upgraded_mp(u8 *, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
extern s32 timer_tick(void *);
extern void draw_callback_add(void *, void *);
extern void mp_blast_draw(void);

extern MpBlastCameraShake mp_game_cameras[];
extern struct MpHero *mp_player_objects[8] __attribute__((section(".sdata")));
extern struct MpWeaponTable mp_weapon_table[];
extern struct Moby *coll_query_moby_list[];
extern f32 D_L39_0024A894;
__asm__(".extern D_L39_0024A894, 4");
extern f32 D_L39_0024A890;
__asm__(".extern D_L39_0024A890, 4");

/* Update of a multiplayer explosion (class 0x108F, probably). On the first tick it spawns the
   debris effects and shakes the owner's camera if in view; for the next 17 ticks it damages
   every moby inside a growing ball that the blast can reach; then it fades and removes itself. */
void mp_blast_update(struct Moby *moby) {
    MpBlastUpdateMpBlastVars *pvars = moby->pvar;
    vu0_v4 pos;
    vu0_v4 center;
    vu0_v4 push;
    vu0_v4 ray_start;
    vu0_v4 ray_end;
    MpBlastDamage damage;
    u8 tmp[0x10];
    f32 fade;
    f32 radius;

    if (moby->state != 0 && entity_slot_is_held(moby->oclass, pvars->slot) == 0) {
        moby_remove(moby);
        return;
    }

    switch (moby->state) {
    case 0:
        moby->state = 1;
        pvars->timer2 = 0x11;
        pvars->unk_10 = 0.0f;
        pvars->unk_18 = 0.80000007f;
        pvars->timer = 0x7F;
        pvars->unk_24 = 0x6F;
        pvars->slot = AcquireEntitySlot(moby, 0, tmp);
        entity_slot_data(moby->oclass, pvars->slot);
        pos = moby->position;
        pos.z += 1.0f;
        mp_blast_effects(moby, &moby->position);
        if (pvars->unk_30 != 0) {
            center = pos;
            center.w = 2.0f;
            if (sphere_in_view_mp(&center, 0, 100.0f) != -1) {
                (mp_game_cameras + pvars->unk_30->pad0[0x24C9])->unk_20 = 0.45f;
                (mp_game_cameras + pvars->unk_30->pad0[0x24C9])->unk_28 = 0x21;
                (mp_game_cameras + pvars->unk_30->pad0[0x24C9])->unk_2C = 0;
            }
        }
    case 1: {
        s32 count;
        s32 i;
        struct MpHero *player;
        s32 player_id;
        struct MpWeaponTable *weapon;
        struct MpWeaponTable *tab;
        struct MpWeaponTable *q;

        pvars->unk_24 -= 5;
        if (pvars->unk_24 < 0) {
            pvars->unk_24 = 0;
        }
        pvars->unk_10 += pvars->unk_18;
        vec_set_length(&center, &pvars->unk_40, (1.0f - (f32)pvars->timer2 / 17.0f) * 10.0f);
        vec_add_ab(&center, &center, &moby->position);
        radius = (1.0f - (f32)pvars->timer2 / 17.0f) * 12.0f + 0.001f;
        player_id = pvars->unk_30->unk_2544;
        if (mp_player_objects[player_id] != 0) {
            player_id = mp_player_objects[player_id]->team;
        } else {
            player_id = -1;
        }
        player_moby_lists_coll_on(player_id);
        count = ball_damage((s32)&center, 0, radius, (s32)moby, 0);
        player_moby_lists_coll_off();
        {
            for (i = 0; i < count; i++) {
                struct Moby *target;
                tab = mp_weapon_table;
                q = &tab[5];
                if (moby_damage_record(coll_query_moby_list[i]) == 0 && !((coll_query_moby_list[i])->mode_flags & 0x4000)) {
                    goto next;
                }
                if (((pvars->unk_30 == 0 || coll_query_moby_list[i] == pvars->unk_30->unk_2524) && (coll_query_moby_list[i])->oclass != 0x1068) || (coll_query_moby_list[i])->oclass == 0xA5A) {
                    goto next;
                }
                vec_set_length(&push, &pvars->unk_40, -1.0f);
                vec_add_ba(&ray_start, &push, &moby->position);
                vec_add_ab(&ray_end, &push, &coll_query_moby_list[i]->position);
                if (coll_query_moby_list[i]->oclass == 0x1C57 || coll_query_moby_list[i]->oclass == 0x1A63) {
                    vec_add_ab(&ray_end, &ray_end, &push);
                }
                if (moby_damageable((char *)coll_query_moby_list[i]) == 0 && coll_line(&ray_start, &ray_end, 2, coll_query_moby_list[i], 0) != 0) {
                    goto next;
                }
                target = coll_query_moby_list[i];
                if (target->oclass != 0x1E41 && fabs_asm(moby->position.z - target->position.z) > 4.0f) {
                    goto next;
                }
                vec_sub_ab(&push, &target->position, &moby->position);
                vec_set_length(&push, &push, 1.0f);
                vec_set_length(&damage, &damage, 1.0f);
                if (hero_weapon_upgraded_mp((u8 *)pvars->unk_30, 5) != 0) {
                    weapon = &mp_weapon_table[q->mp_weapon_index2];
                } else {
                    weapon = &tab[5];
                }
                damage_info_fill(&damage, moby, 0x1030001, weapon->damage2, &push);
                damage.v = push;
                damage.unk_20 = 1;
                damage.v.w = 5627.9248f;
                damage.unk_18 = 5;
                damage.unk_19 = 3;
                damage.oclass = (coll_query_moby_list[i])->oclass;
                damage.unk_28 = pvars->unk_2C;
                damage_queue(coll_query_moby_list[i], &damage);
            next:;
            }
        }
        if (timer_tick(&pvars->timer2) != 0) {
            moby->state = 2;
            pvars->timer2 = 0x21;
        }
        break;
    }
    case 2:
        pvars->unk_10 += pvars->unk_18;
        fade = (f32)pvars->timer2 / 40.0f;
        if (timer_tick(&pvars->timer2) != 0) {
            if (pvars->timer != 0) {
                pvars->timer--;
            } else {
                pvars->timer = 0;
                moby->state = 6;
            }
        } else {
            pvars->timer = fade * 127.0f;
        }
        break;
    case 6:
        pvars->unk_10 += pvars->unk_18;
        moby_remove(moby);
        return;
    }

    D_L39_0024A894 -= 0.04f;
    if (D_L39_0024A890 < -8.0f) {
        D_L39_0024A890 += 8.0f;
    }
    if (D_L39_0024A894 < -8.0f) {
        D_L39_0024A894 += 8.0f;
    }
    draw_callback_add(mp_blast_draw, moby);
}
/* localdecomp:end func_L39_0051E370 */
