#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L23_004C3330 (src/levels/23_holostar_studios_clank/L23_004C2CE8.c). */
#include "common.h"
#include "vu0.h"
typedef struct { f32 v[4]; } __attribute__((aligned(16))) V4_4C2CE8;
typedef struct { V4_4C2CE8 m[4]; } Mtx_4C2CE8;
typedef struct { u8 p0[0x10]; u8 b10; } RiderAnimSequence;
typedef struct { u8 p0[0x48]; RiderAnimSequence *a48[1]; } RiderAnimClass;
typedef struct {
    u8 p0[5];
    u8 b5;
    u8 p6[2];
    f32 f8;
    u8 pC[0x15];
    u8 b21;
    u8 p22[6];
    f32 f28;
} GiantClankArmLayer;
typedef struct {
    u8 p0[0x10];
    V4_4C2CE8 v10;
    u8 p20[4];
    RiderAnimClass *p24;
    u8 p28[0xC];
    u16 h34;
    u8 p36[0xA];
    u8 b40, b41, b42, b43;
    f32 f44, f48, f4C;
    u8 p50[8];
    s32 w58;
    s32 w5C;
    u8 p60[0xF];
    u8 b6F;
    u8 p70[0x50];
    u8 aC0[0x30];
    u8 aF0[0x10];
} GiantClankMoby;
typedef struct {
    V4_4C2CE8 v0;
    u8 p10[0x80 - 0x10];
    V4_4C2CE8 v80;
    V4_4C2CE8 v90;
    u8 pA0[0x1E0 - 0xA0];
    s16 h1E0;
    s16 h1E2;
    u8 p1E4[0x238 - 0x1E4];
    s32 w238;
    u8 p23C[0x35C - 0x23C];
    s32 w35C;
    u8 p360[0x500 - 0x360];
    V4_4C2CE8 v500;
    u8 p510[0xBF8 - 0x510];
    GiantClankMoby *wBF8;
    u8 pBFC[0x1420 - 0xBFC];
    V4_4C2CE8 v1420;
    u8 p1430[4];
    s16 h1434;
    u8 b1436;
    u8 p1437;
    f32 f1438;
    u8 p143C[0x16B0 - 0x143C];
    s32 w16B0;
    u8 p16B4[0x1A80 - 0x16B4];
    GiantClankArmLayer *w1A80;
    u8 p1A84[0x1A8C - 0x1A84];
    s32 w1A8C;
    s32 w1A90;
    s32 w1A94;
    s32 w1A98;
    u8 p1A9C[0x22C0 - 0x1A9C];
    V4_4C2CE8 v22C0;
    u8 p22D0[0x25C0 - 0x22D0];
    GiantClankMoby *w25C0;
    s32 w25C4;
    u8 p25C8[0x25E4 - 0x25C8];
    u8 b25E4;
    u8 p25E5[0x25F8 - 0x25E5];
    s32 w25F8;
    u8 p25FC[0x2838 - 0x25FC];
    f32 f2838;
    u8 p283C[0x286C - 0x283C];
    u8 *p286C;
    u8 p2870[0x2888 - 0x2870];
    s16 h2888;
    s16 h288A;
    s16 h288C;
    u8 p288E[0x28A8 - 0x288E];
    s16 h28A8;
    s16 h28AA;
} GiantClankHeroState;
typedef struct {
    u8 p0[0x12F8];
    f32 f12F8;
    u8 p12FC[0x1334 - 0x12FC];
    f32 f1334;
    f32 f1338;
    u8 p133C[0x1458 - 0x133C];
    f32 f1458;
    u8 p145C[0x1494 - 0x145C];
    f32 f1494;
    f32 f1498;
} S_4C3330;

extern GiantClankHeroState hero_us;
extern s32 level_current_us;
extern u8 D_L23_00254D40[];
extern void fe_func_003C2EC0(void *, s32, Mtx_4C2CE8 *);
extern void fe_func_0038D590(void *, void *);
extern void fe_func_003C48A8(void *, void *);
extern s32 func_L01_004DFCC8(GiantClankMoby *, s32, s32, void *);
extern void fe_func_0038CC88(void *, void *, s32);
extern void fe_func_003C7C38(void *);
extern u8 *hero_pad_us;
extern s32 D_L23_001DBD6C;
extern f32 giant_clank_size_scale_us;
extern u8 *blade_enemy_beam_outer_width;
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 func_L23_003099A8(void *);
extern void func_L01_005110E8(void *, s32, f32, f32, f32);
extern void func_L23_00309888(void *, V4_4C2CE8, s32);
extern f32 fe_func_003C4138(f32 *, f32, f32);
extern void func_L01_00439D70(void *, void *);
extern u8 *func_L01_00439CB8(void *, s32, s32, s32);
extern void func_L01_0043A1E8(void *, u8 *, s32, s32, s32, s32);
extern void func_L01_00439E10(void *, void *);
extern s32 func_00388398(void *);
extern void func_003BDA38(void *, s32, void *);
extern void moby_add_local_offset(void *, void *, f32, f32, f32);
extern f32 fe_func_0038D160(f32, f32);
extern f32 fe_func_0038DBA0(f32, f32);
extern f32 fe_func_0038CF38(void *, void *);
extern u8 *func_L23_00432D60(void *, V4_4C2CE8 *, V4_4C2CE8 *, f32, f32, void *, void *, void *);
extern s32 func_L01_004F4E70(s32, s32);
extern u8 *func_L23_003373D0(void *src, V4_4C2CE8 *pos, s32 arg);


/* localdecomp:start func_L23_004BF658 */
extern GiantClankHeroState hero_us;
extern S_4C3330 hero_joint_springs_holostar_us;
extern f32 D_L23_002F679C[];
__asm__(".extern D_L23_002F679C, 16");
extern f32 D_L23_002F69AC[];
__asm__(".extern D_L23_002F69AC, 16");
extern s32 level_custom_gravity_l23_us;
extern u8 cheat_big_clank_us;
__asm__(".extern D_001D5470, 16");
extern f32 giant_clank_size_scale_us;
__asm__(".extern D_L23_001DBD0C, 4");
extern f32 D_L23_001DBD3C;
__asm__(".extern D_L23_001DBD3C, 4");
extern void hero_anim_update_us(void);
extern void hero_update(void);
extern void hero_floor_material_us(void);
extern s32 hero_detect_ledge_us(s8 *, s8 *, s8 *);
extern void hero_body_twist_clank_us(void);
extern s32 func_00388398(void *);
extern void moby_add_local_offset(void *, void *, f32, f32, f32);
extern void ball_damage_pushed(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern s32 pad_pressed_within(s32, s32, s32, s32);
extern f32 hero_frame_yaw(void *, int);
extern f32 func_003893C8(f32, f32);
extern void hero_joint2_attachment_update(void);
extern void hero_draw_callback_queue_if_set(void);
extern void hero_transitions_clank_us(void);
extern void hero_enemy_roster_swap(void);
extern void UpdateDelayedSounds(void);
extern void hero_joint_springs_update(void);
extern void hero_alt_body_moby_sync(void);
extern void camera_pulse_update(void);
extern void hero_camera_update_us(void);
extern void hero_scale_update(void);
extern void func_L01_004DCC10(void);
extern void func_L01_004DCFC8(void);
extern void hero_joint5_attachment_update_us(void);
extern s32 func_0039FE80(s32, s32, void *);
extern void map_reveal_around(void *);
void giant_clank_weapons_update_us(void);
extern void func_003BDA38(void *, s32, void *);
extern void hero_queue_glow_draw(void);
extern void hero_shadow_update(void);
extern void moby_env_transition_apply(void *);

void hero_frame_update(void)
{
    V4_4C2CE8 v;
    f32 f;

    hero_anim_update_us();
    hero_update();
    hero_floor_material_us();
    if (hero_us.b25E4 == 1) {
        hero_detect_ledge_us((s8 *)&hero_us.v80, (s8 *)&hero_us.v90, (s8 *)&hero_us.v500);
        hero_body_twist_clank_us();
    }
    if (hero_us.b25E4 == 2) {
        func_00388398(&hero_us.w1A98);
        if (hero_us.w35C != 0) {
            moby_add_local_offset(hero_us.w25C0, &v, 0.0f, 0.0f, giant_clank_size_scale_us * 2.5f);
            vec_add_ab(&v, &v, &hero_us.v80);
            ball_damage_pushed((u8 *)hero_us.w25C0, (u8 *)&v, 0x80000, 0, 1, 0, giant_clank_size_scale_us * 4.0f, 100.0f, 1.0f);
        }
        if (hero_us.h1434 != 0 || (hero_us.w16B0 == 1 && pad_pressed_within(0x28, 2, 0, 0) != 0)) {
            if (0.15f < hero_us.f2838 && hero_us.b1436 == 0) {
                hero_joint_springs_holostar_us.f1498 = 0.270000011f;
                hero_joint_springs_holostar_us.f1494 = 0.0370000005f;
                hero_joint_springs_holostar_us.f1334 = 0.0250000004f;
                hero_joint_springs_holostar_us.f1338 = 0.270000011f;
                if (level_custom_gravity_l23_us != 0) {
                    f = hero_frame_yaw(&hero_us.v1420, 0);
                } else {
                    f = func_003893C8(hero_us.f1438, hero_us.v90.v[2]);
                }
                hero_joint_springs_holostar_us.f1458 = f;
                hero_joint_springs_holostar_us.f12F8 = -f;
            }
        }
    }
    if (hero_us.b25E4 == 1) {
        hero_joint2_attachment_update();
        hero_draw_callback_queue_if_set();
    }
    hero_us.w238 = 4;
    hero_transitions_clank_us();
    hero_enemy_roster_swap();
    if (hero_us.b25E4 == 0) {
        return;
    }
    UpdateDelayedSounds();
    hero_joint_springs_update();
    if (hero_us.b25E4 == 0) {
        return;
    }
    hero_alt_body_moby_sync();
    camera_pulse_update();
    hero_camera_update_us();
    hero_scale_update();
    if (hero_us.b25E4 == 1) {
        D_L23_002F679C[0] = D_L23_001DBD3C;
        func_L01_004DCC10();
        func_L01_004DCFC8();
        hero_joint5_attachment_update_us();
        if (hero_us.p286C != 0) {
            func_0039FE80((s32)(hero_us.p286C + 0x10), 0, hero_us.w25C0);
            hero_us.h28A8 = 0x39;
            hero_us.h28AA = (s32)hero_us.p286C;
        }
        hero_us.p286C = 0;
    }
    map_reveal_around(&hero_us.v80);
    if (hero_us.b25E4 == 2) {
        if (cheat_big_clank_us != 0) {
            D_L23_002F69AC[0] = D_L23_001DBD3C * 1.4f;
        }
        if (hero_us.h1E2 < 10000) {
            hero_us.h1E2++;
        }
        func_L01_004DCC10();
        giant_clank_rider_update();
        giant_clank_weapons_update_us();
        if ((*(u8 *)&hero_us.w25C0->h34 ^ 1) & 1) {
            func_003BDA38(hero_us.w25C0, 6, &v);
            hero_us.v22C0 = v;
            hero_queue_glow_draw();
        }
    }
    if (hero_us.b25E4 == 3) {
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
    moby_env_transition_apply(hero_us.w25C0);
}
/* localdecomp:end func_L23_004BF658 */
