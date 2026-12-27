#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/globals_weapons.h"
#include "structs/hero_types.h"

/* localdecomp:start func_L39_006365A8 */
extern struct MpWeaponTable mp_weapon_table_us[];
extern void hero_fire_anim_stop_mp(struct MpHero *);
extern s32 hero_weapon_upgraded_mp_us(struct MpHero *, s32);
extern void vec_clamp_length_us(void *, f32);
extern void hero_anim_set_mp(void *, s32, s32, s32, f32);

/* Tries to start a move on a view when its flags allow: if the current slot changed it calls
 * `hero_fire_anim_stop_mp`, else after 5 frames it asks the vtable fn34 and, on success, starts the
 * entry's action and returns 1, else 0. */
s32 hero_stand_fire_anim_start_mp_us(struct MpHero *p) {
    s32 i;
    s32 v;
    struct MpWeaponTable *e;

    if (p->firing != 0 && p->unk_1A05 != 0 && p->wading == 0) {
        i = -1;
        if (p->unk_474 == 2) i = p->item_in_hand;
        if (i != p->unk_244C) {
            hero_fire_anim_stop_mp(p);
        } else if (p->unk_3FC >= 5) {
            if (hero_weapon_upgraded_mp_us(p, i)) {
                e = &mp_weapon_table_us[mp_weapon_table_us[i].mp_weapon_index2];
            } else {
                e = &mp_weapon_table_us[i];
            }
            v = e->unk_0C;
            if (((StandFireHeroVtable *)p->vtable)->fn34(p, 0, 0, 0, 1) != 0) {
                vec_clamp_length_us(&p->momentum, 0.025000002f);
                if (p->ground_speed > 0.025000002f) p->ground_speed = 0.025000002f;
                hero_anim_set_mp(p, v, 0, 0, 11.0f);
                if (p->fire_layers != 0) p->fire_layers_fade = 1;
                p->unk_2448 = v;
                return 1;
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L39_006365A8 */
