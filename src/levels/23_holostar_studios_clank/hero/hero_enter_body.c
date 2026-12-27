#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/pad.h"
#include "structs/hero_types.h"


/* localdecomp:start func_L23_004CF590 */
__asm__(".extern D_001DBD18, 4");
extern struct Hero hero;
extern struct Pad *hero_pad;
extern s32 level_current;
extern s32 clank_texture_state;
extern f32 giant_clank_eye_height_holostar;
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
extern void hero_leave_body(s32);
extern void hero_collision_size_update(s32);
extern void hero_change_state_holostar_clank(s32, s32);

/*
 * Switches control to another body: `body_kind` is the body kind, `moby` the moby to control and
 * `state` the state to start in. It leaves any current body first; does nothing if that kind is
 * already active. Ps2EeAs only uses $gp for this if it knows the size before the use.
 */
void hero_enter_body(s32 body_kind, s32 state, struct Moby *moby) {
    HeroSetCharacterVidcomic *ratchet = &hero;

    if (ratchet->body_kind != body_kind) {
        if (ratchet->body_kind != 0) {
            hero_leave_body(0);
        }
        moby->mode_flags &= 0xFFBE;
        hero_fire_stop();
        ratchet->unk_25E6 = 1;
        hand_slots_update();
        ratchet->body_moby = ratchet->own_moby;
        clear_moby_transform_history(ratchet->unk_1B90);
        clear_moby_transform_history(ratchet->unk_1CE0);
        ratchet->body_moby->ray_coll = -1;
        set_hero_item_moby_flag_bit0(1);
        hero_sounds_stop();
        hero_joint_springs_reset();
        ratchet->body_kind = body_kind;
        ratchet->body_set = moby;
        ratchet->body_moby = moby;
        if (ratchet->body_kind == 2) {
            ratchet->look_eye_height = giant_clank_eye_height_holostar;
        }
        if (ratchet->body_kind == 1) {
            ratchet->look_eye_height = 1.1f;
            if (hero_pad->held & 0x10) {
                front_hud_widget_set(0x23, 0, clank_ring_init, clank_ring_update, clank_ring_draw, 0, 0);
                hud_run_slot_callback(3);
            }
        }
        hero_collision_size_update(1);
        {
            HeroSetCharacterVidcomic *hero_again = &hero;

            hero_again->body_moby->mode_flags |= 6;
            hero_again->anim_rate = 1.0f;
            hero_again->anim_key_rate = 1.0f;
            hero_clear_queued_sequence();
            moby_env_transition_apply(hero_again->body_moby);
            hero_scale_update();
            switch (body_kind) {
            case 1:
                hero_again->health_ratchet = *(u16 *)&hero_again->health;
                hero_again->health = hero_again->health_clank;
                if (hero_again->health_clank >= 5) {
                    hero_again->health = 4;
                }
                hero_again->unk_1A50 = 0;
                hero_again->unk_1A58 = 0;
                if (level_current == 0x17 && clank_texture_state != body_kind) {
                    clank_texture_load(1);
                }
                hero_anim_cut(0x14, 0);
                break;
            case 2:
                hero_again->vehicle_health = 0x5DC;
                break;
            case 3:
                break;
            }
            hero_change_state_holostar_clank(state, 2);
        }
    }
}
/* localdecomp:end func_L23_004CF590 */
