#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_23.h"
#include "names/levels/shared.h"

typedef struct {
    u8 p0[0x34];
    u16 h34;
    u8 p36[0x66];
    s32 w9C;
} EnterBodyMoby;
typedef struct {
    u8 p0[0x1A0];
    s32 w1A0;
} EnterBodyPad;
typedef struct {
    u8 p0[0xBF4];
    EnterBodyMoby *wBF4;
    EnterBodyMoby *wBF8;
    u8 pBFC[4];
    f32 fC00;
    f32 fC04;
    u8 pC08[0xAC4];
    f32 f16CC;
    u8 p16D0[0x380];
    s32 w1A50;
    u8 p1A54[4];
    s32 w1A58;
    u8 p1A5C[0x28];
    s32 w1A84;
    u8 p1A88[0x108];
    u8 a1B90[0x150];
    u8 a1CE0[0x8E0];
    EnterBodyMoby *w25C0;
    u8 p25C4[0x20];
    u8 b25E4;
    u8 p25E5;
    u8 b25E6;
    u8 p25E7[0x269];
    s32 w2850;
    s32 w2854;
    u16 h2858;
} HeroEnterBody;

/* localdecomp:start func_L23_004CF590 */
/* Ps2EeAs only uses $gp for this if it knows the size before the use. */
__asm__(".extern D_001DBD18, 4");
extern HeroEnterBody hero;
extern EnterBodyPad *hero_pad;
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

/* Switches control to another body: `body_kind` is the body kind, `moby` the moby to control and
   `state` the state to start in. It leaves any current body first; does nothing if that kind is
   already active. */
void hero_enter_body(s32 body_kind, s32 state, EnterBodyMoby *moby) {
    HeroEnterBody *ratchet = &hero;

    if (ratchet->b25E4 != body_kind) {
        if (ratchet->b25E4 != 0) {
            hero_leave_body(0);
        }
        moby->h34 &= 0xFFBE;
        hero_fire_stop();
        ratchet->b25E6 = 1;
        hand_slots_update();
        ratchet->w25C0 = ratchet->wBF8;
        clear_moby_transform_history(ratchet->a1B90);
        clear_moby_transform_history(ratchet->a1CE0);
        ratchet->w25C0->w9C = -1;
        set_hero_item_moby_flag_bit0(1);
        hero_sounds_stop();
        hero_joint_springs_reset();
        ratchet->b25E4 = body_kind;
        ratchet->wBF4 = moby;
        ratchet->w25C0 = moby;
        if (ratchet->b25E4 == 2) {
            ratchet->f16CC = giant_clank_eye_height_holostar;
        }
        if (ratchet->b25E4 == 1) {
            ratchet->f16CC = 1.1f;
            if (hero_pad->w1A0 & 0x10) {
                front_hud_widget_set(0x23, 0, clank_ring_init, clank_ring_update, clank_ring_draw, 0, 0);
                hud_run_slot_callback(3);
            }
        }
        hero_collision_size_update(1);
        {
            HeroEnterBody *hero_again = &hero;

            hero_again->w25C0->h34 |= 6;
            hero_again->fC00 = 1.0f;
            hero_again->fC04 = 1.0f;
            hero_clear_queued_sequence();
            moby_env_transition_apply(hero_again->w25C0);
            hero_scale_update();
            switch (body_kind) {
            case 1:
                hero_again->h2858 = *(u16 *)&hero_again->w2850;
                hero_again->w2850 = hero_again->w2854;
                if (hero_again->w2854 >= 5) {
                    hero_again->w2850 = 4;
                }
                hero_again->w1A50 = 0;
                hero_again->w1A58 = 0;
                if (level_current == 0x17 && clank_texture_state != body_kind) {
                    clank_texture_load(1);
                }
                hero_anim_cut(0x14, 0);
                break;
            case 2:
                hero_again->w1A84 = 0x5DC;
                break;
            case 3:
                break;
            }
            hero_change_state_holostar_clank(state, 2);
        }
    }
}
/* localdecomp:end func_L23_004CF590 */
