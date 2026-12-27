#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/hero_types.h"
#include "structs/enemy.h"


extern struct Hero hero_us;
extern s32 hero_item_in_slot();
extern f32 approach_float_us(f32 *, f32, f32);
extern void moby_anim_layer_free(struct Moby *, s32 *);
extern void moby_anim_layer_update(u8 *, u8 *);
/* localdecomp:start func_L01_004E5F78 */
__asm__(".extern D_L01_001DBDE8, 4");
extern s32 D_L01_001DBDE8;
extern u8 hero_extra_layer_pose_buffers_us[];
extern struct DamageRecord *moby_damage_record_us(void *);
extern s32 hero_hurt_layer_sequence(s32);
extern s32 hero_low_health(void);
extern u8 *moby_anim_layer_new(void *, s32, s32, s32);
extern void moby_anim_layer_blend_from_pose(u8 *, u8 *, s32, s32, s32, s32);

/* Per-frame hero overlay: picks an overlay animation id and opacity from the held item, hero state
 * and low-health test, then creates, fades in or out, and updates the overlay with the
 * moby_anim_layer functions. */
void hero_extra_layer_update_us(void)
{
    s32 enabled = 0;
    s32 id = 0;
    s32 mode;
    f32 opacity = 1.0f;
    struct DamageRecord *data;
    u8 *overlay;

    if (hero_us.look_at_list) {
        data = moby_damage_record_us(hero_us.look_at_list);
        if (data) {
            enabled = 1;
            id = 0x60;
            if (data->look_animation) {
                id = hero_hurt_layer_sequence(data->look_animation);
                if (hero_us.state_type == 1) {
                    opacity = 0.7f;
                }
            }
        }
    }
    if (hero_us.unk_1FC) {
        enabled = 1;
        id = hero_hurt_layer_sequence(hero_us.unk_287C);
    }
    if (hero_low_health()) {
        s32 anim = hero_us.body_moby->cur_seq;
        enabled = 1;
        if (anim == 0x4A || anim == 0x66 || anim == 0x4E) {
            if (!hero_us.anim_changing) {
                enabled = 0;
            }
        }
        opacity = 0.8f;
        id = 0x62;
    }
    mode = hero_item_in_slot(0);
    if (mode == 0x2F || mode == 0x10 || mode == 0x11 || mode == 0x47 || mode == 0x77) {
        if (hero_us.firing) {
            enabled = 1;
            opacity = 0.8f;
            id = 0x5D;
        }
    }
    if (enabled) {
        if (!hero_us.unk_E80) {
            hero_us.unk_E80 = moby_anim_layer_new(hero_us.body_moby, 0x18, D_L01_001DBDE8, 0x840);
            *(s32 *)&hero_us.unk_E80->bsphere.z = 0;
        }
    } else {
        if (!hero_us.unk_E80) {
            return;
        }
        if (approach_float_us((f32 *)&hero_us.unk_E80->bsphere.z, 0.0f, 0.0500000007f) == 0.0f) {
            moby_anim_layer_free(hero_us.body_moby, (s32 *)&hero_us.unk_E80);
        }
    }
    overlay = hero_us.unk_E80;
    if (!overlay) {
        return;
    }
    if (!enabled) {
        return;
    }
    approach_float_us((f32 *)(overlay + 8), opacity, 0.0500000007f);
    *(u8 **)&hero_us.unk_E80->light = hero_extra_layer_pose_buffers_us;
    *(u8 **)hero_us.unk_E80->colour = hero_extra_layer_pose_buffers_us + 0x600;
    if (hero_us.unk_E80->opacity != id) {
        moby_anim_layer_blend_from_pose(hero_us.body_moby, hero_us.unk_E80, id, 0, 12, 1);
    }
    moby_anim_layer_update(hero_us.body_moby, hero_us.unk_E80);
}
/* localdecomp:end func_L01_004E5F78 */
