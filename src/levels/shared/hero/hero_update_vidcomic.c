#include "common.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/hero/hero_update_vidcomic.h"

/* localdecomp:start func_L30_004AEF20 */
typedef struct {
    u8 pad_0[0x23];
    u8 alpha;               /* 0x23 */
    u8 pad_24[0x34 - 0x24];
    u16 flags;              /* 0x34 */
    u8 pad_36[0x43 - 0x36];
    u8 b43;                 /* 0x43 */
} VidcomicHeroMoby;

typedef struct {
    u8 pad_0[0x80];
    f32 pos[4];             /* 0x80 */
    f32 rot[4];             /* 0x90 */
    u8 pad_A0[0x1B8 - 0xA0];
    s32 state_timer;        /* 0x1B8 */
    u8 pad_1BC[0x1DC - 0x1BC];
    s16 h1DC;               /* 0x1DC */
    u8 pad_1DE[0x226 - 0x1DE];
    s16 h226;               /* 0x226 */
    u8 pad_228[0x238 - 0x228];
    s32 w238;               /* 0x238 */
    u8 pad_23C[0x500 - 0x23C];
    f32 ledge[4];           /* 0x500 */
    u8 pad_510[0x1AB0 - 0x510];
    u8 x1AB0[0x1B0C - 0x1AB0]; /* 0x1AB0 */
    f32 f1B0C;              /* 0x1B0C */
    u8 pad_1B10[0x1B28 - 0x1B10];
    s16 side;               /* 0x1B28 */
    s16 h1B2A;              /* 0x1B2A */
    s32 w1B2C;              /* 0x1B2C */
    s32 w1B30;              /* 0x1B30 */
    u8 pad_1B34[0x2260 - 0x1B34];
    f32 stick_x;            /* 0x2260 */
    u8 pad_2264[0x25C0 - 0x2264];
    VidcomicHeroMoby *moby;    /* 0x25C0 */
    s32 state;              /* 0x25C4 */
    s32 substate;           /* 0x25C8 */
    s32 state_type;         /* 0x25CC */
    u8 pad_25D0[0x25E4 - 0x25D0];
    u8 body_kind;           /* 0x25E4 */
    u8 pad_25E5[0x25F8 - 0x25E5];
    s32 w25F8;              /* 0x25F8 */
    u8 pad_25FC[0x2838 - 0x25FC];
    f32 f2838;              /* 0x2838 */
    u8 pad_283C[0x286C - 0x283C];
    s32 w286C;              /* 0x286C */
    u8 pad_2870[0x2888 - 0x2870];
    s16 h2888;              /* 0x2888 */
    s16 h288A;              /* 0x288A */
    s16 h288C;              /* 0x288C */
    u8 pad_288E[0x28A8 - 0x288E];
    s16 h28A8;              /* 0x28A8 */
    s16 h28AA;              /* 0x28AA */
} VidcomicHero;

typedef struct {
    u8 pad[0x70];
} Elem_004AEF20;

extern VidcomicHero hero;
extern Elem_004AEF20 vidcomic_fidget_slot_timers[6];
extern f32 D_L30_002F40BC __attribute__((section(".data")));
extern f32 D_L30_001DBBBC;
__asm__(".extern D_L30_001DBBBC, 4");
extern f32 camera_yaw_vidcomic __attribute__((section(".data")));
extern s32 frame_counter;

extern void hero_anim_update(void);
extern void hero_update_l30(void);
extern void hero_floor_material(void);
extern s32 hero_detect_ledge(s32, s32, s32);
extern void hero_body_twist_clank(void);
extern void hero_joint2_attachment_update(void);
extern void hero_draw_callback_queue_if_set(void);
extern void hero_anim_layers_update(void *, s32);
extern void vidcomic_weapon_update(void);
extern void vidcomic_end_firing(void);
extern void vidcomic_swing_update(void);
extern s32 vidcomic_find_ledge(s8 *, s8 *, s8 *);
extern s32 vidcomic_check_costume_code(void);
extern s32 vidcomic_find_climb_path(void);
extern void hero_change_state_vidcomic(s32, s32);
extern void vidcomic_find_zipline(void);
extern s32 timer_tick(void *);
extern void hero_transitions_vidcomic(void);
extern void level_gui_behavior_destroy_b(void);
extern void UpdateDelayedSounds(void);
extern void hero_joint_springs_update(void);
extern void hero_alt_body_moby_sync(void);
extern void camera_pulse_update(void);
extern void hero_camera_update(void);
extern void hero_scale_update(void);
extern void func_L01_004E0920(void);
extern void func_L01_004E0CD8(void);
extern void hero_joint5_attachment_update(void);
extern void moby_play_sound(s32, s32, void *);
extern s32 timer_tick_short(void *);
extern f32 angle_add(f32, f32);
extern void map_reveal_around(void *);
extern void hero_shadow_update(void);
extern void moby_env_transition_apply(void *);

/* Per-frame hero update of the vid-comic levels: runs the shared hero systems and, for body kind
   5 (probably the vid-comic Qwark), keeps him in the depth plane, handles hits and landing,
   flashes him while invulnerable and turns him to face left or right from the stick. */
void hero_update_vidcomic(void)
{
    u8 body_kind_now;
    s32 facing;
    s32 touched;
    s32 i;

    hero_anim_update();
    hero_update_l30();
    hero_floor_material();
    body_kind_now = hero.body_kind;
    if (body_kind_now == 1) {
        hero_detect_ledge((s32)hero.pos, (s32)hero.rot, (s32)hero.ledge);
        hero_body_twist_clank();
        if (hero.body_kind == body_kind_now) {
            hero_joint2_attachment_update();
            hero_draw_callback_queue_if_set();
        }
    }
    hero.w238 = 3;
    body_kind_now = hero.body_kind;
    if (body_kind_now == 5) {
        hero.pos[1] = hero.f1B0C;
        hero_anim_layers_update(hero.x1AB0, 3);
        vidcomic_weapon_update();
        if (hero.body_kind == body_kind_now) {
            hero.h226 = 4;
        }
        vidcomic_end_firing();
        vidcomic_swing_update();
        vidcomic_find_ledge((s8 *)hero.pos, (s8 *)hero.rot, (s8 *)hero.ledge);
        if (vidcomic_check_costume_code() != 0) {
            return;
        }
        touched = vidcomic_find_climb_path();
        if (touched != 0 && hero.state_type != 0x24) {
            hero.w1B30 = touched;
            hero_change_state_vidcomic(0xAB, 1);
        }
        if (hero.state != 0x74 && hero.state_type != 0x14) {
            if (hero.h1DC != 0) {
                if (frame_counter % 8 < 4) {
                    hero.moby->alpha = 0x10;
                } else {
                    hero.moby->alpha = 0x40;
                }
                hero.moby->flags |= 8;
            } else {
                hero.moby->alpha = 0x80;
                hero.moby->flags &= ~8;
            }
        }
        if (hero.state_type == 0x14) {
            hero.moby->alpha = 0x80;
            hero.moby->flags &= ~8;
        }
        vidcomic_find_zipline();
        for (i = 0; i < 6; i++) {
            timer_tick(&vidcomic_fidget_slot_timers[i]);
        }
    }
    hero_transitions_vidcomic();
    level_gui_behavior_destroy_b();
    if (hero.body_kind == 0) {
        return;
    }
    UpdateDelayedSounds();
    hero_joint_springs_update();
    if (hero.body_kind == 0) {
        return;
    }
    hero_alt_body_moby_sync();
    camera_pulse_update();
    hero_camera_update();
    hero_scale_update();
    if (hero.body_kind == 1) {
        D_L30_002F40BC = D_L30_001DBBBC;
        func_L01_004E0920();
        func_L01_004E0CD8();
        hero_joint5_attachment_update();
        if (hero.w286C != 0) {
            moby_play_sound(hero.w286C + 0x10, 0, hero.moby);
            hero.h28A8 = 0x2F;
            hero.h28AA = hero.w286C;
        }
        hero.w286C = 0;
    }
    if (hero.body_kind == 5) {
        timer_tick_short(&hero.h1B2A);
        facing = 2;
        if (hero.state == 0x9D && hero.state_timer >= 6) {
        } else {
            if (hero.state_type != 0x14 && hero.state_type != 0x1A && hero.state_type != 7
                && hero.state_type != 9 && hero.state != 0xAB
                && hero.moby->b43 != 0x3A && hero.state != 0xA6) {
                if (hero.f2838 > 0.2f) {
                    if (hero.stick_x > 0.01f) {
                        facing = 1;
                    } else if (hero.stick_x < -0.01f) {
                        facing = 0;
                    }
                }
                if (hero.h1B2A != 0) {
                    facing = hero.w1B2C;
                }
                if (facing == 1) {
                    hero.rot[2] = angle_add(camera_yaw_vidcomic, -1.5707964f);
                    hero.moby->flags &= 0x7FFF;
                } else if (facing == 0) {
                    hero.rot[2] = angle_add(camera_yaw_vidcomic, 1.5707964f);
                    hero.moby->flags |= 0x8000;
                }
                if (facing != 2) {
                    hero.side = facing;
                }
            }
        }
    }
    map_reveal_around(hero.pos);
    if (hero.body_kind == 3) {
        if (hero.w25F8 != 0 && hero.w25F8 != 0x1E) {
            if (hero.h288C == 0) {
                hero.h2888 = 1;
                hero.h288C = 0x12;
                hero.h288A = 1;
            }
        } else {
            hero.w25F8 = 0;
        }
    }
    hero_shadow_update();
    moby_env_transition_apply(hero.moby);
}
/* localdecomp:end func_L30_004AEF20 */
