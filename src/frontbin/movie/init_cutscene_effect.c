#include "common.h"
#include "names/frontbin.h"
#include "names/variants/frontbin/movie/init_cutscene_effect.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void init_cutscene_effect(void);
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*front_camera_callbacks[2])(s32);
extern void (*front_camera_callbacks_00382B20[1])(s32);
typedef int u128_t __attribute__((mode(TI)));
extern void (*front_draw_callback_funcs[])(s32);
extern void (*front_early_draw_callback_funcs[])(s32);
extern void (*front_pre_moby_draw_callback_funcs[])(s32);
extern void (*front_draw_callback2_funcs[])(s32);
#define QZERO(p) __asm__ __volatile__("sq $0,0x0(%0)" : : "r"(p))


typedef struct { u8 p0[0x15C]; s32 f15C; u8 p160[4]; s32 f164; } CutsceneCardStateView;
typedef struct { u8 p0[0x228]; f32 f228; f32 f22C; u8 p230[8]; f32 f238; f32 f23C; u8 p240[0x10]; s32 f250; s32 f254; s32 f258; } S_225980_3A2460;
extern CutsceneCardStateView memory_card_state;
extern u8 stream_state[];
extern u8 sound_slots_base[];
extern S_225980_3A2460 front_render_view;
extern s32 level_requested;
extern u32 level_current;
extern s32 transition_load_progress;
extern s32 sound_def_table;
extern u8 fog_color_r, fog_color_g, fog_color_b;
extern f32 fog_near_distance, fog_far_distance, fog_near_intensity, fog_far_intensity;
extern u8 front_end_image_buffer[];
extern s32 level_switch();
extern void fade_to_black(s32);
extern void flush_cache_syscall(s32);
extern s32 snd_queue_command_50();
extern void func_13CA28(void);
extern s32 snd_Pump(void);
extern void stream_stop_all(void);
extern s32 snd_queue_command_06();
extern s32 snd_queue_command_08();
extern void gfx_set_fill_color(s32, long, long);
extern void func_13D310();
extern s32 sce_gs_sync_v(s32);
extern void memcard_update(void);
extern void save_card_run_state(void);
extern s32 transition_load_step();
extern s32 CdSetReadCallback();
extern s32 snd_CheckLoadInProgress(s32);
extern void remove_packet_dma_handlers();

/* localdecomp:start func_003A7FE8 */
typedef struct { u8 pad[0x20]; void *p20; u8 pad2[0x1C]; s32 p40; } CutsceneEffectRecord;
typedef struct { u8 pad[0x30]; s32 f30; u8 pad2[0x1C]; CutsceneEffectRecord *f50; u8 pad3[0x14C]; s32 f1A0[4]; } CutsceneEffectState;
extern CutsceneEffectState moby_display_holder;
extern CutsceneEffectRecord D_00334B90[];
extern s32 D_001D7000;
extern void *front_cutscene_effect_local_points_ptr;
extern s32 D_001D7090;
/* For cutscene slot 0 only, sets up the extra effect record D_00334B90: points it at its own
   four-point buffer and at actor 3. */
void init_cutscene_effect(void) {
    CutsceneEffectState *cutscene = &moby_display_holder;
    s32 actor_index = -1;
    CutsceneEffectRecord *effect;
    if (cutscene->f30 == 0) actor_index = 3;
    if (actor_index != -1) {
        effect = D_00334B90;
        cutscene->f50 = effect;
        front_cutscene_effect_local_points_ptr = &D_001D7000;
        effect->p20 = &D_001D7090;
        effect->p40 = cutscene->f1A0[actor_index];
    }
}
/* localdecomp:end func_003A7FE8 */
