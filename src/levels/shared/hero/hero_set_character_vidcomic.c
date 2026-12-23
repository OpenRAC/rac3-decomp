#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

typedef struct {
    u8 p0[0x34];
    u16 h34;
    u8 p36[0x66];
    s32 w9C;
} VidcomicBodyMoby;
typedef struct {
    u8 p0[0x1A0];
    s32 w1A0;
} VidcomicBodyPad;
typedef struct {
    u8 p0[0xBF4];
    VidcomicBodyMoby *wBF4;
    VidcomicBodyMoby *wBF8;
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
    VidcomicBodyMoby *w25C0;
    u8 p25C4[0x20];
    u8 b25E4;
    u8 p25E5;
    u8 b25E6;
    u8 p25E7[0x269];
    s32 w2850;
    s32 w2854;
    u16 h2858;
} HeroSetCharacterVidcomic;

/* localdecomp:start func_L30_004BB3E0 */
/* Ps2EeAs only uses $gp for this if it knows the size before the use. */
__asm__(".extern D_L30_001DBBD8, 4");
extern HeroSetCharacterVidcomic hero;
extern VidcomicBodyPad *hero_pad;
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

/* Changes the hero's body to the given kind and moby if it differs: stops firing and sounds,
   sets up health and per-body values (Clank, or the vid-comic form with its movement limits),
   then enters the given state. */
void hero_set_character_vidcomic(s32 body_kind, s32 state, VidcomicBodyMoby *body_moby) {
    HeroSetCharacterVidcomic *hero_data = &hero;

    if (hero_data->b25E4 != body_kind) {
        if (hero_data->b25E4 != 0) {
            hero_restore_character(0);
        }
        body_moby->h34 &= 0xFFBE;
        hero_fire_stop();
        hero_data->b25E6 = 1;
        hand_slots_update();
        hero_data->w25C0 = hero_data->wBF8;
        clear_moby_transform_history(hero_data->a1B90);
        clear_moby_transform_history(hero_data->a1CE0);
        hero_data->w25C0->w9C = -1;
        set_hero_item_moby_flag_bit0(1);
        hero_sounds_stop();
        hero_joint_springs_reset();
        hero_data->b25E4 = body_kind;
        hero_data->wBF4 = body_moby;
        hero_data->w25C0 = body_moby;
        if (hero_data->b25E4 == 2) {
            hero_data->f16CC = giant_clank_eye_height;
        }
        if (hero_data->b25E4 == 1) {
            hero_data->f16CC = 1.1f;
            if (hero_pad->w1A0 & 0x10) {
                front_hud_widget_set(0x23, 0, clank_ring_init, clank_ring_update, clank_ring_draw, 0, 0);
                hud_run_slot_callback(3);
            }
        }
        hero_l30_collision_size_update(1);
        {
            HeroSetCharacterVidcomic *hero_data2 = &hero;

            hero_data2->w25C0->h34 |= 6;
            hero_data2->fC00 = 1.0f;
            hero_data2->fC04 = 1.0f;
            hero_clear_queued_sequence();
            moby_env_transition_apply(hero_data2->w25C0);
            hero_scale_update();
            switch (body_kind) {
            case 1:
                hero_data2->h2858 = *(u16 *)&hero_data2->w2850;
                hero_data2->w2850 = hero_data2->w2854;
                if (hero_data2->w2854 >= 5) {
                    hero_data2->w2850 = 4;
                }
                hero_data2->w1A50 = 0;
                hero_data2->w1A58 = 0;
                if (level_current == 0x17 && clank_texture_state != body_kind) {
                    clank_texture_load(1);
                }
                hero_anim_cut(0x14, 0);
                break;
            case 3:
                break;
            case 5:
                *(s32 *)((u8 *)hero_data2 + 0x98) = 0;
                *(f32 *)((u8 *)hero_data2 + 0x1B0C) = *(f32 *)((u8 *)hero_data2 + 0x84);
                *(f32 *)((u8 *)hero_data2 + 0x1AF4) = *(f32 *)((u8 *)hero_data2 + 0x1AF0) = *(f32 *)((u8 *)hero_data2 + 0x1AEC) = 14.5f;
                *(f32 *)((u8 *)hero_data2 + 0x1AE4) = *(f32 *)((u8 *)hero_data2 + 0x1AE0) = 1.0f;
                *(f32 *)((u8 *)hero_data2 + 0x1AE8) = 3.0f;
                *(s32 *)((u8 *)hero_data2 + 0x1B34) = -1;
                *(s32 *)((u8 *)hero_data2 + 0x1B04) = 1;
                *(s32 *)((u8 *)hero_data2 + 0x1B08) = 0;
                break;
            }
            hero_change_state_vidcomic(state, 2);
        }
    }
}
/* localdecomp:end func_L30_004BB3E0 */
