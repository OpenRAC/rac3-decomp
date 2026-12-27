#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "structs/weapon.h"
extern struct Hero hero_us;
extern void hero_anim_set(s32, s32, f32);
extern s32 hero_item_in_slot(s32 slot);
extern void func_L01_004FC518_00503310(s32, s32);
extern s32 hero_item_in_slot(s32);

/* localdecomp:start func_L01_00503310 */
/* 0xF0 bytes per row; the handle is the row's one field this function reads. */
extern struct WeaponRow weapon_table_l01_us[];
extern u8 item_weapon_rows_us[];
/* The skid's exit while firing a hold-to-fire gun with the arm not raised: enters idle, caps his
   speed at 0.025 and plays the gun's whole-body firing animation. Returns 1 if it did. If the
   hand item is no longer the one firing, it stops firing and returns 0. */
s32 hero_skid_exit_us(void) {
    extern s32 hero_item_in_slot(s32);
    extern void hero_fire_stop(s32);
    extern void func_L01_004FC518_00503310(s32,s32);
    extern void vec_clamp_length_us(void *,f32);
    extern void hero_anim_set(s32,s32,f32);
    struct Hero *hero=(struct Hero *)(&hero_us);
    s32 item, handle;
    if(!hero->firing) return 0;
    if(!hero->firing_held) return 0;
    if(hero->gun_points_up) return 0;
    item=hero_item_in_slot(0);
    if(item!=hero->unk_2834) {hero_fire_stop(item);return 0;}
    handle=((struct WeaponRow *)weapon_table_l01_us)[item_weapon_rows_us[item]].fire_anim;
    /* The file declares this void; retail tests its result, so call it through a
       returning pointer the way func_L01_00506E30 does. */
    if(((s32 (*)(s32,s32))func_L01_004FC518_00503310)(0,0)) {
        vec_clamp_length_us(&hero->momentum.x,0.0250000022f);
        if(0.0250000022f<hero->speed) hero->speed=0.0250000022f;
        hero_anim_set(handle,0,11.0f);
        if(hero->fire_layers) hero->fire_layers_fade=1;
        hero->rest_sequence=handle;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_00503310 */
