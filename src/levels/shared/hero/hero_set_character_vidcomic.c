#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/hero_types.h"


/* localdecomp:start func_L30_004BB3E0 */
__asm__(".extern D_L30_001DBBD8, 4");
extern struct Hero hero;
extern struct Pad *hero_pad;
extern s32 level_current;
extern s32 clank_texture_state;
extern f32 giant_clank_eye_height;
extern void clank_ring_init();
extern void clank_ring_update();
extern void clank_ring_draw();
extern void front_hud_widget_set(s32, s32, void *, void *, void *, s32, s32);
extern void hud_run_slot_callback(s32);
extern void clank_texture_load(s32);
extern void clear_moby_transform_history(void *);
extern void moby_env_transition_apply(void *);
extern void hero_joint_springs_reset(void);
extern void hero_sounds_stop(void);
extern void hero_scale_update(void);
extern void hero_fire_stop(void);
extern void hand_slots_update(void);
extern void hero_anim_cut(s32, s32);
extern void hero_clear_queued_sequence(void);
extern void set_hero_item_moby_flag_bit0(s32);
extern void hero_restore_character(s32);
extern void hero_l30_collision_size_update(s32);
extern void hero_change_state_vidcomic(s32, s32);

/*
 * Changes the hero's body to the given kind and moby if it differs: stops firing and sounds, sets
 * up health and per-body values (Clank, or the vid-comic form with its movement limits), then
 * enters the given state. Ps2EeAs only uses $gp for this if it knows the size before the use.
 */
void hero_set_character_vidcomic(s32 body_kind, s32 state, struct Moby *body_moby) {
    HeroSetCharacterVidcomic *hero_data = &hero;

    if (hero_data->body_kind != body_kind) {
        if (hero_data->body_kind != 0) {
            hero_restore_character(0);
        }
        body_moby->mode_flags &= 0xFFBE;
        hero_fire_stop();
        hero_data->unk_25E6 = 1;
        hand_slots_update();
        hero_data->body_moby = hero_data->own_moby;
        clear_moby_transform_history(hero_data->unk_1B90);
        clear_moby_transform_history(hero_data->unk_1CE0);
        hero_data->body_moby->ray_coll = -1;
        set_hero_item_moby_flag_bit0(1);
        hero_sounds_stop();
        hero_joint_springs_reset();
        hero_data->body_kind = body_kind;
        hero_data->body_set = body_moby;
        hero_data->body_moby = body_moby;
        if (hero_data->body_kind == 2) {
            hero_data->look_eye_height = giant_clank_eye_height;
        }
        if (hero_data->body_kind == 1) {
            hero_data->look_eye_height = 1.1f;
            if (hero_pad->held & 0x10) {
                front_hud_widget_set(0x23, 0, clank_ring_init, clank_ring_update, clank_ring_draw, 0, 0);
                hud_run_slot_callback(3);
            }
        }
        hero_l30_collision_size_update(1);
        {
            HeroSetCharacterVidcomic *hero_data2 = &hero;

            hero_data2->body_moby->mode_flags |= 6;
            hero_data2->anim_rate = 1.0f;
            hero_data2->anim_key_rate = 1.0f;
            hero_clear_queued_sequence();
            moby_env_transition_apply(hero_data2->body_moby);
            hero_scale_update();
            switch (body_kind) {
            case 1:
                hero_data2->health_ratchet = *(u16 *)&hero_data2->health;
                hero_data2->health = hero_data2->health_clank;
                if (hero_data2->health_clank >= 5) {
                    hero_data2->health = 4;
                }
                hero_data2->unk_1A50 = 0;
                hero_data2->unk_1A58 = 0;
                if (level_current == 0x17 && clank_texture_state != body_kind) {
                    clank_texture_load(1);
                }
                hero_anim_cut(0x14, 0);
                break;
            case 3:
                break;
            case 5:
                hero_data2->unk_98 = 0;
                hero_data2->pos_y = hero_data2->unk_84;
                hero_data2->unk_1AF4 = hero_data2->unk_1AF0 = hero_data2->unk_1AEC = 14.5f;
                hero_data2->unk_1AE4 = hero_data2->unk_1AE0 = 1.0f;
                hero_data2->unk_1AE8 = 3.0f;
                hero_data2->vidcomic_last_shot_frame = -1;
                hero_data2->vidcomic_weapon = 1;
                hero_data2->vidcomic_ammo = 0;
                break;
            }
            hero_change_state_vidcomic(state, 2);
        }
    }
}
/* localdecomp:end func_L30_004BB3E0 */
