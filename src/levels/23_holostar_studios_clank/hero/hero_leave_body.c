#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_23.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/moby.h"


/* localdecomp:start func_L23_004CF810 */
extern struct Hero hero;
extern u8 hero_keyframe_from[];
extern u8 hero_keyframe_to[];
extern s32 game_mode_current;
__asm__(".extern D_L23_001D6694, 16");
extern void moby_remove(s32);
extern void moby_anim_layer_free(s32, void *);
extern void set_animation_parameter_copy(s32, s32);
extern void hero_joint_springs_reset(void);
extern void quick_select_ring_init(void);
extern void quick_select_ring_update(void);
extern void quick_select_ring_draw(void);
extern s32 front_hud_widget_set(s32, s32, void *, void *, void *, s32, s32);
extern void hud_run_slot_callback(s32);
extern void hero_sounds_stop(void);
extern void hero_clear_queued_sequence(void);
extern s32 moby_anim_frame(u8 *, s32, s32, void *);
extern void hero_change_state_holostar_clank(s32, s32);

/* Returns control to the hero's own body: removes the extra mobys of the body being left,
   restores the saved item, moves the hero moby to the hero position and normally restarts its
   state. */
void hero_leave_body(void) {
    struct Hero *ratchet = &hero;
    struct Hero *hero2;
    struct Hero *hero3;
    struct Moby *own_moby; u8 *hero_pos;
    s32 mode;

    if (ratchet->body_kind == 1) {
        ratchet->health_clank = ratchet->health;
        ratchet->health = ratchet->health_ratchet;
        if (ratchet->unk_1A20 != 0) {
            moby_remove(ratchet->unk_1A20);
            ratchet->unk_1A20 = 0;
        }
        if (ratchet->unk_1A24 != 0) {
            moby_remove(ratchet->unk_1A24);
            ratchet->unk_1A24 = 0;
        }
        if (ratchet->charge_shot_moby != 0) {
            moby_remove(ratchet->charge_shot_moby);
            ratchet->charge_shot_moby = 0;
        }
        if (ratchet->unk_1A58 != 0) {
            moby_remove(ratchet->unk_1A58);
            ratchet->unk_1A58 = 0;
        }
        if (ratchet->unk_1A10 != 0) {
            moby_anim_layer_free((s32)ratchet->body_moby, &ratchet->hand_history[12][3]);
        }
    }
    hero2 = &hero;
    if (hero2->body_kind == 2) {
        if (hero2->unk_1A88 != -1) {
            set_animation_parameter_copy(hero2->unk_1A88, 0);
            hero2->unk_1A88 = -1;
        }
    }
    hero_joint_springs_reset();
    hero3 = &hero;
    hero3->body_kind = 0;
    front_hud_widget_set(0x23, 0, quick_select_ring_init, quick_select_ring_update, quick_select_ring_draw, 0, 0);
    hud_run_slot_callback(3);
    if (hero3->body_set != 0)
        hero3->body_set->mode_flags &= 0xFFF9;
    hero3->body_set = 0;
    if (hero3->guise_moby != 0) {
        moby_remove((s32)hero3->guise_moby);
        hero3->guise_moby = 0;
    }
    hero_sounds_stop();
    own_moby = hero3->own_moby;
    hero_pos = &hero3->pos;
    hero3->body_moby = own_moby;
    *(vu0_q *)&own_moby->position = *(vu0_q *)hero_pos;
    hero3->body_moby->ray_coll = 0;
    hero3->anim_key_rate = 1.0f;
    hero_clear_queued_sequence();
    if (hero3->body_moby->prev_seq != 0xFF)
        *(s32 *)&hero3->body_moby->prev_keyframe = moby_anim_frame((u8 *)hero3->body_moby, hero3->body_moby->prev_seq, hero3->body_moby->prev_key, hero_keyframe_from);
    *(s32 *)&hero3->body_moby->cur_keyframe = moby_anim_frame((u8 *)hero3->body_moby, hero3->body_moby->cur_seq, hero3->body_moby->cur_key, hero_keyframe_to);
    if (hero3->state != 0x65 || ((mode = game_mode_current) != 2 && mode != 6))
        hero_change_state_holostar_clank(0, 1);
}
/* localdecomp:end func_L23_004CF810 */
