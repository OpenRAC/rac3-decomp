#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_hero.h"
#include "structs/weapon.h"
#include "structs/hero_types.h"


extern struct Hero hero_us;
extern s32 hero_item_in_slot();
extern void moby_anim_layer_free(struct Moby *, s32 *);
extern u8 *moby_anim_layer_new(void *, s32, s32, s32);
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
extern struct HeroFireLayerPoseBuffers hero_fire_layer_pose_buffers_us[];
extern s32 D_L01_001DBD88_004E6A08[2];
extern s32 D_L01_001DBDE0[2];
extern void moby_anim_layer_set(void *, u8 *, s32, s32, s32, s32);
/* localdecomp:start func_L01_004E6A08 */
extern u8 camera_setting_us[];
__asm__(".extern D_L01_001DBD88_004E6A08, 8");
__asm__(".extern D_L01_001DBDE0, 8");

extern void hero_glance_reset(void);
extern s32 rand_int_us();
extern void hero_anim_set(s32, s32, f32);

/*
 * Starts the hero's item-use animation for an item (the slot-0 item when -1): plays the primary
 * animation directly, or sets up one or two animation layers with the held animation and a blend
 * time.
 */
void hero_fire_anim_us(s32 item)
{
    s32 duration, primary, held, blendDuration, i;
    HeroFindRailHeroFireLayer *slot;
    struct WeaponRow *def;

    if (item == -1)
        item = hero_item_in_slot(0);
    if (item == -1 || item == 0)
        return;
    hero_us.unk_2834 = item;
    def = &weapon_table_l01_us[item_weapon_rows_us[item]];
    primary = def->fire_anim;
    held = def->fire_anim_arms;
    if (hero_us.state_type == 12)
        held = def->fire_anim_arms_crouch;
    hero_us.firing = 1;
    { s32 flags = *(s32 *)&def->firing_held; hero_us.firing_held = flags; }
    duration = -1;
    if (*(s32 *)&weapon_table_l01_us[item_weapon_rows_us[item]].hold_type == 0)
        duration = 11;
    else if (primary == 0x31 || item == 0x12 || item == 0x27)
        duration = 2;
    else if (item == 0x2F)
        duration = 5;
    blendDuration = duration;
    if (blendDuration < 0)
        blendDuration = 11;
    hero_glance_reset();
    { s32 t = rand_int_us(90, 120); hero_us.idle_timer = t; }
    if (hero_us.state_type == 0 && hero_us.gun_points_up == 0) {
        if (camera_setting_us[0] != 1 || __builtin_fabsf(hero_us.look_cam_pitch) < DEG_TO_RAD(10.0f)) {
            hero_us.rest_sequence = primary;
            hero_anim_set(primary, 0, (f32)duration);
            return;
        }
    }
    if (held == -1)
        return;
    for (i = 0; i < 2 && (i != 1 || hero_us.hold_type == 2); i++) {
        if (((HeroFireAnimState *)(&hero_us))->slots[i])
            moby_anim_layer_free(hero_us.body_moby, &((HeroFireAnimState *)(&hero_us))->slots[i]);
        slot = (HeroFindRailHeroFireLayer *)moby_anim_layer_new(hero_us.body_moby, D_L01_001DBD88_004E6A08[i], D_L01_001DBDE0[i], 0x3C0);
        ((HeroFireAnimState *)(&hero_us))->slots[i] = (s32)slot;
        if (slot) {
            hero_us.rest_sequence = held;
            hero_us.fire_layers_fade = 0;
            slot->weight = 1.0f;
            slot->first = hero_fire_layer_pose_buffers_us[i].first;
            slot->second = hero_fire_layer_pose_buffers_us[i].second;
            moby_anim_layer_set((void *)hero_us.body_moby, (u8 *)slot, hero_us.rest_sequence, 0, blendDuration, 1);
        }
    }
}
/* localdecomp:end func_L01_004E6A08 */
