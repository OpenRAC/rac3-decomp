#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/globals_weapons.h"
#include "structs/weapons_types.h"

/* localdecomp:start func_L39_0051DF48 */
#include "vu0.h"


extern s32 entity_slot_is_held(s32, s32);
extern void moby_remove_us(void *);
extern s32 AcquireEntitySlot(void *, s32, void *);
extern char *entity_slot_data(s32, s32);
extern void mp_blast_effects_us(void *, void *);
extern s32 sphere_in_view_mp(void *, s32, f32);
extern void vec_set_length_us(void *, void *, f32);
extern void player_moby_lists_coll_on(s32);
extern s32 ball_damage_us(s32, s32, f32, s32, s32);
extern void player_moby_lists_coll_off(void);
extern u8 *moby_damage_record_us(void *);
extern s32 moby_damageable(char *);
extern s32 coll_line_us(void *, void *, s32, void *, s32);
extern s32 hero_weapon_upgraded_mp_us(u8 *, s32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
extern s32 timer_tick_us(void *);
extern void draw_callback_add(void *, void *);
extern void mp_blast_draw(void);

extern MpBlastCameraShake mp_game_cameras_us[];
extern struct MpHero *mp_player_objects_us[8] __attribute__((section(".sdata")));
extern struct MpWeaponTable mp_weapon_table_us[];
extern struct Moby *coll_query_moby_list_us[];
extern f32 D_L39_0024A9A4;
__asm__(".extern D_L39_0024A9A4, 4");
extern f32 mp_twin_gun_muzzle_offset_0;
__asm__(".extern D_L39_0024A9A0, 4");

/* Update of a multiplayer explosion (class 0x108F, probably). On the first tick it spawns the
   debris effects and shakes the owner's camera if in view; for the next 20 ticks it damages every
   moby inside a growing ball that the blast can reach; then it fades and removes itself. */
void mp_blast_update_us(struct Moby *m) {
    MpBlastUpdateMpBlastVars *v = m->pvar;
    vu0_v4 pos;
    vu0_v4 sphere;
    vu0_v4 dir;
    vu0_v4 from;
    vu0_v4 to;
    MpBlastDamage hit;
    u8 tmp[0x10];
    f32 f;
    f32 t;

    if (m->state != 0 && entity_slot_is_held(m->oclass, v->slot) == 0) {
        moby_remove_us(m);
        return;
    }

    switch (m->state) {
    case 0:
        m->state = 1;
        v->unk_14 = 0x14;
        v->unk_10 = 0.0f;
        v->unk_18 = 0.6666667f;
        v->timer = 0x7F;
        v->unk_24 = 0x6F;
        v->slot = AcquireEntitySlot(m, 0, tmp);
        entity_slot_data(m->oclass, v->slot);
        pos = m->position;
        pos.z += 1.0f;
        mp_blast_effects_us(m, &m->position);
        if (v->unk_30 != 0) {
            sphere = pos;
            sphere.w = 2.0f;
            if (sphere_in_view_mp(&sphere, 0, 100.0f) != -1) {
                (mp_game_cameras_us + v->unk_30->pad0[0x24C9])->unk_20 = 0.45f;
                (mp_game_cameras_us + v->unk_30->pad0[0x24C9])->unk_28 = 0x28;
                (mp_game_cameras_us + v->unk_30->pad0[0x24C9])->unk_2C = 0;
            }
        }
    case 1: {
        s32 n;
        s32 i;
        struct MpHero *pl;
        s32 arg;
        struct MpWeaponTable *e;
        struct MpWeaponTable *tab;
        struct MpWeaponTable *q;

        v->unk_24 -= 5;
        if (v->unk_24 < 0) {
            v->unk_24 = 0;
        }
        v->unk_10 += v->unk_18;
        vec_set_length_us(&sphere, &v->unk_40, (1.0f - (f32)v->unk_14 / 20.0f) * 10.0f);
        vec_add_ab(&sphere, &sphere, &m->position);
        t = (1.0f - (f32)v->unk_14 / 20.0f) * 12.0f + 0.001f;
        arg = v->unk_30->unk_2544;
        if (mp_player_objects_us[arg] != 0) {
            arg = mp_player_objects_us[arg]->team;
        } else {
            arg = -1;
        }
        player_moby_lists_coll_on(arg);
        n = ball_damage_us((s32)&sphere, 0, t, (s32)m, 0);
        player_moby_lists_coll_off();
        {
            for (i = 0; i < n; i++) {
                struct Moby *o;
                tab = mp_weapon_table_us;
                q = &tab[5];
                if (moby_damage_record_us(coll_query_moby_list_us[i]) == 0 && !((coll_query_moby_list_us[i])->mode_flags & 0x4000)) {
                    goto next;
                }
                if (((v->unk_30 == 0 || coll_query_moby_list_us[i] == v->unk_30->unk_2524) && (coll_query_moby_list_us[i])->oclass != 0x1068) || (coll_query_moby_list_us[i])->oclass == 0xA5A) {
                    goto next;
                }
                vec_set_length_us(&dir, &v->unk_40, -1.0f);
                vec_add_ba(&from, &dir, &m->position);
                vec_add_ab(&to, &dir, &coll_query_moby_list_us[i]->position);
                if (coll_query_moby_list_us[i]->oclass == 0x1C57 || coll_query_moby_list_us[i]->oclass == 0x1A63) {
                    vec_add_ab(&to, &to, &dir);
                }
                if (moby_damageable((char *)coll_query_moby_list_us[i]) == 0 && coll_line_us(&from, &to, 2, coll_query_moby_list_us[i], 0) != 0) {
                    goto next;
                }
                o = coll_query_moby_list_us[i];
                if (o->oclass != 0x1E41 && fabs_asm(m->position.z - o->position.z) > 4.0f) {
                    goto next;
                }
                vec_sub_ab(&dir, &o->position, &m->position);
                vec_set_length_us(&dir, &dir, 1.0f);
                vec_set_length_us(&hit, &hit, 1.0f);
                if (hero_weapon_upgraded_mp_us((u8 *)v->unk_30, 5) != 0) {
                    e = &mp_weapon_table_us[q->mp_weapon_index2];
                } else {
                    e = &tab[5];
                }
                damage_info_fill(&hit, m, 0x1030001, e->damage2, &dir);
                hit.v = dir;
                hit.unk_20 = 1;
                hit.v.w = 5627.9248f;
                hit.unk_18 = 5;
                hit.unk_19 = 3;
                hit.oclass = (coll_query_moby_list_us[i])->oclass;
                hit.unk_28 = v->unk_2C;
                damage_queue(coll_query_moby_list_us[i], &hit);
            next:;
            }
        }
        if (timer_tick_us(&v->unk_14) != 0) {
            m->state = 2;
            v->unk_14 = 0x28;
        }
        break;
    }
    case 2:
        v->unk_10 += v->unk_18;
        f = (f32)v->unk_14 / 40.0f;
        if (timer_tick_us(&v->unk_14) != 0) {
            if (v->timer != 0) {
                v->timer--;
            } else {
                v->timer = 0;
                m->state = 6;
            }
        } else {
            v->timer = f * 127.0f;
        }
        break;
    case 6:
        v->unk_10 += v->unk_18;
        moby_remove_us(m);
        return;
    }

    D_L39_0024A9A4 -= 0.04f;
    if (mp_twin_gun_muzzle_offset_0 < -8.0f) {
        mp_twin_gun_muzzle_offset_0 += 8.0f;
    }
    if (D_L39_0024A9A4 < -8.0f) {
        D_L39_0024A9A4 += 8.0f;
    }
    draw_callback_add(mp_blast_draw, m);
}
/* localdecomp:end func_L39_0051DF48 */
