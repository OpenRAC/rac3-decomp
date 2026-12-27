#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_hero_records.h"
#include "vu0.h"
#include "structs/globals_hero.h"
#include "structs/weapon.h"
#include "structs/hero_types.h"


extern struct Hero hero_us;
extern s32 hero_item_in_slot();
extern struct HeroFireLayersLayer *moby_anim_layer_new(void *, s32, s32, s32);
/* localdecomp:start func_L01_004E6868 */
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern struct HeroFireLayerPoseBuffers hero_fire_layer_pose_buffers_us[];
__asm__(".extern D_L01_001DBD88_004E6868, 8");
__asm__(".extern D_L01_001DBDE0, 8");
extern s32 D_L01_001DBD88_004E6868[2];
extern s32 D_L01_001DBDE0[2];
extern void moby_anim_layer_set(void *, struct HeroFireLayersLayer *, s32, s32, s32, s32);

/*
 * Re-creates the hero's fire animation layers for the held weapon: when enabled and not blocked,
 * makes up to two layers with moby_anim_layer_new, sets their tables and applies
 * moby_anim_layer_set with the weapon's held animation.
 */
void hero_fire_layers_resume_us(s32 prev_state, s32 state) {
    s32 id, i;

    if (hero_us.body_kind || !hero_us.firing ||
        !hero_us.firing_held || prev_state || !state)
        return;

    id = ((struct WeaponRow *)((u8 *)weapon_table_l01_us + item_weapon_rows_us[hero_item_in_slot(0)] * 0xF0))->fire_anim_arms;
    if (id == -1)
        return;

    for (i = 0; i < 2; i++) {
        struct HeroFireLayersLayer *object;

        if (((HeroFireResumeState *)(&hero_us))->objects[i])
            continue;
        if (i == 1 && hero_us.hold_type != 2)
            break;

        object = moby_anim_layer_new(hero_us.body_moby, D_L01_001DBD88_004E6868[i], D_L01_001DBDE0[i], 0x3C0);
        ((HeroFireResumeState *)(&hero_us))->objects[i] = object;
        if (object) {
            hero_us.fire_layers_fade = 0;
            object->unk_08 = 0;
            object->unk_38 = hero_fire_layer_pose_buffers_us[i].first;
            object->unk_3C = hero_fire_layer_pose_buffers_us[i].second;
            moby_anim_layer_set(hero_us.body_moby, object, id, 0, 15, 1);
            object->unk_28 = 1.0f;
        }
    }
}
/* localdecomp:end func_L01_004E6868 */
