#include "common.h"
#include "names/us/levels/level_30.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L30_004AEF20 (src/levels/shared/L30_004AEF20.c) */
/* localdecomp:start func_L30_004AB300 */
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

extern VidcomicHero hero_us;
extern Elem_004AEF20 vidcomic_fidget_slot_timers_us[6];
extern f32 D_L30_002F407C __attribute__((section(".data")));
extern f32 D_L30_001DBBFC;
__asm__(".extern D_L30_001DBBFC, 4");
extern f32 D_L30_001E22D8_004AB300 __attribute__((section(".data")));
extern s32 D_L30_001DF2C0_004AB300;

extern void hero_anim_update_us(void);
extern void hero_update_l30(void);
extern void hero_floor_material_us(void);
extern s32 hero_detect_ledge_us(s32, s32, s32);
extern void hero_body_twist_clank_us(void);
extern void hero_joint2_attachment_update(void);
extern void hero_draw_callback_queue_if_set(void);
extern void hero_anim_layers_update_us(void *, s32);
extern void vidcomic_weapon_update_us(void);
extern void vidcomic_end_firing_us(void);
extern void vidcomic_swing_update_us(void);
extern s32 vidcomic_find_ledge_us(s8 *, s8 *, s8 *);
extern s32 vidcomic_check_costume_code(void);
extern s32 vidcomic_find_climb_path(void);
extern void hero_change_state_vidcomic_us(s32, s32);
extern void vidcomic_find_zipline(void);
extern s32 func_00388398(void *);
extern void hero_transitions_vidcomic_us(void);
extern void func_L01_004C8A20_004AB300(void);
extern void UpdateDelayedSounds(void);
extern void hero_joint_springs_update(void);
extern void hero_alt_body_moby_sync(void);
extern void camera_pulse_update(void);
extern void hero_camera_update_us(void);
extern void hero_scale_update(void);
extern void func_L01_004DCC10(void);
extern void func_L01_004DCFC8(void);
extern void hero_joint5_attachment_update_us(void);
extern void func_0039FE80(s32, s32, void *);
extern s32 func_003883C8(void *);
extern f32 func_00389380(f32, f32);
extern void map_reveal_around(void *);
extern void hero_shadow_update(void);
extern void moby_env_transition_apply(void *);

/* Per-frame hero update for this level: runs animation, ledge and floor checks, handles body kind
 * 1, 5 and 3 special cases (invulnerability flashing of the moby alpha, facing side from stick
 * input, delayed sound), then updates camera and effects. */
void hero_update_vidcomic(void)
{
    u8 kind;
    s32 side;
    s32 t;
    s32 i;

    hero_anim_update_us();
    hero_update_l30();
    hero_floor_material_us();
    kind = hero_us.body_kind;
    if (kind == 1) {
        hero_detect_ledge_us((s32)hero_us.pos, (s32)hero_us.rot, (s32)hero_us.ledge);
        hero_body_twist_clank_us();
        if (hero_us.body_kind == kind) {
            hero_joint2_attachment_update();
            hero_draw_callback_queue_if_set();
        }
    }
    hero_us.w238 = 4;
    kind = hero_us.body_kind;
    if (kind == 5) {
        hero_us.pos[1] = hero_us.f1B0C;
        hero_anim_layers_update_us(hero_us.x1AB0, 3);
        vidcomic_weapon_update_us();
        if (hero_us.body_kind == kind) {
            hero_us.h226 = 4;
        }
        vidcomic_end_firing_us();
        vidcomic_swing_update_us();
        vidcomic_find_ledge_us((s8 *)hero_us.pos, (s8 *)hero_us.rot, (s8 *)hero_us.ledge);
        if (vidcomic_check_costume_code() != 0) {
            return;
        }
        t = vidcomic_find_climb_path();
        if (t != 0 && hero_us.state_type != 0x24) {
            hero_us.w1B30 = t;
            hero_change_state_vidcomic_us(0xAB, 1);
        }
        if (hero_us.state != 0x74 && hero_us.state_type != 0x14) {
            if (hero_us.h1DC != 0) {
                if (D_L30_001DF2C0_004AB300 % 10 < 5) {
                    hero_us.moby->alpha = 0x10;
                } else {
                    hero_us.moby->alpha = 0x40;
                }
                hero_us.moby->flags |= 8;
            } else {
                hero_us.moby->alpha = 0x80;
                hero_us.moby->flags &= ~8;
            }
        }
        if (hero_us.state_type == 0x14) {
            hero_us.moby->alpha = 0x80;
            hero_us.moby->flags &= ~8;
        }
        vidcomic_find_zipline();
        for (i = 0; i < 6; i++) {
            func_00388398(&vidcomic_fidget_slot_timers_us[i]);
        }
    }
    hero_transitions_vidcomic_us();
    func_L01_004C8A20_004AB300();
    if (hero_us.body_kind == 0) {
        return;
    }
    UpdateDelayedSounds();
    hero_joint_springs_update();
    if (hero_us.body_kind == 0) {
        return;
    }
    hero_alt_body_moby_sync();
    camera_pulse_update();
    hero_camera_update_us();
    hero_scale_update();
    if (hero_us.body_kind == 1) {
        D_L30_002F407C = D_L30_001DBBFC;
        func_L01_004DCC10();
        func_L01_004DCFC8();
        hero_joint5_attachment_update_us();
        if (hero_us.w286C != 0) {
            func_0039FE80(hero_us.w286C + 0x10, 0, hero_us.moby);
            hero_us.h28A8 = 0x39;
            hero_us.h28AA = hero_us.w286C;
        }
        hero_us.w286C = 0;
    }
    if (hero_us.body_kind == 5) {
        func_003883C8(&hero_us.h1B2A);
        side = 2;
        if (hero_us.state == 0x9D && hero_us.state_timer >= 7) {
        } else {
            if (hero_us.state_type != 0x14 && hero_us.state_type != 0x1A && hero_us.state_type != 7
                && hero_us.state_type != 9 && hero_us.state != 0xAB
                && hero_us.moby->b43 != 0x3A && hero_us.state != 0xA6) {
                if (hero_us.f2838 > 0.2f) {
                    if (hero_us.stick_x > 0.01f) {
                        side = 1;
                    } else if (hero_us.stick_x < -0.01f) {
                        side = 0;
                    }
                }
                if (hero_us.h1B2A != 0) {
                    side = hero_us.w1B2C;
                }
                if (side == 1) {
                    hero_us.rot[2] = func_00389380(D_L30_001E22D8_004AB300, -1.5707964f);
                    hero_us.moby->flags &= 0x7FFF;
                } else if (side == 0) {
                    hero_us.rot[2] = func_00389380(D_L30_001E22D8_004AB300, 1.5707964f);
                    hero_us.moby->flags |= 0x8000;
                }
                if (side != 2) {
                    hero_us.side = side;
                }
            }
        }
    }
    map_reveal_around(hero_us.pos);
    if (hero_us.body_kind == 3) {
        if (hero_us.w25F8 != 0 && hero_us.w25F8 != 0x1E) {
            if (hero_us.h288C == 0) {
                hero_us.h2888 = 1;
                hero_us.h288C = 0x12;
                hero_us.h288A = 1;
            }
        } else {
            hero_us.w25F8 = 0;
        }
    }
    hero_shadow_update();
    moby_env_transition_apply(hero_us.moby);
}
/* localdecomp:end func_L30_004AB300 */
