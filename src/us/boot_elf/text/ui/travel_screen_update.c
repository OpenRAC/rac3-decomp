#include "common.h"
#include "names/us/boot_elf.h"

/* NTSC-U version of func_003BF2B8 (boot_elf): 12 -> 15; 12 -> 15 */
#include "common.h"


typedef int u128_t __attribute__((mode(TI)));



extern s32 scene_pool_pick_random();
extern void scene_for_each_moby();
extern void scene_moby_setup();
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
u8 scene_advance_frame_us(void);
extern u8 D_U_001DA354_003BF2B8;
extern s32 travel_screen_exit_choice_us;
extern s32 travel_screen_exit_scene_first_us;
extern s32 travel_screen_exit_scene_second_us;
typedef struct { u8 p0[0x34]; s32 f34; u8 p38[8]; s16 h40; } SceneFrameState;
extern SceneFrameState D_U_00225780_003BF2B8;
extern void screen_mobys_remove();
extern s32 scene_get_finished_count();
extern s32 level_load_past_step_2();
extern void play_queued_cutscene();
extern void screen_sound_banks_unload();
extern s32 scene_pool_pick_random();
extern void scene_switch();
extern void scene_for_each_moby();
extern void func_U_003BE208();
extern void reset_draw_queues();
extern void scene_moby_setup();
extern void screen_fade_update();
/* localdecomp:start func_U_003BF1C8 */
__asm__(".extern D_U_001DA354_003BF2B8, 16");
typedef struct { u8 pad[4]; u8 b4; } TravelScreenExitFlag;
__asm__(".extern D_U_001DA37C_003BF2B8, 16");
extern TravelScreenExitFlag D_U_001DA37C_003BF2B8;
extern void screen_mobys_remove();
extern s32 scene_get_finished_count();
extern s32 level_load_past_step_2();
extern void play_queued_cutscene();
extern void screen_sound_banks_unload();
extern s32 scene_pool_pick_random();
extern void scene_switch();
extern void scene_for_each_moby();
extern void func_U_003BE208();
extern void reset_draw_queues();
extern void scene_moby_setup();
extern void screen_fade_update();
void travel_screen_update_us(s32 a0) {
    s32 v;
    if (D_U_001DA354_003BF2B8 != 0) {
        screen_mobys_remove();
        if (scene_get_finished_count() == 1) {
            play_queued_cutscene();
        }
        if (scene_get_finished_count() > 0 && level_load_past_step_2() != 0) {
            screen_sound_banks_unload();
        }
        if (D_U_001DA37C_003BF2B8.b4 == 0) {
            v = 0;
            if (scene_get_finished_count() > 0 && a0 != 0) {
                switch (travel_screen_exit_choice_us) {
                case 0:
                    v = travel_screen_exit_scene_first_us;
                    break;
                case 1:
                    v = travel_screen_exit_scene_second_us;
                    break;
                }
                D_U_001DA37C_003BF2B8.b4 = 1;
            } else {
                v = scene_pool_pick_random();
            }
            scene_switch(v);
            scene_for_each_moby(scene_moby_setup);
            func_U_003BE208();
            reset_draw_queues();
        }
    }
    {
        SceneFrameState *g = &D_U_00225780_003BF2B8;
        screen_fade_update(g->f34, g->h40, 0xF, 0xF);
    }
}
/* localdecomp:end func_U_003BF1C8 */
