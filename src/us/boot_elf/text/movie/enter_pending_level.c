#include "common.h"
#include "names/us/boot_elf.h"

/* NTSC-U counterpart of func_003A7CB8 (src/boot_elf/text/3A6C90.c): `fade_to_black`(6); the last frame loop waits on D_00142430 instead of running once */
/* localdecomp:start func_U_003A7B40 */
extern s32 level_pending_us;
extern s32 transition_load_progress_us;
extern s32 sound_def_table_us;
extern s32 level_current;
extern u8 D_001CCFD0_003A7B40[];
extern u8 render_view_state_us[];
extern u8 level_toc_buffer_us[];
typedef struct { u8 pad[0x90]; s32 slot[6]; } LevelEntrySoundSlots;
extern LevelEntrySoundSlots D_001A30B0_003A7B40;
__asm__(".extern D_001A30B0_003A7B40, 16");

extern u8 fog_color_r_us, fog_color_g_us, fog_color_b_us;
extern f32 fog_near_distance_us, fog_far_distance_us, fog_near_intensity_us, fog_far_intensity_us;
extern s32 level_switch(void);
extern void fade_to_black(s32);
extern void func_11F0A0(s32);
extern void func_13CF80(s32,s32,s32,s32,s32);
extern void func_13CA28(void);
extern s32 func_13B620(void);
extern void sound_reset(void);
extern void stream_stop_all(void);
extern void snd_queue_command_06(s32);
extern void snd_queue_command_08(void);
extern void gfx_set_fill_color(s32,long,long);
extern void func_0013D310(s32,void *);
extern s32 func_12C908(s32);
extern void memcard_update();
extern void save_card_run_state(void);
extern s32 transition_load_step(void);
extern void CdSetReadCallback(s32);
extern long func_13CDF0_003A7B40(s32);
extern void remove_packet_dma_handlers(void);
typedef struct { u8 p0[0x15C]; s32 f15C; u8 p160[4]; s32 f164; } S_142430_003A7B40;
extern S_142430_003A7B40 D_00142430_003A7B40;
void level_change(void)
{
    s32 i;
    u8 *settings;
    if (level_switch()) return;
    fade_to_black(6);
    transition_load_progress_us=0;
    level_current=level_pending_us;
    func_11F0A0(0);
    func_13CF80(2,0,0,0,0);
    func_13CA28();
    func_13B620();
    sound_reset();
    stream_stop_all();
    D_001CCFD0_003A7B40[7]=1;
    for(i=0;i<6;i++) {
        if (D_001A30B0_003A7B40.slot[i]) {
            snd_queue_command_06(D_001A30B0_003A7B40.slot[i]);
            snd_queue_command_08();
            sound_def_table_us=0;
            D_001A30B0_003A7B40.slot[i]=0;
        }
    }
    settings=render_view_state_us;
    *(s32 *)(settings+0x258)=16;
    *(s32 *)(settings+0x250)=0;
    *(s32 *)(settings+0x254)=0;
    *(s32 *)(settings+0x228)=0;
    *(f32 *)(settings+0x22c)=524288.0f;
    *(f32 *)(settings+0x238)=255.0f;
    *(f32 *)(settings+0x23c)=128.0f;
    fog_color_r_us=settings[0x250];
    fog_color_g_us=settings[0x254];
    fog_color_b_us=settings[0x258];
    fog_near_distance_us=*(f32 *)(settings+0x228);
    fog_far_distance_us=524288.0f;
    fog_near_intensity_us=255.0f;
    fog_far_intensity_us=128.0f;
    gfx_set_fill_color(0,0,0);
    func_0013D310(level_current,level_toc_buffer_us);
    D_001CCFD0_003A7B40[7]=1;
    do {
        func_11F0A0(0);
        func_12C908(0);
        memcard_update();
        save_card_run_state();
    } while(!transition_load_step());
    while (D_00142430_003A7B40.f15C != 2 || D_00142430_003A7B40.f164 >= 0) {
        func_11F0A0(0);
        func_12C908(0);
        memcard_update();
        save_card_run_state();
    }
    while(func_13B620()) {}
    snd_queue_command_08();
    CdSetReadCallback(0);
    func_13CDF0_003A7B40(0);
    func_13CDF0_003A7B40(0);
    D_001CCFD0_003A7B40[7]=0;
    remove_packet_dma_handlers();
}
/* localdecomp:end func_U_003A7B40 */
