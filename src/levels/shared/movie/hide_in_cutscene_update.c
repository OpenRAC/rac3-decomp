#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d66b0.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_00221098.h"
#include "names/variants/levels/shared/movie/hide_in_cutscene_update.h"
#include "vu0.h"

typedef struct {
    u8 pad0[32];
    u8 state;
    u8 pad21[16];
    u8 unk31;
    u8 pad32[2];
    u16 unk34;
} CutsceneHiddenMoby;
typedef struct Moby Moby;
typedef struct {
    char pad0[0x550];
    Moby *torso;
} Vars;
struct Moby {
    char pad0[0x42];
    unsigned char anim;
    char pad43[0x48 - 0x43];
    float animSpeed;
    char pad4C[0x68 - 0x4C];
    Vars *vars;
};
typedef int u128_3C9E88 __attribute__((mode(TI)));
typedef struct { u8 pad[0x10]; u128_3C9E88 pos; u8 pad20[0xE0]; } GalacticRangerTargetMoby;
typedef struct { u8 pad[0x30]; u128_3C9E88 x30; u8 pad40[0x40]; } GalacticRangerTargetCuboid;
typedef struct { u8 pad[0x60]; s32 x60; s32 x64; } GalacticRangerThrowSettings;
typedef struct { u8 pad[0x47C]; s32 blend_ticks; u8 pad480[0x10]; u8 report; u8 locked; u8 pad492[0x4A0 - 0x492]; u128_3C9E88 target; } GalacticRangerOrderVars;
typedef struct GalacticRangerOrderMoby GalacticRangerOrderMoby;
struct GalacticRangerOrderMoby { u8 pad[0x20]; u8 x20; u8 pad21[0x68 - 0x21]; void *x68; u8 pad6C[0xB8 - 0x6C]; GalacticRangerOrderMoby *xB8; u8 xBC; };
typedef struct M_3CC220 M_3CC220;
typedef struct {
    u8 pad0[0xB0];
    u8 bB0[0xC4 - 0xB0];
    M_3CC220 *tgt;
    u8 padC8[0xD4 - 0xC8];
    f32 fD4;
} V_3CC220;
struct M_3CC220 {
    u8 pad0[0x10];
    u8 pos[0x10];
    u8 b20;
    u8 pad21[0x34 - 0x21];
    u16 h34;
    u8 pad36[0x68 - 0x36];
    V_3CC220 *vars;
    u8 pad6C[0xAA - 0x6C];
    s16 hAA;
};
typedef struct {
    u8 pad0[0x18];
    u8 b18;
    u8 b19;
    u16 h1A;
    u8 pad1C[0x30 - 0x1C];
} L_3CC220;
typedef struct {
    u8 pad0[0x18];
    M_3CC220 *m18;
} G_3CC220;
typedef struct {
    u8 pad0[44];
    s32 w2C;
    u8 pad1[64 - 48];
    s32 w40;
} Obj3CEDD0;
typedef struct {
    u8 pad0[32];
    u8 b20;
    u8 pad1[170 - 33];
    s16 hAA;
} Moby3CEDD0;
typedef struct {
    void (*f0)(Moby3CEDD0 *);
    s32 pad;
    s32 (*f8)(Moby3CEDD0 *);
} Vt3CEDD0;
typedef int s128 __attribute__((mode(TI)));
typedef struct S_3CF0C0o {
    u8 pad0[0x10];
    s128 x10;
    u8 x20;
    u8 pad21[0xAA - 0x21];
    s16 xAA;
    u8 padac[0xF8 - 0xAC];
    f32 xF8;
    u8 padfc[4];
} S_3CF0C0o;
typedef struct S_3CF0C0f {
    u8 pad0[8];
    s32 (*x8)(S_3CF0C0o *);
    u8 padc[8];
    void (*x14)(S_3CF0C0o *, s32, s128 *, f32 *);
} S_3CF0C0f;
typedef struct S_3CF0C0p {
    u8 pad0[0x28];
    s32 x28;
    s32 x2C;
    u8 pad30[0x10];
    s32 x40;
    u8 pad44[0xE8 - 0x44];
    s32 xE8;
    s32 xEC;
} S_3CF0C0p;

typedef struct {
    u8 pad0[0xF8];
    f32 xF8;
} Self_003D0850;
typedef struct {
    u8 pad0[0x2C];
    s32 w2C;
    u8 pad30[0x40 - 0x30];
    s32 w40;
    u8 pad44[0xBC - 0x44];
    s32 xBC[4];
    u8 padCC[0x130 - 0xCC];
    f32 x130;
} Obj_003D0850;
typedef struct {
    u8 pad0[32];
    u8 b20;
    u8 pad1[170 - 33];
    s16 hAA;
} Moby_003D0850;
typedef struct {
    void (*f0)(Moby_003D0850 *);
    void (*f4)(Moby_003D0850 *, f32, f32, f32);
    s32 (*f8)(Moby_003D0850 *);
} Vt_003D0850;

typedef struct {
    u8 pad0[0x68];
    u8 *vars;
} GalacticRangerTeleportMoby;
typedef struct {
    u8 pad0[0x491];
    u8 locked;
    u8 pad492[0x550 - 0x492];
    u8 *torso;
} GalacticRangerTeleportVars;

/* localdecomp:start func_L01_003C8DE8 */

extern s32 game_mode_in_cutscene(void);
extern void moby_set_state(CutsceneHiddenMoby *, s32, s32);

/* Update of a moby that is hidden during cutscenes: state 0 is shown, state 1 hidden. */
void hide_in_cutscene_update(CutsceneHiddenMoby *moby) {
    u8 state = moby->state;

    switch (state) {
    case 0:
        if (game_mode_in_cutscene() != 0) {
            moby->unk31 = 0;
            moby->unk34 |= 1;
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        if (game_mode_in_cutscene() == 0) {
            moby->unk31 = state;
            moby->unk34 &= ~1;
            moby_set_state(moby, 0, -1);
        }
        break;
    }
}
/* localdecomp:end func_L01_003C8DE8 */

/* localdecomp:start func_L01_003C8E90 */
/* Returns 0x560, probably the size of the Galactic Ranger's pvar block. */
int galactic_ranger_vars_size(void) {
    return 1376;
}
/* localdecomp:end func_L01_003C8E90 */

/* localdecomp:start func_L01_003C8E98 */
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
extern void moby_set_state(CutsceneHiddenMoby *, s32, s32);
extern s32 moby_state_entered(u8 *);
extern void controller_set_action_done(u8 *, s32);
extern void controller_retire(u8 *, s32);
extern void galactic_ranger_torso_follow(Moby *, int, int, int, float);
extern void func_L01_003CAC78(u8 *);
extern void galactic_ranger_hover(u8 *, u8 *);
extern void galactic_ranger_jets_draw(u8 *);
extern void galactic_ranger_jets_smoke(u8 *, u8 *);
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

/* Update of the Galactic Ranger's legs, which carry the torso moby (pvars +0x550). Each state
   plays a sequence on both: idling, walking, running, turning and shooting, jet-pack flight,
   throwing a charge, knockback and death. When the byte at pvars +0x490 is set it reports back
   to its owner (+0xB8) as sequences progress. */
void galactic_ranger_update(u8 *moby) {
    vu0_v4 throw_velocity;
    vu0_v4 throw_from;
    vu0_v4 to_target;
    vu0_v4 mtx[4];
    u8 *vars;
    u8 *walker;
    u8 *walker_aim;
    u8 *walker_throw;
    u8 *class_data;
    f32 *p;
    f32 sc;
    f32 up;
    s32 turning;
    s32 knock;
    s32 started;
    f32 f9;
    f32 f10;
    f32 f11;
    f32 f14;
    f32 f15;
    f32 f16;
    f32 f24;
    f32 f25;
    f32 yaw;

    galactic_ranger_take_damage(moby);
    vars = PTR(moby, 0x68);
    if (game_mode_current == 2 && U8(moby, 0x20) != 3) {
        S32(moby, 0x98) = 0;
        U16(moby, 0x34) = (U16(moby, 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        if (PTR(vars, 0x550) != 0) {
            U16(PTR(vars, 0x550), 0x34) |= 0x41;
            U16(PTR(vars, 0x550), 0x34) &= 0xEFFF;
            S32(PTR(vars, 0x550), 0x98) = 0;
            moby_sounds_stop(PTR(vars, 0x550), 1);
            class_sounds_stop(1, PTR(vars, 0x550));
        }
        return;
    }
    if (game_mode_in_cutscene() == 0 && U8(moby, 0x20) != 3) {
        class_data = PTR(moby, 0x24);
        U16(moby, 0x34) &= ~0x41;
        U16(moby, 0x34) |= U16(class_data, 0x44) & 0x1000;
        S32(moby, 0x98) = S32(class_data, 0x10);
        if (PTR(vars, 0x550) != 0) {
            U16(PTR(vars, 0x550), 0x34) &= ~0x41;
            U16(PTR(vars, 0x550), 0x34) |= U16(PTR(PTR(vars, 0x550), 0x24), 0x44) & 0x1000;
            S32(PTR(vars, 0x550), 0x98) = S32(PTR(PTR(vars, 0x550), 0x24), 0x10);
        }
    }
    switch (U8(moby, 0x20)) {
    case 0:
        S32(moby, 0x98) = 0;
        U16(moby, 0x34) = (U16(moby, 0x34) | 0x43) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        moby_set_state((CutsceneHiddenMoby *)moby, 1, -1);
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
            galactic_ranger_torso_follow((Moby *)moby, 0, 0, S32(vars, 0x47C), rand_range(0.75f, 1.0f));
        }
        if (U8(vars, 0x490) != 0 && (U8(moby, 0x60) & 2)) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 5:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            if (U8(vars, 0x559) != 0) {
                galactic_ranger_torso_follow((Moby *)moby, 0, 0, S32(vars, 0x47C), rand_range(0.75f, 1.0f));
            } else {
                galactic_ranger_torso_follow((Moby *)moby, 1, 0, S32(vars, 0x47C), rand_range(0.75f, 1.0f));
            }
        }
        if (U8(vars, 0x490) != 0 && (U8(moby, 0x60) & 2)) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 6:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            galactic_ranger_torso_follow((Moby *)moby, 5, 0, S32(vars, 0x47C), 1.0f);
        }
        if (U8(vars, 0x490) != 0 && (U8(moby, 0x60) & 2)) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 7:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            galactic_ranger_torso_follow((Moby *)moby, 0xA, 0, S32(vars, 0x47C), 1.0f);
        }
        if (U8(vars, 0x490) != 0 && (U8(moby, 0x60) & 2)) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 8:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            galactic_ranger_torso_follow((Moby *)moby, 4, 0, S32(vars, 0x47C), 1.0f);
        }
        if (U8(vars, 0x490) != 0 && (U8(moby, 0x60) & 2)) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 9:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            walker_set_params(moby, 0.0028000001f, 0.050000004f, 0.020106195f, 2.0106194f);
            galactic_ranger_torso_follow((Moby *)moby, 6, 0, S32(vars, 0x47C), 1.0f);
        }
        f9 = F32(vars, 0x240) / F32(vars, 0x1B8);
        if (f9 < 0.7f) {
            f9 = 0.7f;
        }
        F32(moby, 0x48) = F32(PTR(vars, 0x550), 0x48) = f9 * 1.1f;
        if (U8(vars, 0x490) != 0 && (U8(moby, 0x60) & 2)) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 10:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            walker_set_params(moby, 0.0096f, 0.15f, 0.020106195f, 2.0106194f);
            galactic_ranger_torso_follow((Moby *)moby, 7, 0, S32(vars, 0x47C), 1.0f);
        }
        f10 = F32(vars, 0x240) / F32(vars, 0x1B8);
        if (f10 < 0.7f) {
            f10 = 0.7f;
        }
        F32(moby, 0x48) = F32(PTR(vars, 0x550), 0x48) = f10 * 0.9f;
        if (U8(vars, 0x490) != 0 && (U8(moby, 0x60) & 2)) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 11:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            walker_set_params(moby, 0.0096f, 0.15f, 0.0050265486f, 0.50265485f);
            galactic_ranger_torso_follow((Moby *)moby, 6, 0, S32(vars, 0x47C), 1.0f);
        }
        walker = PTR(PTR(moby, 0xB8), 0x68);
        if (U8(vars, 0x558) == 0) {
            walker_step_in_place(moby);
        }
        angle_approach(moby + 0xF8, fast_atan2(F32(vars, 0x4A0) - F32(moby, 0x10), F32(vars, 0x4A4) - F32(moby, 0x14)), walker + 0x74, F32(vars, 0x1A4), F32(vars, 0x1A8), F32(vars, 0x1AC), 0);
        f11 = (F32(walker, 0x74) / F32(vars, 0x1AC)) * 6.0f;
        F32(PTR(vars, 0x550), 0x48) = f11;
        F32(moby, 0x48) = f11;
        if (U8(vars, 0x490) != 0 && (U8(moby, 0x60) & 2)) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 12:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            galactic_ranger_torso_follow((Moby *)moby, 2, 1, S32(vars, 0x47C), 1.0f);
        }
        if (U8(vars, 0x558) == 0) {
            walker_step_in_place(moby);
        }
        if (anim_frame_reached(PTR(vars, 0x550), 0.0f) != 0) {
            func_L01_003CAC78(moby);
        }
        if (U8(moby, 0x60) & 2) {
            F32(moby, 0x48) = rand_range_signed(0.0f, 0.25f) + 1.0f;
        }
        if (U8(vars, 0x490) != 0 && (U8(moby, 0x60) & 2)) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 14:
        if (moby_state_entered(moby) != 0) {
            walker_set_params(moby, 0.0096f, 0.15f, 0.0050265486f, 0.50265485f);
            F32(vars, 0x474) = F32(moby, 0xF8);
            F32(vars, 0x478) = 0.0f;
        }
        turning = 0;
        started = 0;
        controller_set_action_done(PTR(moby, 0xB8), 0);
        walker_aim = PTR(PTR(moby, 0xB8), 0x68);
        if (U8(vars, 0x558) == 0) {
            walker_step_in_place(moby);
        }
        F32(vars, 0x478) = angle_sub(fast_atan2(F32(vars, 0x4A0) - F32(moby, 0x10), F32(vars, 0x4A4) - F32(moby, 0x14)), F32(vars, 0x474));
        if (angle_between(fast_atan2(F32(vars, 0x4A0) - F32(moby, 0x10), F32(vars, 0x4A4) - F32(moby, 0x14)), F32(vars, 0x474)) > 1.0471976f) {
            turning = 1;
        }
        if (turning != 0) {
            F32(vars, 0x538) = angle_sub(fast_atan2(F32(vars, 0x4A0) - F32(moby, 0x10), F32(vars, 0x4A4) - F32(moby, 0x14)), F32(moby, 0xF8));
            if ((U8(PTR(vars, 0x550), 0x60) & 2) && U8(PTR(vars, 0x550), 0x43) != 0) {
                moby_anim_blend((Moby *)PTR(vars, 0x550), 0, 0, S32(vars, 0x47C));
            }
            F32(PTR(vars, 0x550), 0x48) = 1.0f;
        } else {
            F32(vars, 0x538) = F32(vars, 0x478);
            if (U8(PTR(vars, 0x550), 0x43) != 2 || anim_frame_reached(PTR(vars, 0x550), 6.0f) != 0) {
                moby_anim_blend((Moby *)PTR(vars, 0x550), 2, 0, S32(vars, 0x47C));
                started = 1;
            }
            F32(PTR(vars, 0x550), 0x48) = 0.5f;
        }
        if (turning != 0) {
            if (U8(moby, 0x43) != 6) {
                moby_anim_blend((Moby *)moby, 6, 0, S32(vars, 0x47C));
            }
            if (angle_between(F32(moby, 0xF8), fast_atan2(F32(vars, 0x4A0) - F32(moby, 0x10), F32(vars, 0x4A4) - F32(moby, 0x14))) > 0.08726646f) {
                angle_approach(moby + 0xF8, fast_atan2(F32(vars, 0x4A0) - F32(moby, 0x10), F32(vars, 0x4A4) - F32(moby, 0x14)), walker_aim + 0x74, F32(vars, 0x1A4), F32(vars, 0x1A8), F32(vars, 0x1AC), 0);
            } else {
                F32(vars, 0x474) = F32(moby, 0xF8);
            }
            f14 = (F32(walker_aim, 0x74) / F32(vars, 0x1AC)) * 6.0f;
        } else {
            if (U8(moby, 0x43) != 2 || anim_frame_reached(moby, 6.0f) != 0) {
                moby_anim_blend((Moby *)moby, 2, U8(PTR(vars, 0x550), 0x41), S32(vars, 0x47C));
                started = 1;
            }
            f14 = F32(PTR(vars, 0x550), 0x48);
        }
        F32(moby, 0x48) = f14;
        if (turning == 0 && anim_frame_reached(PTR(vars, 0x550), 0.0f) != 0) {
            func_L01_003CAC78(moby);
        }
        if (U8(moby, 0x43) != 2 && (U8(moby, 0x60) & 2)) {
            F32(moby, 0x48) = rand_range_signed(0.0f, 0.25f) + 1.0f;
        }
        if (U8(vars, 0x490) != 0 && (U8(moby, 0x43) != 2 || started != 0)) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 15:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            walker_set_params(moby, 0.0096f, 0.15f, 0.0050265486f, 0.50265485f);
            galactic_ranger_torso_follow((Moby *)moby, 9, 0, S32(vars, 0x47C), 1.0f);
            vec_scale((f32 *)(vars + 0x230), moby + 0xC0, (level_current == 1 && S16(PTR(moby, 0xB8), 0xB2) == 0x1A) ? 0.24000001f : 0.16000001f);
            F32(vars, 0x238) = (level_current == 1 && S16(PTR(moby, 0xB8), 0xB2) == 0x1A) ? 0.66f : 0.6f;
            S32(vars, 0x268) = -1;
            qzero(vars + 0x1E0);
            S32(vars, 0x220) = 0;
            S32(vars, 0x218) = 0;
            S32(vars, 0x21C) = 0;
        }
        f15 = F32(vars, 0x238) - 0.012f;
        F32(vars, 0x238) = f15;
        F32(vars, 0x230) *= 0.99f;
        F32(vars, 0x234) *= 0.99f;
        if (f15 < -0.8000001f) {
            F32(vars, 0x238) = -0.8000001f;
        }
        if (F32(moby, 0x18) < F32(PTR(PTR(PTR(moby, 0xB8), 0xB8), 0x68), 0x88)) {
            moby_set_state((CutsceneHiddenMoby *)moby, 0x1C, -1);
        }
        if (walker_jump_step(moby, 10.0f, 17.0f, 22.0f) != 0) {
            F32(moby, 0x48) = 1.0f;
            if (U8(vars, 0x558) == 0) {
                walker_step_in_place(moby);
            }
            if (U8(vars, 0x490) != 0) {
                controller_set_action_done(PTR(moby, 0xB8), 1);
            }
        }
        break;
    case 16:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            F32(vars, 0x484) += rand_range(-0.08726646f, 0.08726646f);
            F32(vars, 0x230) = fast_cos(F32(vars, 0x484)) * 0.20000002f;
            f16 = fast_sin(F32(vars, 0x484)) * 0.20000002f;
            S32(vars, 0x220) = 0;
            S32(vars, 0x218) = 0;
            qzero(vars + 0x1E0);
            S32(vars, 0x21C) = 0;
            F32(vars, 0x234) = f16;
            F32(vars, 0x238) = 0.16000001f;
            S32(vars, 0x268) = -1;
            galactic_ranger_torso_follow((Moby *)moby, 0xE, 2, S32(vars, 0x47C), 1.0f);
        }
        galactic_ranger_hover(moby, vars);
        if (U8(vars, 0x490) != 0 && anim_frame_reached(moby, 10.0f) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 17:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            galactic_ranger_torso_follow((Moby *)moby, 0xF, 0, S32(vars, 0x47C), 1.0f);
        }
        galactic_ranger_hover(moby, vars);
        if (U8(vars, 0x490) != 0 && (U8(moby, 0x60) & 2)) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 18:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            S32(vars, 0x554) = 0;
            galactic_ranger_torso_follow((Moby *)moby, 0x10, 0, S32(vars, 0x47C), rand_range(0.5f, 0.6f));
        }
        galactic_ranger_hover(moby, vars);
        if (moby_anim_frame_number(moby) > 8.0f) {
            draw_callback_add(galactic_ranger_jets_draw, moby);
            S32(vars, 0x554) += 1;
        }
        galactic_ranger_jets_smoke(moby, vars);
        if (U8(vars, 0x490) != 0 && anim_frame_reached(moby, 16.0f) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 19:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            galactic_ranger_torso_follow((Moby *)moby, 0x11, 0, S32(vars, 0x47C), 1.0f);
        }
        galactic_ranger_hover(moby, vars);
        draw_callback_add(galactic_ranger_jets_draw, moby);
        galactic_ranger_jets_smoke(moby, vars);
        break;
    case 20:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            S32(vars, 0x554) = 0;
            S32(vars, 0x1C8) &= ~1;
            galactic_ranger_torso_follow((Moby *)moby, 0x12, 0, S32(vars, 0x47C), 1.0f);
        }
        if (U8(vars, 0x558) == 0) {
            walker_step_in_place(moby);
        }
        draw_callback_add(galactic_ranger_jets_draw, moby);
        S32(vars, 0x554) += 1;
        galactic_ranger_jets_smoke(moby, vars);
        if (U8(vars, 0x490) != 0 && anim_frame_reached(moby, 11.0f) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 21:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            galactic_ranger_torso_follow((Moby *)moby, 0xB, 0, S32(vars, 0x47C), 1.0f);
        }
        if (U8(vars, 0x490) != 0 && anim_frame_reached(moby, 7.0f) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 22:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            galactic_ranger_torso_follow((Moby *)moby, 0xC, 0, S32(vars, 0x47C), 1.0f);
        }
        if (U8(vars, 0x490) != 0 && (U8(moby, 0x60) & 2)) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 23:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            galactic_ranger_torso_follow((Moby *)moby, 0xD, 0, S32(vars, 0x47C), 1.0f);
        }
        if (U8(vars, 0x490) != 0 && anim_frame_reached(moby, 7.0f) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 24:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            if (U8(moby, 0xBC) == 0) {
                walker_set_params(moby, 0.0096f, 0.15f, 0.0050265486f, 0.50265485f);
                galactic_ranger_torso_follow((Moby *)moby, 6, 0, S32(vars, 0x47C), 1.0f);
            } else {
                galactic_ranger_torso_follow((Moby *)moby, 3, 0, S32(vars, 0x47C), 1.0f);
            }
        }
        if (U8(moby, 0xBC) == 0) {
            walker_throw = PTR(PTR(moby, 0xB8), 0x68);
            if (U8(vars, 0x558) == 0) {
                walker_step_in_place(moby);
            }
            angle_approach(moby + 0xF8, fast_atan2(F32(vars, 0x4A0) - F32(moby, 0x10), F32(vars, 0x4A4) - F32(moby, 0x14)), walker_throw + 0x74, F32(vars, 0x1A4), F32(vars, 0x1A8), F32(vars, 0x1AC), 0);
            f24 = (F32(walker_throw, 0x74) / F32(vars, 0x1AC)) * 6.0f;
            F32(PTR(vars, 0x550), 0x48) = f24;
            F32(moby, 0x48) = f24;
            if (angle_between(F32(moby, 0xF8), fast_atan2(F32(vars, 0x4A0) - F32(moby, 0x10), F32(vars, 0x4A4) - F32(moby, 0x14))) <= 0.034906585f) {
                U8(moby, 0xBC) = 1;
                moby_set_state((CutsceneHiddenMoby *)moby, 0x18, -1);
            }
        } else {
            if (anim_frame_reached(moby, 15.0f) != 0) {
                moby_point_position(PTR(vars, 0x550), 1, &throw_from.x);
                vec_sub_ba(&to_target, vars + 0x4A0, moby + 0x10);
                vec_set_length(&throw_velocity, &to_target, 0.36f);
                throw_velocity.z = ballistic_launch_vz(&throw_from, vars + 0x4A0, 0, 0.36f, -0.0044f);
                nitro_charge_spawn(&throw_from, &throw_velocity, 0, 0, 1);
            }
            if (U8(moby, 0x60) & 2) {
                controller_set_action_done(PTR(moby, 0xB8), 1);
            }
        }
        break;
    case 25:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            galactic_ranger_torso_follow((Moby *)moby, 0x13, 0, S32(vars, 0x47C), 1.0f);
            S32(vars, 0x55C) = frame_counter + rand_int(0xC, 0x19);
        } else {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        if (S32(vars, 0x55C) < frame_counter) {
            moby_joint_matrix(PTR(vars, 0x550), 0, mtx);
            vec_scale(&throw_velocity.x, &mtx[1], 0.2f);
            vec_add_ab(&throw_velocity, &throw_velocity, &mtx[3]);
            f25 = rand_range(0.15f, 0.3f);
            explosion_spawn(&throw_velocity, f25, 0, rand_int(0, 1), 2, 0, (func_0013D3E0() & 2) >> 1, 2, 0, 0.0f, 0.0f, 0.0f, 0, 0, 0, 0, 0, 0, 0, 0, 0xF78E38, 0xF76300, 0xFF7F40, 0xFF2000, 0xFF8F00, 0xFF6430, 0x7FFFA060, 0x280000FF, 0x3064FF, 0);
            S32(vars, 0x55C) = frame_counter + rand_int(5, 0x15);
        }
        break;
    case 26:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            galactic_ranger_torso_follow((Moby *)moby, 0x14, 0, S32(vars, 0x47C), 1.0f);
        } else {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        Q128(moby, 0x10) = Q128(PTR(moby, 0xB8), 0x10);
        Q128(moby, 0xF0) = Q128(PTR(moby, 0xB8), 0xF0);
        break;
    case 27:
        if (moby_state_entered(moby) != 0) {
            controller_set_action_done(PTR(moby, 0xB8), 0);
            if (PTR(vars, 0x550) != 0) {
                moby_anim_blend((Moby *)PTR(vars, 0x550), U8(moby, 0x43), U8(moby, 0x41), S32(vars, 0x47C));
            }
        }
        knock = enemy_knockback_update(moby, vars + 0xD0);
        if ((knock & 1) || F32(vars, 0x30) <= 0.0f) {
            moby_set_state((CutsceneHiddenMoby *)moby, 0x1C, -1);
        } else if (knock & 2) {
            controller_set_action_done(PTR(moby, 0xB8), 1);
        }
        break;
    case 28:
        func_L01_00451FE0(moby, 0xF, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        func_L01_00451FE0(PTR(vars, 0x550), 0xF, zero_vector, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        moby_play_sound(5, 0, PTR(vars, 0x550));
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
/* localdecomp:end func_L01_003C8E98 */

/* localdecomp:start func_L01_003CA630 */
extern s32 controller_spawn_actor(s32);
extern s32 galactic_ranger_init(u8 *, u8 *);

/* Gets a Galactic Ranger moby for a spawner (`controller_spawn_actor`), sets it up and returns it. */
s32 galactic_ranger_spawn(s32 spawner) {
    s32 moby = controller_spawn_actor(spawner);
    galactic_ranger_init((u8 *)moby, (u8 *)spawner);
    return moby;
}
/* localdecomp:end func_L01_003CA630 */

/* localdecomp:start func_L01_003CA670 */
extern void moby_set_state(CutsceneHiddenMoby *, s32, s32);
extern void moby_remove(s32);
extern void joint_layer_reset(u8 *, u8 *);
extern void controller_release_actor(u8 *);

/* Retires a Galactic Ranger: removes its torso, resets its joint layer, sets state 1 and hands
   it back to its spawner (`controller_release_actor`). */
void galactic_ranger_retire(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 104);
    if (*(s32 *)(vars + 1360) != 0) {
        moby_remove(*(s32 *)(vars + 1360));
        *(s32 *)(vars + 1360) = 0;
    }
    joint_layer_reset(moby, vars + 1232);
    ((void (*)(u8 *, s32, s32))moby_set_state)(moby, 1, -1);
    controller_release_actor(moby);
}
/* localdecomp:end func_L01_003CA670 */

/* localdecomp:start func_L01_003CA6D8 */
typedef int u128_3CA6D8 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x30]; f32 health; s16 max_health; u8 pad36[2]; u8 b38, b39; u8 pad3A[5]; u8 b3F; f32 f40;
    u8 pad44[0x14]; u8 b58; u8 pad59; u8 b5A; u8 pad5B[0x85];
    u8 bE0, bE1, bE2; u8 padE3[3]; u8 bE6; u8 padE7[9];
    f32 fF0, fF4, fF8, fFC, f100, f104; s16 h108; u8 pad10A[2]; f32 f10C; u8 pad110[8];
    u8 b118, b119; u8 pad11A[0x28]; u8 b142, b143; u8 pad144[3]; u8 b147, b148, b149, b14A, b14B; u8 pad14C[0x44];
    f32 f190, f194, f198, f19C, f1A0; u8 pad1A4[0x18]; f32 f1BC, f1C0, f1C4; u8 pad1C8[0x2E8];
    u128_3CA6D8 home_pos, home_rot; u8 pad4D0[0x80]; s32 torso;
} GalacticRangerVars;
typedef struct { u8 pad0[0x7A]; s16 h7A; } GalacticRangerSpawnerVars;
typedef struct { u8 pad0[0x10]; s32 w10; u8 pad14[0x30]; u16 h44; } GalacticRangerClassData;
extern s32 level_current;
extern f32 challenge_health_scale_alt;
extern u8 annihilation_alt_scale_flag[];
extern f32 challenge_health_scales[];
extern s32 challenge_mode_active(void);
extern void fill_words(void *, s32, s32);
extern void moby_follow_parent(void *, void *);
extern u8 *moby_spawn(s32, s32);
extern void moby_update_bounds(void *);

/* Sets up a Galactic Ranger from its spawner: collision, tuning values, health (from the
   spawner's +0x7A, scaled in challenge mode, or 30), home position and angles, and the torso
   moby (class 0x19C1) if it has none, then sets state 2. Returns 0 without doing anything when
   the moby's state is already 2 or more. */
s32 galactic_ranger_init(u8 *moby, u8 *spawner) {
    GalacticRangerVars *vars;
    GalacticRangerClassData *class_data;
    GalacticRangerSpawnerVars *spawner_vars;
    s32 spawn_health;
    s32 a;
    f32 health;
    u16 fl;
    s32 scaled_health;
    f32 k15;
    f32 k02;


    if (moby[0x20] >= 2 || moby == 0) {
        return 0;
    }
    spawner_vars = *(GalacticRangerSpawnerVars **)(spawner + 0x68);
    fl = *(u16 *)(moby + 0x34) & 0xFFBC;
    class_data = *(GalacticRangerClassData **)(moby + 0x24);
    *(u16 *)(moby + 0x34) = fl;
    vars = *(GalacticRangerVars **)(moby + 0x68);
    *(u16 *)(moby + 0x34) = fl | (class_data->h44 & 0x1000);
    *(s32 *)(moby + 0x98) = class_data->w10;
    vars->h108 = 0;
    vars->b118 = 0xFF;
    vars->bE1 = 8;
    vars->bE2 = 8;
    vars->f100 = 0.5f;
    vars->b147 = 1;
    vars->b148 = 0;
    vars->b149 = 0;
    vars->b14A = 0;
    vars->bE0 = 0x1B;
    vars->fF4 = 0.010000001f;
    k15 = 0.15f;
    k02 = 0.020000001f;
    vars->bE6 = 8;
    vars->f104 = 0.5f;
    vars->f10C = k15;
    vars->fF8 = 0.014f;
    vars->fF0 = k02;
    vars->fFC = 0.00080000004f;
    vars->b14B = 0xFF;
    vars->b142 = 6;
    vars->b143 = 0x10;
    vars->b119 = 1;
    vars->f190 = 0.4f;
    vars->f194 = 0.3f;
    vars->f198 = 2.2f;
    vars->f19C = 2.0f;
    vars->f1A0 = 1.5707964f;
    vars->f1C0 = 3.1415927f;
    vars->f1BC = 0.00392f;
    vars->f1C4 = 2.0f;
    if (level_current == 4) {
        a = *(s16 *)(moby + 0xB2);
        if (a == 0x20 || (u16)(*(u16 *)(moby + 0xB2) - 0x22B) < 7 || a == 0x4ED) {
            vars->f190 = 0.78f;
        }
    }
    vars->b38 = 1;
    vars->f40 = 0.5f;
    vars->b39 = 0;
    vars->b3F = 0;
    spawn_health = spawner_vars->h7A;
    if (spawn_health != -1) {
        health = (f32)spawn_health;
        if (challenge_mode_active() != 0) {
            scaled_health = (s32)(health * ((level_current == 7 && annihilation_alt_scale_flag[0] != 0) ? challenge_health_scale_alt : challenge_health_scales[level_current]));
        } else {
            scaled_health = (s32)health;
        }
        vars->max_health = scaled_health;
    } else if (vars->max_health == 0 || vars->health <= 0.0f) {
        if (challenge_mode_active() != 0) {
            vars->max_health = (s32)(((level_current == 7 && annihilation_alt_scale_flag[0] != 0) ? challenge_health_scale_alt : challenge_health_scales[level_current]) * 30.0f);
        } else {
            vars->max_health = 0x1E;
        }
    }
    vars->b58 = 0x14;
    vars->b5A = 0xE;
    vars->health = (f32)vars->max_health;
    vars->home_pos = *(u128_3CA6D8 *)(moby + 0x10);
    vars->home_rot = *(u128_3CA6D8 *)(moby + 0xF0);
    fill_words((u8 *)vars + 0x4D0, 0, 0x80);
    if (vars->torso == 0) {
        u8 *p = moby_spawn(0x19C1, 0x80);
        vars->torso = (s32)p;
        moby_follow_parent(p, moby);
    }
    ((void (*)(u8 *, s32, s32))moby_set_state)(moby, 2, -1);
    moby_update_bounds(moby);
    return 1;
}
/* localdecomp:end func_L01_003CA6D8 */

/* localdecomp:start func_L01_003CAA80 */
extern u8 camera_transform[];
extern s32 func_L01_00452FB0(u8 *, u8 *, s32, s32, s32);
extern void moby_attach_to_joint(u8 *, u8 *, s32, s32);
extern f32 vec_distance_squared(u8 *, u8 *);
extern void moby_ground_probe(u8 *);
extern void joint_layer_drive(u8 *, u8 *, s32, f32, f32);

/* Per-frame damage handling for the Galactic Ranger: takes hits (or, while its owner's owner has
   pvar +0x94 set, discards them), keeps the torso attached, probes the ground under legs and
   torso when they are drawn and within 24 units of `camera_transform`, and drives its joint layer.
   Does nothing in state 0. */
void galactic_ranger_take_damage(u8 *moby) {
    u8 *owner_vars = 0;
    u8 *vars;
    if (*(u8 *)(moby + 0x20) != 0) {
        u8 *owner_owner = *(u8 **)(*(u8 **)(moby + 0xB8) + 0xB8);
        vars = *(u8 **)(moby + 0x68);
        if (owner_owner != 0) {
            owner_vars = *(u8 **)(owner_owner + 0x68);
        }
        if (owner_vars == 0 || *(u8 *)(owner_vars + 0x94) == 0) {
            if (func_L01_00452FB0(moby, vars + 0xD0, 0, 1, 0) != 0) {
                *(s16 *)(vars + 0x36) = 0x4B;
            }
        } else {
            *(u8 *)(moby + 0xA8) = 0xFF;
        }
        if (*(u8 **)(vars + 0x550) != 0) {
            *(long *)(*(u8 **)(vars + 0x550) + 0x38) = *(long *)(moby + 0x38);
            moby_attach_to_joint(moby, *(u8 **)(vars + 0x550), 0, 0);
            if (*(u8 *)(*(u8 **)(vars + 0x550) + 0x31) != 0 && vec_distance_squared(camera_transform, *(u8 **)(vars + 0x550) + 0x10) < 576.0f) {
                moby_ground_probe(*(u8 **)(vars + 0x550));
                *(u8 *)(*(u8 **)(vars + 0x550) + 0x6F) = 0x16;
            }
        }
        if (*(u8 *)(moby + 0x31) != 0 && vec_distance_squared(camera_transform, moby + 0x10) < 576.0f) {
            moby_ground_probe(moby);
            *(u8 *)(moby + 0x6F) = 0x16;
        }
        joint_layer_drive(moby, vars + 0x4D0, 0, 0.0432f, 0.43200004f);
    }
}
/* localdecomp:end func_L01_003CAA80 */

/* localdecomp:start func_L01_003CABE8 */



extern void moby_anim_blend(Moby *, int, int, int);

/* Blends the legs to a sequence at the given speed, and the torso with them, unless the legs
   already play it. */
void galactic_ranger_torso_follow(Moby *m, int anim, int keyframe, int ticks, float speed) {
    Vars *vars = m->vars;

    if (m->anim != anim) {
        moby_anim_blend(m, anim, keyframe, ticks);
        m->animSpeed = speed;
        if (vars->torso != 0) {
            moby_anim_blend(vars->torso, anim, keyframe, ticks);
            vars->torso->animSpeed = speed;
        }
    }
}
/* localdecomp:end func_L01_003CABE8 */

/* localdecomp:start func_L01_003CAC78 */
#include "vu0.h"
extern u8 zero_vector[8];
extern void moby_point_position_003CAC78(s32, s32, void *);
extern f32 rand_range(f32, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 angle_sub(f32, f32);
extern f32 vec_length_xy(void *);
extern void dir_from_angles(void *, f32, f32, f32);
extern f32 rand_range_signed(f32, f32);
extern void galactic_ranger_shot_spawn(void *, void *, void *, u32, u32, u32, u32, f32, f32);
extern void particle_spawn_ember(void *, void *, s32, s32, u32, s32, f32, f32, f32, f32, f32);

/* Fires from the torso at the point in pvars +0x4A0, limited to 25 degrees either side of the
   facing, and spawns a muzzle spark. A random draw against the owner's pvar +0x84 picks an
   accurate shot or one at a point jittered by up to 0.2 on each axis. */
void func_L01_003CAC78(u8 *moby) {
    vu0_v4 muzzle, target, aim;
    u8 *vars;
    u8 *owner_vars;
    f32 r;

    vars = *(u8 **)(moby + 0x68);
    owner_vars = *(u8 **)(*(u8 **)(*(u8 **)(moby + 0xB8) + 0xB8) + 0x68);
    *(vu0_q *)&target = *(vu0_q *)(vars + 0x4A0);
    moby_point_position_003CAC78(*(s32 *)(vars + 0x550), 0, &muzzle);
    r = rand_range(0.0f, 1.0f);
    if (r <= *(f32 *)(owner_vars + 0x84)) {
        f32 ang, h;
        vec_sub_ab(&aim, &target, &muzzle);
        ang = angle_sub(fast_atan2(aim.x, aim.y), angle_add(*(f32 *)(vars + 0x518), *(f32 *)(moby + 0xF8)));
        h = fast_atan2(vec_length_xy(&aim), aim.z);
        if (0.4363323152065277f < ang) {
            ang = 0.4363323152065277f;
        } else if (ang < -0.4363323152065277f) {
            ang = -0.4363323152065277f;
        }
        dir_from_angles(&aim, 1.0f, angle_add(angle_add(*(f32 *)(vars + 0x518), *(f32 *)(moby + 0xF8)), ang), h);
        galactic_ranger_shot_spawn(moby, &muzzle, &aim, 0x60FF1010, 0x60DDDDDD, 0x7F1010, 0xFF1010, *(f32 *)(owner_vars + 0x80), 0.6499999761581421f);
    } else {
        f32 ang, h;
        target.x += rand_range_signed(0.0f, 0.2f);
        target.y += rand_range_signed(0.0f, 0.2f);
        target.z += rand_range_signed(0.0f, 0.2f);
        vec_sub_ab(&aim, &target, &muzzle);
        ang = angle_sub(fast_atan2(aim.x, aim.y), angle_add(*(f32 *)(vars + 0x518), *(f32 *)(moby + 0xF8)));
        h = fast_atan2(vec_length_xy(&aim), aim.z);
        if (0.4363323152065277f < ang) {
            ang = 0.4363323152065277f;
        } else if (ang < -0.4363323152065277f) {
            ang = -0.4363323152065277f;
        }
        dir_from_angles(&aim, 1.0f, angle_add(angle_add(*(f32 *)(vars + 0x518), *(f32 *)(moby + 0xF8)), ang), h);
        galactic_ranger_shot_spawn(moby, &muzzle, &aim, 0x60FF1010, 0x60DDDDDD, 0x7F1010, 0xFF1010, 0.0f, 0.6499999761581421f);
    }
    particle_spawn_ember(&muzzle, zero_vector, 0x11, 0x50, 0xFF1010, 0, rand_range(8.0f, 10.0f) * 0.25f * 210000.0f, 600.0f, 0.949999988079071f, 0.0f, 0.0f);
}
/* localdecomp:end func_L01_003CAC78 */

/* localdecomp:start func_L01_003CB000 */
extern void moby_change_state(u8 *, s32, s32);

/* Orders state 4: sequence 0 at a random speed. Stores report (pvars +0x490) and blend_ticks
   (+0x47C) and returns 1 if the state changed; does nothing and returns 0 once the ranger is
   locked (+0x491). */
s32 galactic_ranger_order_idle(u8 *moby, s32 report, s32 blend_ticks) {
    u8 *vars = *(u8 **)(moby + 104);
    u8 old_state = moby[32];
    if (vars[1169] != 0) return 0;
    vars[1168] = report;
    *(s32 *)(vars + 1148) = blend_ticks;
    moby_change_state(moby, 4, -1);
    return moby[32] != old_state;
}
/* localdecomp:end func_L01_003CB000 */

/* localdecomp:start func_L01_003CB060 */
extern void moby_change_state(u8 *, s32, s32);

/* Orders state 5: sequence 0 or 1, by pvars +0x559, at a random speed. Stores report (pvars
   +0x490) and blend_ticks (+0x47C) and returns 1 if the state changed; does nothing and returns
   0 once the ranger is locked (+0x491). */
s32 galactic_ranger_order_idle_variant(u8 *moby, s32 report, s32 blend_ticks) {
    u8 *vars = *(u8 **)(moby + 104);
    u8 old_state = moby[32];
    if (vars[1169] != 0) return 0;
    vars[1168] = report;
    *(s32 *)(vars + 1148) = blend_ticks;
    moby_change_state(moby, 5, -1);
    return moby[32] != old_state;
}
/* localdecomp:end func_L01_003CB060 */

/* localdecomp:start func_L01_003CB0C0 */
extern void moby_change_state(u8 *, s32, s32);

/* Orders state 6: plays sequence 5. Stores report (pvars +0x490) and blend_ticks (+0x47C) and
   returns 1 if the state changed; does nothing and returns 0 once the ranger is locked (+0x491). */
s32 galactic_ranger_order_play_seq_5(u8 *moby, s32 report, s32 blend_ticks) {
    u8 *vars = *(u8 **)(moby + 104);
    u8 old_state = moby[32];
    if (vars[1169] != 0) return 0;
    vars[1168] = report;
    *(s32 *)(vars + 1148) = blend_ticks;
    moby_change_state(moby, 6, -1);
    return moby[32] != old_state;
}
/* localdecomp:end func_L01_003CB0C0 */

/* localdecomp:start func_L01_003CB120 */
extern void moby_change_state(u8 *, s32, s32);

/* Orders state 7: plays sequence 10. Stores report (pvars +0x490) and blend_ticks (+0x47C) and
   returns 1 if the state changed; does nothing and returns 0 once the ranger is locked (+0x491). */
s32 galactic_ranger_order_play_seq_10(u8 *moby, s32 report, s32 blend_ticks) {
    u8 *vars = *(u8 **)(moby + 104);
    u8 old_state = moby[32];
    if (vars[1169] != 0) return 0;
    vars[1168] = report;
    *(s32 *)(vars + 1148) = blend_ticks;
    moby_change_state(moby, 7, -1);
    return moby[32] != old_state;
}
/* localdecomp:end func_L01_003CB120 */

/* localdecomp:start func_L01_003CB180 */
extern void moby_change_state(u8 *, s32, s32);

/* Orders state 8: plays sequence 4. Stores report (pvars +0x490) and blend_ticks (+0x47C) and
   returns 1 if the state changed; does nothing and returns 0 once the ranger is locked (+0x491). */
s32 galactic_ranger_order_play_seq_4(u8 *moby, s32 report, s32 blend_ticks) {
    u8 *vars = *(u8 **)(moby + 104);
    u8 old_state = moby[32];
    if (vars[1169] != 0) return 0;
    vars[1168] = report;
    *(s32 *)(vars + 1148) = blend_ticks;
    moby_change_state(moby, 8, -1);
    return moby[32] != old_state;
}
/* localdecomp:end func_L01_003CB180 */

/* localdecomp:start func_L01_003CB1E0 */
extern void moby_change_state(u8 *, s32, s32);

/* Orders state 9: walking (the slower walker settings, sequence 6). Stores report (pvars +0x490)
   and blend_ticks (+0x47C) and returns 1 if the state changed; does nothing and returns 0 once
   the ranger is locked (+0x491). */
s32 galactic_ranger_order_walk(u8 *moby, s32 report, s32 blend_ticks) {
    u8 *vars = *(u8 **)(moby + 104);
    u8 old_state = moby[32];
    if (vars[1169] != 0) return 0;
    vars[1168] = report;
    *(s32 *)(vars + 1148) = blend_ticks;
    moby_change_state(moby, 9, -1);
    return moby[32] != old_state;
}
/* localdecomp:end func_L01_003CB1E0 */

/* localdecomp:start func_L01_003CB240 */
extern void moby_change_state(u8 *, s32, s32);

/* Orders state 10: running (the faster walker settings, sequence 7). Stores report (pvars
   +0x490) and blend_ticks (+0x47C) and returns 1 if the state changed; does nothing and returns
   0 once the ranger is locked (+0x491). */
s32 galactic_ranger_order_run(u8 *moby, s32 report, s32 blend_ticks) {
    u8 *vars = *(u8 **)(moby + 104);
    u8 old_state = moby[32];
    if (vars[1169] != 0) return 0;
    vars[1168] = report;
    *(s32 *)(vars + 1148) = blend_ticks;
    moby_change_state(moby, 10, -1);
    return moby[32] != old_state;
}
/* localdecomp:end func_L01_003CB240 */

/* localdecomp:start func_L01_003CB2A0 */
extern void moby_change_state(u8 *, s32, s32);

/* Orders state 11: turns on the spot towards the target point. Stores report (pvars +0x490) and
   blend_ticks (+0x47C) and returns 1 if the state changed; does nothing and returns 0 once the
   ranger is locked (+0x491). */
s32 galactic_ranger_order_turn(u8 *moby, s32 report, s32 blend_ticks) {
    u8 *vars = *(u8 **)(moby + 104);
    u8 old_state = moby[32];
    if (vars[1169] != 0) return 0;
    vars[1168] = report;
    *(s32 *)(vars + 1148) = blend_ticks;
    moby_change_state(moby, 11, -1);
    return moby[32] != old_state;
}
/* localdecomp:end func_L01_003CB2A0 */

/* localdecomp:start func_L01_003CB300 */
extern void moby_change_state(u8 *, s32, s32);

/* Orders state 12: shoots in place (sequence 2). Stores report (pvars +0x490) and blend_ticks
   (+0x47C) and returns 1 if the state changed; does nothing and returns 0 once the ranger is
   locked (+0x491). */
s32 galactic_ranger_order_shoot(u8 *moby, s32 report, s32 blend_ticks) {
    u8 *vars = *(u8 **)(moby + 104);
    u8 old_state = moby[32];
    if (vars[1169] != 0) return 0;
    vars[1168] = report;
    *(s32 *)(vars + 1148) = blend_ticks;
    moby_change_state(moby, 12, -1);
    return moby[32] != old_state;
}
/* localdecomp:end func_L01_003CB300 */

/* localdecomp:start func_L01_003CB360 */
extern void moby_change_state(u8 *, s32, s32);

/* Orders state 14: turns to the target point and shoots. Stores report (pvars +0x490) and
   blend_ticks (+0x47C) and returns 1 if the state changed; does nothing and returns 0 once the
   ranger is locked (+0x491). */
s32 galactic_ranger_order_aim_and_shoot(u8 *moby, s32 report, s32 blend_ticks) {
    u8 *vars = *(u8 **)(moby + 104);
    u8 old_state = moby[32];
    if (vars[1169] != 0) return 0;
    vars[1168] = report;
    *(s32 *)(vars + 1148) = blend_ticks;
    moby_change_state(moby, 14, -1);
    return moby[32] != old_state;
}
/* localdecomp:end func_L01_003CB360 */

/* localdecomp:start func_L01_003CB3C0 */
extern void moby_change_state(u8 *, s32, s32);

/* Orders state 15: falling under gravity with a drifting start velocity; it dies if it drops
   below the height its owner gives. Stores report (pvars +0x490) and blend_ticks (+0x47C) and
   returns 1 if the state changed; does nothing and returns 0 once the ranger is locked (+0x491). */
s32 galactic_ranger_order_fall(u8 *moby, s32 report, s32 blend_ticks) {
    u8 *vars = *(u8 **)(moby + 104);
    u8 old_state = moby[32];
    if (vars[1169] != 0) return 0;
    vars[1168] = report;
    *(s32 *)(vars + 1148) = blend_ticks;
    moby_change_state(moby, 15, -1);
    return moby[32] != old_state;
}
/* localdecomp:end func_L01_003CB3C0 */

/* localdecomp:start func_L01_003CB420 */
extern void moby_change_state(u8 *, s32, s32);

/* Orders state 16: drifts off in a random direction (sequence 14). Stores report (pvars +0x490)
   and blend_ticks (+0x47C) and returns 1 if the state changed; does nothing and returns 0 once
   the ranger is locked (+0x491). */
s32 galactic_ranger_order_take_off(u8 *moby, s32 report, s32 blend_ticks) {
    u8 *vars = *(u8 **)(moby + 104);
    u8 old_state = moby[32];
    if (vars[1169] != 0) return 0;
    vars[1168] = report;
    *(s32 *)(vars + 1148) = blend_ticks;
    moby_change_state(moby, 16, -1);
    return moby[32] != old_state;
}
/* localdecomp:end func_L01_003CB420 */

/* localdecomp:start func_L01_003CB480 */
extern void moby_change_state(u8 *, s32, s32);

/* Orders state 17: hover flight with sequence 15. Stores report (pvars +0x490) and blend_ticks
   (+0x47C) and returns 1 if the state changed; does nothing and returns 0 once the ranger is
   locked (+0x491). */
s32 galactic_ranger_order_hover(u8 *moby, s32 report, s32 blend_ticks) {
    u8 *vars = *(u8 **)(moby + 104);
    u8 old_state = moby[32];
    if (vars[1169] != 0) return 0;
    vars[1168] = report;
    *(s32 *)(vars + 1148) = blend_ticks;
    moby_change_state(moby, 17, -1);
    return moby[32] != old_state;
}
/* localdecomp:end func_L01_003CB480 */

/* localdecomp:start func_L01_003CB4E0 */
extern void moby_change_state(u8 *, s32, s32);

/* Orders state 18: hover flight with jet flames (sequence 16). Stores report (pvars +0x490) and
   blend_ticks (+0x47C) and returns 1 if the state changed; does nothing and returns 0 once the
   ranger is locked (+0x491). */
s32 galactic_ranger_order_ignite_jets(u8 *moby, s32 report, s32 blend_ticks) {
    u8 *vars = *(u8 **)(moby + 104);
    u8 old_state = moby[32];
    if (vars[1169] != 0) return 0;
    vars[1168] = report;
    *(s32 *)(vars + 1148) = blend_ticks;
    moby_change_state(moby, 18, -1);
    return moby[32] != old_state;
}
/* localdecomp:end func_L01_003CB4E0 */

/* localdecomp:start func_L01_003CB540 */
extern void moby_change_state(u8 *, s32, s32);

/* Orders state 19: hover flight with jet flames (sequence 17). Stores report (pvars +0x490) and
   blend_ticks (+0x47C) and returns 1 if the state changed; does nothing and returns 0 once the
   ranger is locked (+0x491). */
s32 galactic_ranger_order_jet_fly(u8 *moby, s32 report, s32 blend_ticks) {
    u8 *vars = *(u8 **)(moby + 104);
    u8 old_state = moby[32];
    if (vars[1169] != 0) return 0;
    vars[1168] = report;
    *(s32 *)(vars + 1148) = blend_ticks;
    moby_change_state(moby, 19, -1);
    return moby[32] != old_state;
}
/* localdecomp:end func_L01_003CB540 */

/* localdecomp:start func_L01_003CB5A0 */
extern void moby_change_state(u8 *, s32, s32);

/* Orders state 20: jet flames with sequence 18. Stores report (pvars +0x490) and blend_ticks
   (+0x47C) and returns 1 if the state changed; does nothing and returns 0 once the ranger is
   locked (+0x491). */
s32 galactic_ranger_order_shut_down_jets(u8 *moby, s32 report, s32 blend_ticks) {
    u8 *vars = *(u8 **)(moby + 104);
    u8 old_state = moby[32];
    if (vars[1169] != 0) return 0;
    vars[1168] = report;
    *(s32 *)(vars + 1148) = blend_ticks;
    moby_change_state(moby, 20, -1);
    return moby[32] != old_state;
}
/* localdecomp:end func_L01_003CB5A0 */

/* localdecomp:start func_L01_003CB600 */
extern void moby_change_state(u8 *, s32, s32);

/* Orders state 21: plays sequence 11. Stores report (pvars +0x490) and blend_ticks (+0x47C) and
   returns 1 if the state changed; does nothing and returns 0 once the ranger is locked (+0x491). */
s32 galactic_ranger_order_play_seq_11(u8 *moby, s32 report, s32 blend_ticks) {
    u8 *vars = *(u8 **)(moby + 104);
    u8 old_state = moby[32];
    if (vars[1169] != 0) return 0;
    vars[1168] = report;
    *(s32 *)(vars + 1148) = blend_ticks;
    moby_change_state(moby, 21, -1);
    return moby[32] != old_state;
}
/* localdecomp:end func_L01_003CB600 */

/* localdecomp:start func_L01_003CB660 */
extern void moby_change_state(u8 *, s32, s32);

/* Orders state 22: plays sequence 12. Stores report (pvars +0x490) and blend_ticks (+0x47C) and
   returns 1 if the state changed; does nothing and returns 0 once the ranger is locked (+0x491). */
s32 galactic_ranger_order_play_seq_12(u8 *moby, s32 report, s32 blend_ticks) {
    u8 *vars = *(u8 **)(moby + 104);
    u8 old_state = moby[32];
    if (vars[1169] != 0) return 0;
    vars[1168] = report;
    *(s32 *)(vars + 1148) = blend_ticks;
    moby_change_state(moby, 22, -1);
    return moby[32] != old_state;
}
/* localdecomp:end func_L01_003CB660 */

/* localdecomp:start func_L01_003CB6C0 */
extern void moby_change_state(u8 *, s32, s32);

/* Orders state 23: plays sequence 13. Stores report (pvars +0x490) and blend_ticks (+0x47C) and
   returns 1 if the state changed; does nothing and returns 0 once the ranger is locked (+0x491). */
s32 galactic_ranger_order_play_seq_13(u8 *moby, s32 report, s32 blend_ticks) {
    u8 *vars = *(u8 **)(moby + 104);
    u8 old_state = moby[32];
    if (vars[1169] != 0) return 0;
    vars[1168] = report;
    *(s32 *)(vars + 1148) = blend_ticks;
    moby_change_state(moby, 23, -1);
    return moby[32] != old_state;
}
/* localdecomp:end func_L01_003CB6C0 */

/* localdecomp:start func_L01_003CB720 */
extern void moby_set_state(CutsceneHiddenMoby *, s32, s32);
extern GalacticRangerTargetMoby *moby_array;
extern GalacticRangerTargetCuboid *level_cuboids_l01;
/* Orders state 24, a charge throw. The target point (pvars +0x4A0) comes from the moby or else
   the cuboid that the owner's owner names at pvars +0x60 and +0x64. Stores report and
   blend_ticks; returns 1 if the state changed, 0 once the ranger is locked (+0x491). */
s32 galactic_ranger_order_throw(GalacticRangerOrderMoby *moby, s32 report, s32 blend_ticks) {
    GalacticRangerOrderVars *vars = moby->x68;
    GalacticRangerThrowSettings *owner_vars = moby->xB8->xB8->x68;
    u8 old_state = moby->x20;

    if (vars->locked) {
        return 0;
    }
    vars->report = report;
    vars->blend_ticks = blend_ticks;
    if (moby->x20 != 24) {
        if (owner_vars->x60 != -1) {
            vars->target = *(u128_3C9E88 *)((u8 *)moby_array + (owner_vars->x60 << 8) + 0x10);
        } else if (owner_vars->x64 != -1) {
            vars->target = *(u128_3C9E88 *)((u8 *)level_cuboids_l01 + (owner_vars->x64 << 7) + 0x30);
        }
        moby->xBC = 0;
        ((void (*)(GalacticRangerOrderMoby *, s32, s32))moby_set_state)(moby, 24, -1);
    }
    return moby->x20 != old_state;
}
/* localdecomp:end func_L01_003CB720 */

/* localdecomp:start func_L01_003CB7E0 */
extern void moby_set_state(CutsceneHiddenMoby *, s32, s32);
/* Orders state 25: sequence 19 with small explosions at random intervals. Stores report (pvars
   +0x490) and blend_ticks (+0x47C) and returns 1 if the state changed; does nothing and returns
   0 once the ranger is locked (+0x491). */
s32 galactic_ranger_order_spark_explosions(u8 *moby, s32 report, s32 blend_ticks) {
    u8 *vars = *(u8 **)(moby + 104);
    u8 old_state = moby[32];
    if (vars[1169] != 0) return 0;
    vars[1168] = report;
    *(s32 *)(vars + 1148) = blend_ticks;
    ((void (*)(u8 *, s32, s32))moby_set_state)(moby, 25, -1);
    return moby[32] != old_state;
}
/* localdecomp:end func_L01_003CB7E0 */

/* localdecomp:start func_L01_003CB840 */
extern void moby_set_state(CutsceneHiddenMoby *, s32, s32);
/* Orders state 26: sequence 20, keeping the position and angles of its owner. Stores report
   (pvars +0x490) and blend_ticks (+0x47C) and returns 1 if the state changed; does nothing and
   returns 0 once the ranger is locked (+0x491). */
s32 galactic_ranger_order_follow_owner(u8 *moby, s32 report, s32 blend_ticks) {
    u8 *vars = *(u8 **)(moby + 104);
    u8 old_state = moby[32];
    if (vars[1169] != 0) {
        return 0;
    }
    vars[1168] = report;
    *(s32 *)(vars + 1148) = blend_ticks;
    ((void (*)(u8 *moby, s32 report, s32 blend_ticks))moby_set_state)(moby, 26, -1);
    return moby[32] != old_state;
}
/* localdecomp:end func_L01_003CB840 */

/* localdecomp:start func_L01_003CB8A0 */
/* Returns whether the ranger is in state 27, the knockback state. */
s32 galactic_ranger_is_knocked_back(u8 *moby) {
    return moby[32] == 27;
}
/* localdecomp:end func_L01_003CB8A0 */

/* localdecomp:start func_L01_003CB8B0 */
/* Returns 1 if the ranger is dead (state 28) or gone (null, or state 253 or 254). */
s32 galactic_ranger_is_dead(u8 *moby) {
    u8 state = moby[32];
    s32 dead = 0;
    if (state == 28 || moby == 0 || state == 254 || state == 253) {
        dead = 1;
    }
    return dead;
}
/* localdecomp:end func_L01_003CB8B0 */

/* localdecomp:start func_L01_003CB8E8 */
extern void teleport_fade_start(u8 *, u8 *, u8 *, s32, s32, s32, s32, s32, s32, s32);
extern void moby_point_position(u8 *, s32, f32 *);

/* Teleports the ranger in: starts the fade effect on the legs, and on the torso placed at the
   legs' point 0, each keeping the legs' angles. */
void galactic_ranger_teleport_in(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 torso_pos[4];

    teleport_fade_start(moby, moby + 0x10, moby + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
    if (*(u8 **)(vars + 0x550) != 0) {
        moby_point_position(moby, 0, torso_pos);
        teleport_fade_start(*(u8 **)(vars + 0x550), (u8 *)torso_pos, moby + 0xF0, 0, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
    }
}
/* localdecomp:end func_L01_003CB8E8 */

/* localdecomp:start func_L01_003CB9B0 */
extern void teleport_fade_start(u8 *, u8 *, u8 *, s32, s32, s32, s32, s32, s32, s32);
extern void moby_set_state(CutsceneHiddenMoby *, s32, s32);

/* Teleports the ranger out: starts the vanishing fade effect on legs and torso, locks it against
   further orders and sets state 3. */
void galactic_ranger_teleport_out(GalacticRangerTeleportMoby *moby) {
    GalacticRangerTeleportVars *vars = (GalacticRangerTeleportVars *)moby->vars;

    teleport_fade_start((u8 *)moby, (u8 *)moby + 0x10, (u8 *)moby + 0xF0, 1, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
    teleport_fade_start(vars->torso, vars->torso + 0x10, vars->torso + 0xF0, 1, 2, 3, 0x25, 0x25, 0xFF8040, 0x8F1010);
    vars->locked = 1;
    ((void (*)(void *, s32, s32))moby_set_state)(moby, 3, -1);
}
/* localdecomp:end func_L01_003CB9B0 */

/* localdecomp:start func_L01_003CBA70 */
extern void moby_sounds_stop(u8 *, s32);

/* Hides the ranger and its torso: collision off, stops their sounds and sets the mode bits that
   keep them out of play. */
void galactic_ranger_hide(u8 *moby) {
    u8 *vars;
    *(s32 *)(moby + 152) = 0;
    *(u16 *)(moby + 52) |= 0x41;
    *(u16 *)(moby + 52) &= ~0x1000;
    vars = *(u8 **)(moby + 104);
    moby_sounds_stop(moby, 1);
    *(u16 *)(moby + 52) |= 2;
    if (*(u8 **)(vars + 1360) != 0) {
        *(u16 *)(*(u8 **)(vars + 1360) + 52) |= 0x41;
        *(u16 *)(*(u8 **)(vars + 1360) + 52) &= ~0x1000;
        *(s32 *)(*(u8 **)(vars + 1360) + 152) = 0;
        moby_sounds_stop(*(u8 **)(vars + 1360), 1);
        *(u16 *)(*(u8 **)(vars + 1360) + 52) |= 2;
    }
}
/* localdecomp:end func_L01_003CBA70 */

/* localdecomp:start func_L01_003CBB10 */
/* Returns the moby's pvar pointer. */
int galactic_ranger_get_vars(u8 *moby) {
    return *(int *)(moby + 104);
}
/* localdecomp:end func_L01_003CBB10 */

/* localdecomp:start func_L01_003CBB18 */
extern u8 galactic_ranger_interface[];

/* For kind 4, returns the ranger's table of functions at `galactic_ranger_interface` and writes 0x9C,
   probably its size; returns 0 for any other kind. */
u8 *galactic_ranger_get_interface(s32 a0, s32 kind, s32 *size) {
    if (kind == 4) {
        *size = 156;
        return galactic_ranger_interface;
    }
    return 0;
}
/* localdecomp:end func_L01_003CBB18 */

/* localdecomp:start func_L01_003CBB40 */
extern u8 hero[];
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length_xy(void *);
extern void approach_eased_speed(f32 *, f32, f32, f32, f32);
extern f32 raycast_down_height_front(void *, s32, void *, f32);

/* Flies the ranger one frame: steers its velocity (pvars +0x230) towards a point circling its
   home position, limiting the turn and speed, sets the climb rate by state and the hero's
   height, moves it and records the ground height (+0x220). */
void galactic_ranger_hover(u8 *moby, u8 *vars) {
    vu0_v4 goal;
    vu0_v4 to_goal;
    vu0_v4 goal_dir;
    vu0_v4 side;
    f32 x;
    f32 old_climb;
    f32 goal_distance;
    f32 height_gap;
    u8 *ratchet;

    goal.x = fast_cos(*(f32 *)(vars + 0x488)) * *(f32 *)(vars + 0x48C);
    goal.y = fast_sin(*(f32 *)(vars + 0x488)) * *(f32 *)(vars + 0x48C);
    goal.z = 0.0f;
    vec_add_ab(&goal, &goal, vars + 0x4B0);
    old_climb = *(f32 *)(vars + 0x238);
    vec_sub_ab(&to_goal, &goal, moby + 0x10);
    *(f32 *)(vars + 0x238) = 0.0f;
    to_goal.z = 0.0f;
    vec_set_length(&goal_dir, &to_goal, 1.0f);
    vec3_cross(&side, &goal_dir, moby + 0xE0);
    vec_set_length(&side, &side, 1.0f);
    x = vec3_dot(&side, vars + 0x230);
    if (0.0014000001f < x) {
        x = 0.0014000001f;
    } else if (x < -0.0014000001f) {
        x = -0.0014000001f;
    }
    vec_set_length(&side, &side, x);
    vec_sub_ba(vars + 0x230, vars + 0x230, &side);
    goal_distance = vec_length_xy(&to_goal);
    x = vec_length_xy(vars + 0x230);
    approach_eased_speed(&x, goal_distance, 0.0028000001f, 0.0016000001f, 0.120000005f);
    vec_set_length(&goal_dir, &to_goal, 0.0028000001f);
    vec_add_ab(vars + 0x230, vars + 0x230, &goal_dir);
    if (x < vec_length_xy(vars + 0x230)) {
        vec_set_length(vars + 0x230, vars + 0x230, x);
    }
    if (moby[0x20] == 0x13) {
        *(f32 *)(vars + 0x238) = old_climb + 0.040000003f;
        if (-0.10000001f < *(f32 *)(vars + 0x238))
            *(f32 *)(vars + 0x238) = -0.10000001f;
    } else {
        *(f32 *)(vars + 0x238) = old_climb;
        ratchet = hero;
        if (*(s32 *)(ratchet + 0x25C4) == 0xB0 && (height_gap = fabs_asm(*(f32 *)(ratchet + 0x88) - *(f32 *)(moby + 0x18))) < 2.25f) {
            if (*(f32 *)(moby + 0x18) < *(f32 *)(ratchet + 0x88)) {
                *(f32 *)(vars + 0x238) = old_climb - 0.020000001f;
                if (*(f32 *)(vars + 0x238) < -0.26000002f)
                    *(f32 *)(vars + 0x238) = -0.26000002f;
            } else {
                *(f32 *)(vars + 0x238) = old_climb + 0.020000001f;
                if (-0.18f < *(f32 *)(vars + 0x238))
                    *(f32 *)(vars + 0x238) = -0.18f;
            }
        } else if (*(s32 *)(ratchet + 0x25C4) == 0xB0 && 10.0f < height_gap) {
            if (*(f32 *)(moby + 0x18) < *(f32 *)(ratchet + 0x88)) {
                *(f32 *)(vars + 0x238) = old_climb + 0.020000001f;
                if (-0.18f < *(f32 *)(vars + 0x238))
                    *(f32 *)(vars + 0x238) = -0.18f;
            } else {
                *(f32 *)(vars + 0x238) = old_climb - 0.020000001f;
                if (*(f32 *)(vars + 0x238) < -0.26000002f)
                    *(f32 *)(vars + 0x238) = -0.26000002f;
            }
        } else {
            *(f32 *)(vars + 0x238) = *(f32 *)(vars + 0x238) - 0.020000001f;
            if (*(f32 *)(vars + 0x238) < -0.22000001f)
                *(f32 *)(vars + 0x238) = -0.22000001f;
        }
    }
    vec_add_ba(moby + 0x10, moby + 0x10, vars + 0x230);
    *(f32 *)(vars + 0x220) = raycast_down_height_front(moby + 0x10, 0, 0, 0.5f);
}
/* localdecomp:end func_L01_003CBB40 */

/* localdecomp:start func_L01_003CBEF0 */
extern void copy_memory_aligned(void *, void *, s32);
extern f32 rand_angle(void);
extern void matrix_from_angles(void *, void *);
extern s32 colour_lerp(s32, s32, f32);
extern void fx_ring_fan(void *, s32, f32, s32, s32, s32);
extern void vec_scale(f32 *, void *, f32);
extern void vec_set_length(void *, void *, f32);
extern f32 rand_range(f32, f32);

/* Draw callback for the jet flames under the ranger's two points 1 and 2. In state 20 they
   shrink away over 6 frames (pvars +0x554); state 18 adds a second flame that grows and fades
   over 13. */
void galactic_ranger_jets_draw(u8 *moby) {
    vu0_v4 r;
    vu0_v4 a;
    vu0_v4 nozzle;
    vu0_v4 m1[4];
    vu0_v4 m2[4];
    vu0_v4 m3[4];
    u8 *vars = *(u8 **)(moby + 0x68);
    f32 t;
    f32 k0;
    f32 k1;
    s32 i;
    s32 colour;

    vec_scale((f32 *)&a, moby + 0xC0, -0.1f);
    a.z = a.z - 0.15f;
    qzero(&r);
    r.z = rand_angle();
    matrix_from_angles(m1, &r);
    copy_memory_aligned(m2, m1, 0x40);
    copy_memory_aligned(m3, m1, 0x40);
    if (moby[0x20] == 0x14) {
        if (*(s32 *)(vars + 0x554) >= 6)
            return;
        t = (f32)*(s32 *)(vars + 0x554) / 5.0f;
        k1 = 1.0f - t * 0.5f;
        k0 = 1.0f - t * 0.9f;
        vec_scale((f32 *)&m1[0], &m1[0], rand_range(0.9f, 1.1f) * 0.55f * k0);
        vec_scale((f32 *)&m1[1], &m1[1], rand_range(0.9f, 1.1f) * 0.55f * k0);
        vec_scale((f32 *)&m1[2], &m1[2], rand_range(0.8f, 1.2f) * 0.45f * k1);
        vec_scale((f32 *)&m2[0], &m2[0], rand_range(0.9f, 1.1f) * 0.3f * k0);
        vec_scale((f32 *)&m2[1], &m2[1], rand_range(0.9f, 1.1f) * 0.3f * k0);
        vec_scale((f32 *)&m2[2], &m2[2], rand_range(0.8f, 1.2f) * 0.9f * k1);
        vec_scale((f32 *)&m3[0], &m3[0], rand_range(0.9f, 1.1f) * 0.15f * k0);
        vec_scale((f32 *)&m3[1], &m3[1], rand_range(0.9f, 1.1f) * 0.15f * k0);
        vec_scale((f32 *)&m3[2], &m3[2], rand_range(0.8f, 1.2f) * k1);
    } else {
        vec_scale((f32 *)&m1[0], &m1[0], rand_range(0.9f, 1.1f) * 0.55f);
        vec_scale((f32 *)&m1[1], &m1[1], rand_range(0.9f, 1.1f) * 0.55f);
        vec_scale((f32 *)&m1[2], &m1[2], rand_range(0.8f, 1.2f) * 0.45f);
        vec_scale((f32 *)&m2[0], &m2[0], rand_range(0.9f, 1.1f) * 0.3f);
        vec_scale((f32 *)&m2[1], &m2[1], rand_range(0.9f, 1.1f) * 0.3f);
        vec_scale((f32 *)&m2[2], &m2[2], rand_range(0.8f, 1.2f) * 0.9f);
        vec_scale((f32 *)&m3[0], &m3[0], rand_range(0.9f, 1.1f) * 0.15f);
        vec_scale((f32 *)&m3[1], &m3[1], rand_range(0.9f, 1.1f) * 0.15f);
        vec_scale((f32 *)&m3[2], &m3[2], rand_range(0.8f, 1.2f));
    }
    for (i = 0; i < 2; i++) {
        moby_point_position(moby, i + 1, (f32 *)&nozzle);
        vec_sub_ab(&m1[3], &nozzle, &m1[2]);
        vec_add_ab(&m1[3], &m1[3], &a);
        fx_ring_fan(m1, 0x1E, 0.0f, 0x7F00307F, 5, 1);
        vec_sub_ab(&m2[3], &nozzle, &m2[2]);
        vec_add_ab(&m2[3], &m2[3], &a);
        fx_ring_fan(m2, 0x1E, 0.0f, 0x7F00607F, 5, 1);
        vec_sub_ab(&m3[3], &nozzle, &m3[2]);
        vec_add_ab(&m3[3], &m3[3], &a);
        fx_ring_fan(m3, 0x1E, 0.0f, 0x7F00307F, 6, 1);
    }
    if (moby[0x20] == 0x12) {
        if (*(s32 *)(vars + 0x554) >= 13)
            return;
        t = (f32)*(s32 *)(vars + 0x554) / 12.0f;
        k0 = t * -0.70000005f + 1.2f;
        k1 = t * 1.6f + 0.15f;
        vec_set_length(&m1[0], &m1[0], k0 * rand_range(0.95f, 1.05f));
        vec_set_length(&m1[1], &m1[1], k0 * rand_range(0.95f, 1.05f));
        vec_set_length(&m1[2], &m1[2], k1 * rand_range(0.95f, 1.05f));
        if (t < 0.8f)
            colour = 0x7F20307F;
        else
            colour = colour_lerp(0x7F20307F, 0x7F000000, (t - 0.8f) * 5.0f);
        for (i = 0; i < 2; i++) {
            moby_point_position(moby, i + 1, (f32 *)&nozzle);
            vec_sub_ab(&m1[3], &nozzle, &m1[2]);
            vec_add_ab(&m1[3], &m1[3], &a);
            fx_ring_fan(m1, 0x1E, 0.0f, colour, 4, 1);
        }
    }
}
/* localdecomp:end func_L01_003CBEF0 */

/* localdecomp:start func_L01_003CC610 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003CC610;
typedef struct { u8 pad[0x5C]; u8 *p5C; } ParticleTextureTable;

extern ParticleTextureTable particle_type_textures;
__asm__(".extern D_L01_00221098, 16");
extern f32 raycast_down_height_front(void *, s32, void *, f32);
extern f32 rand_angle(void);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern s32 rand_below(s32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, s32, f32, f32, f32);

/* If the ground is less than 12 below the position, spawns count smoke particles on it, fainter
   from 6 up: probably dust kicked up by a jet. */
void jet_ground_smoke_spawn(s32 a0, s32 a1, V4_003CC610 *position, s32 count) {
    V4_003CC610 probe;
    V4_003CC610 ground_point;
    V4_003CC610 velocity;
    V4_003CC610 *pp;
    V4_003CC610 *qq;
    f32 height;
    f32 r;
    f32 t;
    s32 strength;
    u8 *b;

    probe = *position;
    ground_point = *position;
    t = raycast_down_height_front(&probe, 0, 0, 0.5f);
    height = probe.z - t;
    ground_point.z = t;
    if (height > 0.0f && height < 12.0f) {
        r = (height - 6.0f) / 6.0f;
        if (r > 1.0f) {
            r = 1.0f;
        } else if (r < 0.0f) {
            r = 0.0f;
        }
        strength = 127 - (s32)(r * 127.0f);
        if (strength >= 15 && count > 0) {
            pp = &ground_point;
            qq = &velocity;
            do {
                velocity.x = fast_cos(rand_angle()) * 0.040000003f;
                velocity.y = fast_sin(rand_angle()) * 0.040000003f;
                velocity.z = 0.0060000005f;
                b = particle_spawn_flame(pp, qq, 0x32, 0x303234, rand_below(3), strength, 7, 0, 63000.004f, 105000.0f, 0.0f);
                if (b != 0) {
                    b[2] = *particle_type_textures.p5C;
                    b[3] = 0x48;
                }
                count--;
            } while (count != 0);
        }
    }
}
/* localdecomp:end func_L01_003CC610 */

/* localdecomp:start func_L01_003CC808 */
extern s32 frame_counter;
extern void vec_scale(f32 *, void *, f32);

/* Every other frame (staggered by the moby's id), spawns ground smoke below each of the ranger's
   two jet points. */
void galactic_ranger_jets_smoke(u8 *moby, u8 *vars) {
    vu0_v4 nozzle;
    vu0_v4 offset;
    s32 i;

    if (((*(s16 *)(moby + 0xB2) + frame_counter) & 1) == 0) {
        vec_scale(&offset.x, moby + 0xC0, -0.1f);
        offset.z -= 0.15f;
        for (i = 0; i < 2; i++) {
            moby_point_position(moby, i + 1, (f32 *)&nozzle);
            vec_add_ab(&nozzle, &nozzle, &offset);
            jet_ground_smoke_spawn((s32)moby, (s32)vars, (V4_003CC610 *)&nozzle, 1);
        }
    }
}
/* localdecomp:end func_L01_003CC808 */

LINKER_REMNANT("asm/levels", func_L01_003CC8D0);

/* localdecomp:start func_L01_003CC8D8 */
extern void moby_play_sound(s32, s32, u8 *);
extern void moby_remove(s32);
extern void moby_fade_move(u8 *, u8 *, u8 *, u8 *, u8 *, s32, s32, s32, s32, s32);

/* Update of the teleport fade effect: steps moby_fade_move on its target (+0xB8). When the move
   is done it restores the target's mode and collision; a vanish-only effect instead leaves the
   target hidden. Either way it plays a sound and removes itself. */
void teleport_fade_update(u8 *effect) {
    u8 *vars = *(u8 **)(effect + 0x68);
    if (*(u8 *)(vars + 0x30) != 0 && *(s16 *)(vars + 0x28) == 1) {
        u8 *target = *(u8 **)(effect + 0xB8);
        *(u8 *)(target + 0x23) = 0x80;
        *(u16 *)(target + 0x34) = (*(u16 *)(target + 0x34) | 1) & 0xFFFD;
        moby_play_sound(1, 0, effect);
        moby_remove((s32)effect);
    } else if (*(s16 *)(vars + 0x28) == 2) {
        u8 *target = *(u8 **)(effect + 0xB8);
        *(u16 *)(target + 0x34) = (*(u16 *)(target + 0x34) & 0xFFBC) | 0x1000;
        *(s32 *)(target + 0x98) = *(s32 *)(*(u8 **)(target + 0x24) + 0x10);
        moby_play_sound(0, 0, effect);
        moby_remove((s32)effect);
    } else {
        moby_fade_move(*(u8 **)(effect + 0xB8), vars + 0x2A, vars + 0x28, vars, vars + 0x10, *(u8 *)(vars + 0x2E), *(u8 *)(vars + 0x2F), *(s16 *)(vars + 0x2C), *(s32 *)(vars + 0x20), *(s32 *)(vars + 0x24));
    }
}
/* localdecomp:end func_L01_003CC8D8 */
