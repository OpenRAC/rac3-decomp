#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_004E13A0 (src/levels/shared/L01_004DF428.c). */
#include "common.h"
typedef struct {
    u8 pad0[4688];
    s32 f1250;
    u8 pad1254[36];
    s32 f1278;
    u8 pad127C[4932];
    s32 f25C0;
} HeroBlock;
#include "vu0.h"
extern HeroBlock hero_us;
#include "vu0.h"
#include "vu0.h"
extern f32 big_clank_scale_us __attribute__((section(".sdata")));
extern HeroBlock hero_us;
#include "vu0.h"
extern HeroBlock hero_us;
extern HeroBlock hero_us;

/* localdecomp:start func_L01_004DD690 */
typedef struct {
    u8 p0[0x238]; s32 mode;
    u8 p23C[0x25C0-0x23C]; u8 *moby;
    u8 p25C4[0x25E4-0x25C4]; u8 critter;
    u8 p25E5[0x25F8-0x25E5]; s32 active;
    u8 p25FC[0x286C-0x25FC]; u8 *effect;
    u8 p2870[0x2888-0x2870]; s16 a, b, c;
    u8 p288E[0x28A8-0x288E]; s16 timer, type;
} HeroAltBodyState;
extern HeroBlock hero_us;
extern f32 big_clank_scale_us __attribute__((section(".sdata")));
extern f32 D_L01_002F575C __attribute__((section(".data")));
__asm__(".extern D_L01_001DBD7C, 4");
void hero_tick_other_body(void) {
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
    extern void func_L01_004DCC10(void);
    extern void func_L01_004DCFC8(void);
    extern void hero_joint5_attachment_update_us(void);
    extern void func_0039FE80(s32, s32, u8 *);
    extern void map_reveal_around(void *);
    extern void hero_shadow_update(void);
    extern void moby_env_transition_apply(u8 *);
    hero_anim_update_us();
    hero_update();
    func_L01_004E3EF0_004DD690();
    if ((*(HeroAltBodyState *)&hero_us).critter == 1) {
        hero_detect_ledge_us((u8 *)&hero_us + 0x80, (u8 *)&hero_us + 0x90, (u8 *)&hero_us + 0x500);
        hero_body_twist_clank_us();
        if ((*(HeroAltBodyState *)&hero_us).critter == 1) {
            hero_joint2_attachment_update();
            hero_draw_callback_queue_if_set();
        }
    }
    (*(HeroAltBodyState *)&hero_us).mode = 4;
    func_L01_00503B68_004DD690();
    hero_enemy_roster_swap();
    if ((*(HeroAltBodyState *)&hero_us).critter == 0) return;
    UpdateDelayedSounds();
    hero_joint_springs_update();
    if ((*(HeroAltBodyState *)&hero_us).critter == 0) return;
    hero_alt_body_moby_sync();
    camera_pulse_update();
    hero_camera_update_us();
    hero_scale_update();
    if ((*(HeroAltBodyState *)&hero_us).critter == 1) {
        D_L01_002F575C = big_clank_scale_us;
        func_L01_004DCC10();
        func_L01_004DCFC8();
        hero_joint5_attachment_update_us();
        if ((*(HeroAltBodyState *)&hero_us).effect) {
            func_0039FE80((s32)((*(HeroAltBodyState *)&hero_us).effect + 0x10), 0, (*(HeroAltBodyState *)&hero_us).moby);
            (*(HeroAltBodyState *)&hero_us).timer = 57;
            (*(HeroAltBodyState *)&hero_us).type = *(u16 *)&(*(HeroAltBodyState *)&hero_us).effect;
        }
        (*(HeroAltBodyState *)&hero_us).effect = 0;
    }
    map_reveal_around((u8 *)&hero_us + 0x80);
    if ((*(HeroAltBodyState *)&hero_us).critter == 3) {
        if ((*(HeroAltBodyState *)&hero_us).active == 0 || (*(HeroAltBodyState *)&hero_us).active == 30) {
            goto clear_active;
        } else if ((*(HeroAltBodyState *)&hero_us).c == 0) {
            (*(HeroAltBodyState *)&hero_us).a = 1;
            (*(HeroAltBodyState *)&hero_us).c = 18;
            (*(HeroAltBodyState *)&hero_us).b = 1;
        }
        goto after_active;
clear_active:
        (*(HeroAltBodyState *)&hero_us).active = 0;
    }
after_active:
    hero_shadow_update();
    moby_env_transition_apply((*(HeroAltBodyState *)&hero_us).moby);
}
/* localdecomp:end func_L01_004DD690 */
