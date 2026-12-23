#include "common.h"
#include "names/us/frontbin.h"

/* NTSC-U version of func_003BF600 (frontbin): 12 -> 15; 12 -> 15 */

typedef int u128_t __attribute__((mode(TI)));

extern s32 scene_pool_pick_random();
extern void scene_for_each_moby();
typedef int Q_3B9098 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B9098;
typedef struct { f32 f0, f4, f8, fC, f10; u8 b14, b15; } Sub_3B9098;
typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 b8;
    u8 pad9;
    u8 hA[2];
    f32 fC;
    V4_3B9098 v10;
    Sub_3B9098 s20;
} ExhaustParticle;
typedef int u128_3B9160 __attribute__((mode(TI)));
typedef struct {
    f32 x, y, z, fC, f10;
    u8 b14, b15;
    u8 pad16[6];
    void *f1C;
} Q_3B9160;
typedef struct {
    u8 b0, b1, b2, b3;
    s32 x4;
    u8 b8, b9;
    s16 hA;
    f32 fC;
    u128_3B9160 v10;
    Q_3B9160 q;
} P_3B9160;
typedef struct { f32 f0, f4, f8, fC, f10; u8 b14, b15; u8 pad16[6]; void *f1C; } ExhaustParticleMotion;
typedef struct {
    u8 b0, b1, b2, b3;
    s32 w4;
    u8 b8, b9;
    u16 hA;
    f32 fC;
    Q_3B9160 q10;
    ExhaustParticleMotion s20;
} S_3B9160;
typedef int Q_3B92B8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B92B8;
typedef struct { u8 b[8]; } ShipFlareJointIds;
typedef struct { u128_t q[4]; } ShipFlareQuadData;
u8 scene_update(void);
typedef struct { u8 p0[0x34]; s32 f34; u8 p38[8]; s16 h40; } SceneFrameState;
extern void screen_mobys_remove();
extern s32 scene_get_finished_count();
extern s32 level_load_past_step_2();
extern void play_queued_cutscene();
extern void screen_sound_banks_unload();
extern s32 scene_pool_pick_random();
extern void scene_switch();
extern void scene_for_each_moby();
extern void func_U_003B8A48();
extern void reset_draw_queues();
extern void screen_fade_update();
extern void func_U_003B8A48();
extern void screen_mobys_remove();
extern u8 streak_screen_scene_ended_us;
extern s32 streak_screen_exit_scene_us;
extern s32 scene_pool_pick_random(void);
extern void front_scene_moby_setup_mode_bits();
extern void scene_for_each_moby(void *);
typedef struct { u8 pad[0x34]; u16 h34; u8 pad2[0x74]; s16 hAA; } SceneArmorMoby;
typedef int Q_3B9C50 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B9C50;
typedef struct {
    u8 b0, b1, b2, b3;
    s32 w4;
    u8 b8, b9;
    u8 padA[2];
    s32 wC;
    Q_3B9C50 q10;
    V4_3B9C50 v20;
    Q_3B9C50 q30;
} StreakParticle;
typedef struct { u8 pad[4]; u8 b4; } T_3B9C50;
typedef int Q_3B9DA8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3B9DA8;
typedef struct {
    u8 pad0[0x10];
    V4_3B9DA8 v10;
    V4_3B9DA8 v20;
    V4_3B9DA8 v30;
} S_3B9DA8;
typedef int Q_3B9E98 __attribute__((mode(TI)));
typedef struct { V4_3B9C50 a; V4_3B9C50 b; } StreakEmitShape;
/* localdecomp:start func_U_003BA108 */
/* The flag pair at 0x1DA310: retail reaches the second byte with `lui` (the assembler's
   expansion), so the pair is declared sized (gcc leaves the accesses to the assembler as
   macros) with an `.extern X, 16` hint before its first use (docs/wiki/Matching-Patterns.md). The first byte goes through $gp, as the plain `streak_screen_scene_ended_us`. */
extern u8 D_U_001DA390_003BF600[2];
__asm__(".extern D_U_001DA390_003BF600, 16");
typedef struct { u8 p0[0x34]; s32 w34; u8 p38[8]; s16 h40; u8 p42[0x15E]; s32 w1A0; } ScenePlayback;
extern ScenePlayback D_U_00225780_003BF600[];
extern u32 D_U_001DA51C;
extern u32 moby_dynamic_start_us;
extern u8 streak_screen_scene_ended_us;
extern s32 streak_screen_exit_scene_us;
extern void refresh_moby_spatial_bounds_from_basis();
extern void screen_mobys_remove();
extern s32 scene_get_finished_count();
extern s32 level_load_past_step_2();
extern void screen_sound_banks_unload();
extern void play_queued_cutscene();
extern s32 scene_pool_pick_random();
extern void scene_switch();
extern void scene_for_each_moby();
extern void func_U_003B8A48();
extern void reset_draw_queues();
extern void front_scene_moby_setup_mode_bits();
extern void screen_fade_update();
extern void streak_screen_moby_emit();
__asm__(".extern D_U_001DA51C, 16");
__asm__(".extern D_U_001DA520, 16");
s32 streak_screen_update_us(s32 a) {
    u32 p;
    s32 r;
    u8 t;
    ScenePlayback *g;
    r = 0;
    for (p = D_U_001DA51C; p < moby_dynamic_start_us; p += 0x100) {
        refresh_moby_spatial_bounds_from_basis(p);
    }
    streak_screen_scene_ended_us = scene_update();
    if (streak_screen_scene_ended_us != 0) {
        screen_mobys_remove();
        if (scene_get_finished_count() == 1) {
            play_queued_cutscene();
        }
        if (scene_get_finished_count() > 0 && level_load_past_step_2() != 0) {
            screen_sound_banks_unload();
        }
        t = D_U_001DA390_003BF600[1];
        if (a != 0) { if (t != 0) r = 1; }
        if (t == 0) {
            s32 v4;
            if (scene_get_finished_count() > 0 && a != 0) {
                v4 = streak_screen_exit_scene_us;
                D_U_001DA390_003BF600[1] = 1;
            } else {
                v4 = scene_pool_pick_random();
            }
            scene_switch(v4);
            scene_for_each_moby(front_scene_moby_setup_mode_bits);
            func_U_003B8A48();
            reset_draw_queues();
        }
    }
    g = D_U_00225780_003BF600;
    if (g->w1A0 != 0) streak_screen_moby_emit(g->w1A0);
    screen_fade_update(g->w34, g->h40, 15, 15);
    return r;
}
/* localdecomp:end func_U_003BA108 */
