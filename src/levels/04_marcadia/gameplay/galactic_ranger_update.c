#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "vu0.h"

typedef struct {
    u8 pad0[32];
    u8 state;
    u8 pad21[16];
    u8 unk31;
    u8 pad32[2];
    u16 unk34;
} M3C7568;
typedef struct Moby Moby;
typedef struct {
    char pad0[0x550];
    Moby *child;
} Vars;
struct Moby {
    char pad0[0x42];
    unsigned char anim;
    char pad43[0x48 - 0x43];
    float animSpeed;
    char pad4C[0x68 - 0x4C];
    Vars *vars;
};

/* localdecomp:start func_L04_003DE410 */
#include "vu0.h"
#define U8(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define U16(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define S16(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define S32(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define F32(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define PTR(p, o) (*(u8 **)((u8 *)(p) + (o)))
#define Q128(p, o) (*(vu0_q *)((u8 *)(p) + (o)))
extern s32 game_mode_current;
extern s32 level_current;
extern u8 zero_vector[8];
extern s32 frame_counter;
extern void galactic_ranger_take_damage(u8 *);
extern void moby_sounds_stop(u8 *, s32);
extern void class_sounds_stop(s32, u8 *);
extern s32 game_mode_in_cutscene(void);
extern void moby_set_state(M3C7568 *, s32, s32);
extern s32 moby_state_entered(u8 *);
extern void controller_set_action_done(u8 *, s32);
extern void controller_retire(u8 *, s32);
extern void galactic_ranger_torso_follow(Moby *, int, int, int, float);
extern void func_L01_003CAC78(u8 *);
extern void galactic_ranger_hover(u8 *, u8 *);
extern void galactic_ranger_jets_draw(u8 *);
extern void galactic_ranger_jet_smoke_update(u8 *, u8 *);
extern f32 rand_range(f32, f32);
extern s32 rand_int(s32, s32);
extern void walker_set_params(u8 *a0, f32 a, f32 b, f32 c, f32 d);
extern void walker_step_in_place(u8 *);
extern f32 angle_approach(void *, f32, void *, f32, f32, f32, s32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 anim_frame_reached(void *, f32);
extern f32 rand_range_signed(f32, f32);
extern void moby_anim_blend(Moby *, int, int, int);
extern void vec_scale(f32 *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern s32 walker_jump_step(void *, f32, f32, f32);
extern f32 moby_anim_frame_number(void *);
extern void draw_callback_add(void *, void *);
extern void moby_point_position(u8 *, s32, f32 *);
extern void moby_joint_matrix(void *, s32, void *);
extern f32 ballistic_launch_vz(void *, void *, s32, f32, f32);
extern void nitro_charge_spawn(void *, void *, s32, s32, s32);
extern s32 func_0013D3E0(void);
extern s32 explosion_spawn(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32);
extern void moby_play_sound(s32, s32, u8 *);
extern s32 enemy_knockback_update(void *, void *);

/* Marcadia's build of the Galactic Ranger's update (the legs; the torso is at pvar +0x550).
   Hides both during cutscenes, then runs the state the ranger's owner has ordered: standing,
   walking, running, turning, shooting, falling, the hover flights with their jets, throwing a
   Nitro charge, being knocked back and exploding. */
void func_L04_003DE410(u8 *moby) {
    vu0_v4 vector;
    vu0_v4 launch_point;
    vu0_v4 to_target;
    vu0_v4 joint[4];
    u8 *pvars;
    u8 *walker_vars;
    u8 *aim_walker_vars;
    u8 *throw_walker_vars;
    u8 *class_data;
    f32 *p;
    f32 sc;
    f32 up;
    s32 must_turn;
    s32 knockback;
    s32 new_sequence;
    f32 f9;
    f32 f10;
    f32 f11;
    f32 f14;
    f32 f15;
    f32 f16;
    f32 anim_speed;
    f32 puff_size;
    f32 yaw;

    galactic_ranger_take_damage(moby);
    pvars = PTR(moby, 0x68);
    if (game_mode_current == 2 && U8(moby, 0x20) != 3) {
        S32(moby, 0x98) = 0;
        U16(moby, 0x34) = (U16(moby, 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        if (PTR(pvars, 0x550) != 0) {
            U16(PTR(pvars, 0x550), 0x34) |= 0x41;
            U16(PTR(pvars, 0x550), 0x34) &= 0xEFFF;
            S32(PTR(pvars, 0x550), 0x98) = 0;
            moby_sounds_stop(PTR(pvars, 0x550), 1);
            class_sounds_stop(1, PTR(pvars, 0x550));
        }
        return;
    }
    if (game_mode_in_cutscene() == 0 && U8(moby, 0x20) != 3) {
        class_data = PTR(moby, 0x24);
        U16(moby, 0x34) &= ~0x41;
        U16(moby, 0x34) |= U16(class_data, 0x44) & 0x1000;
        S32(moby, 0x98) = S32(class_data, 0x10);
        if (PTR(pvars, 0x550) != 0) {
            U16(PTR(pvars, 0x550), 0x34) &= ~0x41;
            U16(PTR(pvars, 0x550), 0x34) |= U16(PTR(PTR(pvars, 0x550), 0x24), 0x44) & 0x1000;
            S32(PTR(pvars, 0x550), 0x98) = S32(PTR(PTR(pvars, 0x550), 0x24), 0x10);
        }
    }
    switch (U8(moby, 0x20)) {
    case 0:
        S32(moby, 0x98) = 0;
        U16(moby, 0x34) = (U16(moby, 0x34) | 0x43) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        moby_set_state((M3C7568 *)moby, 1, -1);
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            galactic_ranger_torso_follow((Moby *)moby, 0, 0, 0, 1.0f);
        }
        break;
    case 3:
        S32(moby, 0x98) = 0;
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            galactic_ranger_torso_follow((Moby *)moby, 0, 0, S32(pvars, 0x47C), rand_range(0.75f, 1.0f));
        }
        if (U8(pvars, 0x490) != 0 && (U8(moby, 0x60) & 2)) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            if (U8(pvars, 0x559) != 0) {
                galactic_ranger_torso_follow((Moby *)moby, 0, 0, S32(pvars, 0x47C), rand_range(0.75f, 1.0f));
            } else {
                galactic_ranger_torso_follow((Moby *)moby, 1, 0, S32(pvars, 0x47C), rand_range(0.75f, 1.0f));
            }
        }
        if (U8(pvars, 0x490) != 0 && (U8(moby, 0x60) & 2)) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 6:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            galactic_ranger_torso_follow((Moby *)moby, 5, 0, S32(pvars, 0x47C), 1.0f);
        }
        if (U8(pvars, 0x490) != 0 && (U8(moby, 0x60) & 2)) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 7:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            galactic_ranger_torso_follow((Moby *)moby, 0xA, 0, S32(pvars, 0x47C), 1.0f);
        }
        if (U8(pvars, 0x490) != 0 && (U8(moby, 0x60) & 2)) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 8:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            galactic_ranger_torso_follow((Moby *)moby, 4, 0, S32(pvars, 0x47C), 1.0f);
        }
        if (U8(pvars, 0x490) != 0 && (U8(moby, 0x60) & 2)) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 9:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            walker_set_params(moby, 0.0028000001f, 0.050000004f, 0.020106195f, 2.0106194f);
            galactic_ranger_torso_follow((Moby *)moby, 6, 0, S32(pvars, 0x47C), 1.0f);
        }
        f9 = F32(pvars, 0x240) / F32(pvars, 0x1B8);
        if (f9 < 0.7f) {
            f9 = 0.7f;
        }
        F32(moby, 0x48) = F32(PTR(pvars, 0x550), 0x48) = f9 * 1.1f;
        if (U8(pvars, 0x490) != 0 && (U8(moby, 0x60) & 2)) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 10:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            walker_set_params(moby, 0.0096f, 0.15f, 0.020106195f, 2.0106194f);
            galactic_ranger_torso_follow((Moby *)moby, 7, 0, S32(pvars, 0x47C), 1.0f);
        }
        f10 = F32(pvars, 0x240) / F32(pvars, 0x1B8);
        if (f10 < 0.7f) {
            f10 = 0.7f;
        }
        F32(moby, 0x48) = F32(PTR(pvars, 0x550), 0x48) = f10 * 0.9f;
        if (U8(pvars, 0x490) != 0 && (U8(moby, 0x60) & 2)) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 11:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            walker_set_params(moby, 0.0096f, 0.15f, 0.0050265486f, 0.50265485f);
            galactic_ranger_torso_follow((Moby *)moby, 6, 0, S32(pvars, 0x47C), 1.0f);
        }
        walker_vars = PTR(PTR(moby, 0xB8), 0x68);
        if (U8(pvars, 0x558) == 0) {
            walker_step_in_place(moby);
        }
        angle_approach(moby + 0xF8, fast_atan2(F32(pvars, 0x4A0) - F32(moby, 0x10), F32(pvars, 0x4A4) - F32(moby, 0x14)), walker_vars + 0x74, F32(pvars, 0x1A4), F32(pvars, 0x1A8), F32(pvars, 0x1AC), 0);
        f11 = (F32(walker_vars, 0x74) / F32(pvars, 0x1AC)) * 6.0f;
        F32(PTR(pvars, 0x550), 0x48) = f11;
        F32(moby, 0x48) = f11;
        if (U8(pvars, 0x490) != 0 && (U8(moby, 0x60) & 2)) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 12:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            galactic_ranger_torso_follow((Moby *)moby, 2, 1, S32(pvars, 0x47C), 1.0f);
        }
        if (U8(pvars, 0x558) == 0) {
            walker_step_in_place(moby);
        }
        if (anim_frame_reached(PTR(pvars, 0x550), 0.0f) != 0) {
            func_L01_003CAC78(moby);
        }
        if (U8(moby, 0x60) & 2) {
            F32(moby, 0x48) = rand_range_signed(0.0f, 0.25f) + 1.0f;
        }
        if (U8(pvars, 0x490) != 0 && (U8(moby, 0x60) & 2)) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 14:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.0096f, 0.15f, 0.0050265486f, 0.50265485f);
            F32(pvars, 0x474) = F32(moby, 0xF8);
            F32(pvars, 0x478) = 0.0f;
        }
        must_turn = 0;
        new_sequence = 0;
        controller_set_action_done(PTR(moby, 0xB8), 0);
        aim_walker_vars = PTR(PTR(moby, 0xB8), 0x68);
        if (U8(pvars, 0x558) == 0) {
            walker_step_in_place(moby);
        }
        F32(pvars, 0x478) = angle_sub(fast_atan2(F32(pvars, 0x4A0) - F32(moby, 0x10), F32(pvars, 0x4A4) - F32(moby, 0x14)), F32(pvars, 0x474));
        if (angle_between(fast_atan2(F32(pvars, 0x4A0) - F32(moby, 0x10), F32(pvars, 0x4A4) - F32(moby, 0x14)), F32(pvars, 0x474)) > 1.0471976f) {
            must_turn = 1;
        }
        if (must_turn != 0) {
            F32(pvars, 0x538) = angle_sub(fast_atan2(F32(pvars, 0x4A0) - F32(moby, 0x10), F32(pvars, 0x4A4) - F32(moby, 0x14)), F32(moby, 0xF8));
            if ((U8(PTR(pvars, 0x550), 0x60) & 2) && U8(PTR(pvars, 0x550), 0x43) != 0) {
                moby_anim_blend((Moby *)PTR(pvars, 0x550), 0, 0, S32(pvars, 0x47C));
            }
            F32(PTR(pvars, 0x550), 0x48) = 1.0f;
        } else {
            F32(pvars, 0x538) = F32(pvars, 0x478);
            if (U8(PTR(pvars, 0x550), 0x43) != 2 || anim_frame_reached(PTR(pvars, 0x550), 6.0f) != 0) {
                moby_anim_blend((Moby *)PTR(pvars, 0x550), 2, 0, S32(pvars, 0x47C));
                new_sequence = 1;
            }
            F32(PTR(pvars, 0x550), 0x48) = 0.5f;
        }
        if (must_turn != 0) {
            if (U8(moby, 0x43) != 6) {
                moby_anim_blend((Moby *)moby, 6, 0, S32(pvars, 0x47C));
            }
            if (angle_between(F32(moby, 0xF8), fast_atan2(F32(pvars, 0x4A0) - F32(moby, 0x10), F32(pvars, 0x4A4) - F32(moby, 0x14))) > 0.08726646f) {
                angle_approach(moby + 0xF8, fast_atan2(F32(pvars, 0x4A0) - F32(moby, 0x10), F32(pvars, 0x4A4) - F32(moby, 0x14)), aim_walker_vars + 0x74, F32(pvars, 0x1A4), F32(pvars, 0x1A8), F32(pvars, 0x1AC), 0);
            } else {
                F32(pvars, 0x474) = F32(moby, 0xF8);
            }
            f14 = (F32(aim_walker_vars, 0x74) / F32(pvars, 0x1AC)) * 6.0f;
        } else {
            if (U8(moby, 0x43) != 2 || anim_frame_reached(moby, 6.0f) != 0) {
                moby_anim_blend((Moby *)moby, 2, U8(PTR(pvars, 0x550), 0x41), S32(pvars, 0x47C));
                new_sequence = 1;
            }
            f14 = F32(PTR(pvars, 0x550), 0x48);
        }
        F32(moby, 0x48) = f14;
        if (must_turn == 0 && anim_frame_reached(PTR(pvars, 0x550), 0.0f) != 0) {
            func_L01_003CAC78(moby);
        }
        if (U8(moby, 0x43) != 2 && (U8(moby, 0x60) & 2)) {
            F32(moby, 0x48) = rand_range_signed(0.0f, 0.25f) + 1.0f;
        }
        if (U8(pvars, 0x490) != 0 && (U8(moby, 0x43) != 2 || new_sequence != 0)) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 15:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            walker_set_params(moby, 0.0096f, 0.15f, 0.0050265486f, 0.50265485f);
            galactic_ranger_torso_follow((Moby *)moby, 9, 0, S32(pvars, 0x47C), 1.0f);
            vec_scale((f32 *)(pvars + 0x230), moby + 0xC0, (level_current == 1 && S16(PTR(moby, 0xB8), 0xB2) == 0x1A) ? 0.24000001f : 0.16000001f);
            F32(pvars, 0x238) = (level_current == 1 && S16(PTR(moby, 0xB8), 0xB2) == 0x1A) ? 0.66f : 0.6f;
            S32(pvars, 0x268) = -1;
            qzero(pvars + 0x1E0);
            S32(pvars, 0x220) = 0;
            S32(pvars, 0x218) = 0;
            S32(pvars, 0x21C) = 0;
        }
        f15 = F32(pvars, 0x238) - 0.012f;
        F32(pvars, 0x238) = f15;
        F32(pvars, 0x230) *= 0.99f;
        F32(pvars, 0x234) *= 0.99f;
        if (f15 < -0.8000001f) {
            F32(pvars, 0x238) = -0.8000001f;
        }
        if (F32(moby, 0x18) < F32(PTR(PTR(PTR(moby, 0xB8), 0xB8), 0x68), 0x88)) {
            moby_set_state((M3C7568 *)moby, 0x1C, -1);
        }
        if (walker_jump_step(moby, 10.0f, 17.0f, 22.0f) != 0) {
            F32(moby, 0x48) = 1.0f;
            if (U8(pvars, 0x558) == 0) {
                walker_step_in_place(moby);
            }
            if (U8(pvars, 0x490) != 0) {
                controller_set_action_done(PTR(moby, 0xB8), 1);
            }
        }
        break;
    case 16:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            F32(pvars, 0x484) += rand_range(-0.08726646f, 0.08726646f);
            F32(pvars, 0x230) = fast_cos(F32(pvars, 0x484)) * 0.20000002f;
            f16 = fast_sin(F32(pvars, 0x484)) * 0.20000002f;
            S32(pvars, 0x220) = 0;
            S32(pvars, 0x218) = 0;
            qzero(pvars + 0x1E0);
            S32(pvars, 0x21C) = 0;
            F32(pvars, 0x234) = f16;
            F32(pvars, 0x238) = 0.16000001f;
            S32(pvars, 0x268) = -1;
            galactic_ranger_torso_follow((Moby *)moby, 0xE, 2, S32(pvars, 0x47C), 1.0f);
        }
        galactic_ranger_hover(moby, pvars);
        if (U8(pvars, 0x490) != 0 && anim_frame_reached(moby, 10.0f) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 17:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            galactic_ranger_torso_follow((Moby *)moby, 0xF, 0, S32(pvars, 0x47C), 1.0f);
        }
        galactic_ranger_hover(moby, pvars);
        if (U8(pvars, 0x490) != 0 && (U8(moby, 0x60) & 2)) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 18:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            S32(pvars, 0x554) = 0;
            galactic_ranger_torso_follow((Moby *)moby, 0x10, 0, S32(pvars, 0x47C), rand_range(0.5f, 0.6f));
        }
        galactic_ranger_hover(moby, pvars);
        if (moby_anim_frame_number(moby) > 8.0f) {
            draw_callback_add(galactic_ranger_jets_draw, moby);
            S32(pvars, 0x554) += 1;
        }
        galactic_ranger_jet_smoke_update(moby, pvars);
        if (U8(pvars, 0x490) != 0 && anim_frame_reached(moby, 16.0f) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 19:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            galactic_ranger_torso_follow((Moby *)moby, 0x11, 0, S32(pvars, 0x47C), 1.0f);
        }
        galactic_ranger_hover(moby, pvars);
        draw_callback_add(galactic_ranger_jets_draw, moby);
        galactic_ranger_jet_smoke_update(moby, pvars);
        break;
    case 20:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            S32(pvars, 0x554) = 0;
            S32(pvars, 0x1C8) &= ~1;
            galactic_ranger_torso_follow((Moby *)moby, 0x12, 0, S32(pvars, 0x47C), 1.0f);
        }
        if (U8(pvars, 0x558) == 0) {
            walker_step_in_place(moby);
        }
        draw_callback_add(galactic_ranger_jets_draw, moby);
        S32(pvars, 0x554) += 1;
        galactic_ranger_jet_smoke_update(moby, pvars);
        if (U8(pvars, 0x490) != 0 && anim_frame_reached(moby, 11.0f) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 21:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            galactic_ranger_torso_follow((Moby *)moby, 0xB, 0, S32(pvars, 0x47C), 1.0f);
        }
        if (U8(pvars, 0x490) != 0 && anim_frame_reached(moby, 7.0f) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 22:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            galactic_ranger_torso_follow((Moby *)moby, 0xC, 0, S32(pvars, 0x47C), 1.0f);
        }
        if (U8(pvars, 0x490) != 0 && (U8(moby, 0x60) & 2)) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 23:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            galactic_ranger_torso_follow((Moby *)moby, 0xD, 0, S32(pvars, 0x47C), 1.0f);
        }
        if (U8(pvars, 0x490) != 0 && anim_frame_reached(moby, 7.0f) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 24:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            if (U8(moby, 0xBC) == 0) {
                walker_set_params(moby, 0.0096f, 0.15f, 0.0050265486f, 0.50265485f);
                galactic_ranger_torso_follow((Moby *)moby, 6, 0, S32(pvars, 0x47C), 1.0f);
            } else {
                galactic_ranger_torso_follow((Moby *)moby, 3, 0, S32(pvars, 0x47C), 1.0f);
            }
        }
        if (U8(moby, 0xBC) == 0) {
            throw_walker_vars = PTR(PTR(moby, 0xB8), 0x68);
            if (U8(pvars, 0x558) == 0) {
                walker_step_in_place(moby);
            }
            angle_approach(moby + 0xF8, fast_atan2(F32(pvars, 0x4A0) - F32(moby, 0x10), F32(pvars, 0x4A4) - F32(moby, 0x14)), throw_walker_vars + 0x74, F32(pvars, 0x1A4), F32(pvars, 0x1A8), F32(pvars, 0x1AC), 0);
            anim_speed = (F32(throw_walker_vars, 0x74) / F32(pvars, 0x1AC)) * 6.0f;
            F32(PTR(pvars, 0x550), 0x48) = anim_speed;
            F32(moby, 0x48) = anim_speed;
            if (angle_between(F32(moby, 0xF8), fast_atan2(F32(pvars, 0x4A0) - F32(moby, 0x10), F32(pvars, 0x4A4) - F32(moby, 0x14))) <= 0.034906585f) {
                U8(moby, 0xBC) = 1;
                moby_set_state((M3C7568 *)moby, 0x18, -1);
            }
        } else {
            if (anim_frame_reached(moby, 15.0f) != 0) {
                moby_point_position(PTR(pvars, 0x550), 1, &launch_point.x);
                vec_sub_ba(&to_target, pvars + 0x4A0, moby + 0x10);
                vec_set_length(&vector, &to_target, 0.36f);
                vector.z = ballistic_launch_vz(&launch_point, pvars + 0x4A0, 0, 0.36f, -0.0044f);
                nitro_charge_spawn(&launch_point, &vector, 0, 0, 1);
            }
            if (U8(moby, 0x60) & 2) {
                controller_set_action_done(PTR(moby, 0xB8), 1);
            }
        }
        break;
    case 25:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            galactic_ranger_torso_follow((Moby *)moby, 0x13, 0, S32(pvars, 0x47C), 1.0f);
            S32(pvars, 0x55C) = frame_counter + rand_int(0xC, 0x19);
        } else {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        if (S32(pvars, 0x55C) < frame_counter) {
            moby_joint_matrix(PTR(pvars, 0x550), 0, joint);
            vec_scale(&vector.x, &joint[1], 0.2f);
            vec_add_ab(&vector, &vector, &joint[3]);
            puff_size = rand_range(0.15f, 0.3f);
            explosion_spawn(&vector, puff_size, 0, rand_int(0, 1), 2, 0, (func_0013D3E0() & 2) >> 1, 2, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0, 0, 0, 0, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF2000, 0xFF8F00, 0xFF6430, 0x7FFFA060, 0x280000FF, 0x3064FF, 0);
            S32(pvars, 0x55C) = frame_counter + rand_int(5, 0x15);
        }
        break;
    case 26:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            galactic_ranger_torso_follow((Moby *)moby, 0x14, 0, S32(pvars, 0x47C), 1.0f);
        } else {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        Q128(moby, 0x10) = Q128(PTR(moby, 0xB8), 0x10);
        Q128(moby, 0xF0) = Q128(PTR(moby, 0xB8), 0xF0);
        break;
    case 27:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            if (PTR(pvars, 0x550) != 0) {
                moby_anim_blend((Moby *)PTR(pvars, 0x550), U8(moby, 0x43), U8(moby, 0x41), S32(pvars, 0x47C));
            }
        }
        knockback = enemy_knockback_update(moby, pvars + 0xD0);
        if ((knockback & 1) || F32(pvars, 0x30) <= 0.0f) {
            moby_set_state((M3C7568 *)moby, 0x1C, -1);
        } else if (knockback & 2) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 28:
        func_L01_00451FE0(moby, 0xF, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        func_L01_00451FE0(PTR(pvars, 0x550), 0xF, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        moby_play_sound(5, 0, PTR(pvars, 0x550));
        explosion_spawn(moby + 0x10, 1.0f, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0, 0, 0x10000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        controller_retire(PTR(moby, 0xB8), 1);
        break;
    }
}
#undef U8
#undef U16
#undef S16
#undef S32
#undef F32
#undef PTR
#undef Q128
/* localdecomp:end func_L04_003DE410 */
