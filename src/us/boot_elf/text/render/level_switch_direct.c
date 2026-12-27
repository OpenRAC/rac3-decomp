#include "common.h"
#include "names/us/boot_elf.h"
#include "structs/moby.h"
#include "structs/hero.h"
#include "structs/render_types.h"
#include "structs/globals_save.h"

/*
 * NTSC-U version of `level_switch_direct` in src/boot_elf/text/render/transition_draw_overlay.c:
 * (boot_elf): 5 -> 6.
 */

extern s32 func_13B620(void);

extern void fill_words();
extern void func_11F0A0();
extern void func_13CA28();
extern void func_13BED0();
extern s32 game_mode_us;
extern void func_11F0A0(s32);
/* localdecomp:start func_U_003BD088 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x90];
    /* 0x90 */ s32 unk_90[6];
} S_1A30B0;
extern s32 sound_def_table_us;
extern s32 save_screen_flags;
extern s32 level_current;
extern s32 level_pending_us;
extern u8 occlusion_mask_us[];
extern TransitionDrawOverlayView D_U_002276C0;
extern S_1A30B0 D_1A30B0;
extern struct MpMemcardBlock D_142430;
extern LevelSwitchDirectView D_1CCFD0;
extern void anim_pose_slots_clear();
extern void func_13CF80(s32, s32, s32, s32, s32);
extern void func_13CA28(void);
extern void sound_reset(void);
extern void stream_stop_all(void);
extern void func_13BF00(s32);
extern void func_13BED0(void);
extern void memcard_update(void);
extern void save_card_run_state(void);
extern s32 func_13CF40(s32);
extern void disc_read_update(s32);
extern void fade_to_black(s32);
extern void hud_archive_load_start(void);
extern void func_13CDF0(s32);
extern void remove_packet_dma_handlers(void);

/*
 * Shuts the level down for a level change: stops sound and streams, waits for the memory card,
 * fades to black and takes the pending level as the current one.
 */
void level_transition_shutdown_us(void) {
    s32 i;
    fill_words(occlusion_mask_us, -1, 0x80);
    D_U_002276C0.unk_10 |= 0x80000000;
    game_mode_us = 6;
    anim_pose_slots_clear();
    func_11F0A0(0);
    func_13CF80(2, 0, 0, 0, 0);
    func_13CA28();
    func_13B620();
    sound_reset();
    stream_stop_all();
    D_1CCFD0.unk_07 = 1;
    for (i = 0; i < 6; i++) {
        if (D_1A30B0.unk_90[i] != 0) {
            func_13BF00(D_1A30B0.unk_90[i]);
            func_13BED0();
            sound_def_table_us = 0;
            D_1A30B0.unk_90[i] = 0;
        }
    }
    while (D_142430.state >= 3 || D_142430.request >= 0) {
        memcard_update();
        save_card_run_state();
    }
    if (D_142430.pending != 0) D_142430.pending = 0;
    if (D_142430.file_status >= 0) D_142430.file_status = -1;
    save_screen_flags &= ~0x200;
    func_13CF40(0);
    D_1CCFD0.unk_07 = 0;
    disc_read_update(1);
    do {} while (((s32 (*)(void))func_13B620)());
    D_1CCFD0.unk_07 = 1;
    fade_to_black(6);
    level_current = level_pending_us;
    hud_archive_load_start();
    func_13CDF0(0);
    D_1CCFD0.unk_07 = 0;
    remove_packet_dma_handlers();
}
/* localdecomp:end func_U_003BD088 */
