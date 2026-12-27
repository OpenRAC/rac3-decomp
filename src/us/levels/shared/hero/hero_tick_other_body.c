#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
extern struct Hero hero_us;
#include "vu0.h"
#include "vu0.h"
extern f32 big_clank_scale_us __attribute__((section(".sdata")));
#include "vu0.h"
#include "structs/hero.h"

/* localdecomp:start func_L01_004DD690 */
extern f32 D_L01_002F575C __attribute__((section(".data")));
__asm__(".extern D_L01_001DBD7C, 4");

/*
 * The hero's per-frame update while his body byte +0x25E4 is not 0 (1 is Clank): animation,
 * movement, camera and effects, with some parts only for Clank or body 3.
 */
void hero_tick_other_body_us(void) {
    extern void hero_anim_update_us(void);
    extern void hero_update(void);
    extern void func_L01_004E3EF0_004DD690(void);
    extern void hero_detect_ledge_us(void *, void *, void *);
    extern void hero_body_twist_clank_us(void);
    extern void hero_joint2_attachment_update(void);
    extern void hero_draw_callback_queue_if_set(void);
    extern void func_L01_00503B68_004DD690(void);
    extern void hero_enemy_roster_swap(void);
    extern void UpdateDelayedSounds(void);
    extern void hero_joint_springs_update(void);
    extern void hero_alt_body_moby_sync(void);
    extern void camera_pulse_update(void);
    extern void hero_camera_update_us(void);
    extern void hero_scale_update(void);
    extern void hero_glow_colour_get_us(void);
    extern void update_hero_joint_effect_us(void);
    extern void hero_joint5_attachment_update_us(void);
    extern void moby_play_sound_us(s32, s32, u8 *);
    extern void map_reveal_around(void *);
    extern void hero_shadow_update(void);
    extern void moby_env_transition_apply(u8 *);
    hero_anim_update_us();
    hero_update();
    func_L01_004E3EF0_004DD690();
    if (hero_us.body_kind == 1) {
        hero_detect_ledge_us(&hero_us.pos, &hero_us.rot, &hero_us.ledge_hang);
        hero_body_twist_clank_us();
        if (hero_us.body_kind == 1) {
            hero_joint2_attachment_update();
            hero_draw_callback_queue_if_set();
        }
    }
    hero_us.look_lockout = 4;
    func_L01_00503B68_004DD690();
    hero_enemy_roster_swap();
    if (hero_us.body_kind == 0) return;
    UpdateDelayedSounds();
    hero_joint_springs_update();
    if (hero_us.body_kind == 0) return;
    hero_alt_body_moby_sync();
    camera_pulse_update();
    hero_camera_update_us();
    hero_scale_update();
    if (hero_us.body_kind == 1) {
        D_L01_002F575C = big_clank_scale_us;
        hero_glow_colour_get_us();
        update_hero_joint_effect_us();
        hero_joint5_attachment_update_us();
        if (hero_us.clank_effect) {
            moby_play_sound_us((s32)(hero_us.clank_effect + 0x10), 0, hero_us.body_moby);
            hero_us.unk_28A8 = 57;
            hero_us.type = *(u16 *)&hero_us.clank_effect;
        }
        hero_us.clank_effect = 0;
    }
    map_reveal_around(&hero_us.pos);
    if (hero_us.body_kind == 3) {
        if (hero_us.pending_item_0 == 0 || hero_us.pending_item_0 == 30) {
            goto clear_active;
        } else if (hero_us.guise_timer == 0) {
            hero_us.unk_2888 = 1;
            hero_us.guise_timer = 18;
            hero_us.scale_step = 1;
        }
        goto after_active;
clear_active:
        hero_us.pending_item_0 = 0;
    }
after_active:
    hero_shadow_update();
    moby_env_transition_apply(hero_us.body_moby);
}
/* localdecomp:end func_L01_004DD690 */
