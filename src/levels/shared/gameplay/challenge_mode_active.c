#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/variants/levels/shared/gameplay/challenge_mode_active.h"

typedef struct {
    s32 f0;
    s32 f4;
    u8 pad[0x18];
    s32 f20;
    s32 f24;
} S_0041A528;

/* localdecomp:start func_L01_0041A4C0 */
extern s32 level_exit_requested;

/* Returns whether `level_exit_requested` is nonzero. */
s32 func_L01_0041A4C0(void) {
    return level_exit_requested != 0;
}
/* localdecomp:end func_L01_0041A4C0 */

LINKER_REMNANT("asm/levels", func_L01_0041A4D0);

/* localdecomp:start func_L01_0041A4F0 */
extern u8 challenge_mode[];

/* Returns whether challenge mode is active. */
s32 challenge_mode_active(void) {
    return challenge_mode[0] != 0;
}
/* localdecomp:end func_L01_0041A4F0 */

LINKER_REMNANT("asm/levels", func_L01_0041A500);

/* localdecomp:start func_L01_0041A508 */
extern u8 D_L01_001D551C;

/* Clears the byte D_L01_001D551C. */
void func_L01_0041A508(void) {
    D_L01_001D551C = 0;
}
/* localdecomp:end func_L01_0041A508 */

LINKER_REMNANT("asm/levels", func_L01_0041A510);

/* localdecomp:start func_L01_0041A518 */
/* Returns whether a level number is one of the Vid-Comic levels, 30 to 36. */
s32 is_vidcomic_level(s32 level) {
    return (u32)(level - 30) < 7;
}
/* localdecomp:end func_L01_0041A518 */

/* localdecomp:start func_L01_0041A528 */
extern S_0041A528 help_state_0041A528;

/* Dismisses the current help message: sends an opening or open one into its closing state at the
   matching point, and drops a queued request when none is up. */
void dismiss_help(void) {
    switch (help_state_0041A528.f0) {
    case 0:
        help_state_0041A528.f24 = -1;
        return;
    case 1:
    case 2:
        help_state_0041A528.f0 = 7;
        help_state_0041A528.f4 = 0;
        return;
    case 3:
        help_state_0041A528.f0 = 7;
        help_state_0041A528.f4 = 0;
        return;
    case 4:
        help_state_0041A528.f0 = 6;
        help_state_0041A528.f4 = 4 - help_state_0041A528.f4;
        return;
    case 5:
        help_state_0041A528.f0 = 6;
        help_state_0041A528.f4 = 0;
        return;
    case 7:
        return;
    }
}
/* localdecomp:end func_L01_0041A528 */

/* localdecomp:start func_L01_0041A5B0 */
typedef struct {
    s32 f0;
    u8 pad[32];
    s32 f24;
    s32 f28;
    u8 pad2[20];
    s32 f40;
    s32 f44;
} HelpState;

typedef struct {
    u8 pad[36];
    s32 f24;
    u8 pad2[68];
    s32 f6C;
    u8 pad3[36];
    s32 f94;
} MusicState;

typedef struct {
    u16 h0;
    u8 pad[6];
    u32 x8;
} HelpSlot;

extern HelpState help_state;
extern MusicState sound_stream_state;
extern HelpSlot help_slots[];
extern s32 game_mode_current;
extern s32 frame_counter;
extern void help_history_add(s32);

/* Asks for a help message from the help table, recorded under the given help slot, unless one is
   already up or blocked. Returns whether the request was taken. */
s32 help_show(s32 text, s32 slot) {
    HelpState *help = &help_state;
    MusicState *stream;

    if (help->f0 != 0) {
        return 0;
    }
    if (help->f24 == -1) {
        stream = &sound_stream_state;
        if (stream->f6C == 0 && stream->f24 == help->f24 && stream->f94 == 0) {
            if (help_slots[slot].h0 == 0xFFFF || game_mode_current == 6 || frame_counter < 6) {
                return 0;
            }
            help->f28 = slot;
            help->f24 = text;
            help->f40 = 0;
            help->f44 = 0;
            help_history_add(text);
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0041A5B0 */

/* localdecomp:start func_L01_0041A678 */
extern u8 movie_language[];
extern u8 D_00163288[];
extern u8 D_001638C8[];
extern u8 D_00163F08[];
extern u8 D_00164548[];
extern u8 D_00164B88[];

/* Returns one of five word tables chosen by the setting byte `movie_language` (probably the language);
   the help code treats a zero entry as a message with no voice line. */
u32 *help_seen_table(void)
{
    switch (movie_language[0]) {
    case 0:
    case 1:
    default:
        return (u32 *)D_00163288;
    case 2:
        return (u32 *)D_001638C8;
    case 3:
        return (u32 *)D_00163F08;
    case 4:
        return (u32 *)D_00164548;
    case 5:
        return (u32 *)D_00164B88;
    }
}
/* localdecomp:end func_L01_0041A678 */

/* localdecomp:start func_L01_0041A6E0 */
extern S_0041A528 help_state_0041A6E0;
extern u32 *help_seen_table(void);
extern u8 *help_table;
extern u8 music_state[];
__asm__(".extern D_L01_001DFCC0, 4");

/* Resets the help system if a message is active: stops its voice line if it is the one
   streaming, then clears the state. */
void help_reset(void) {
    S_0041A528 *help = &help_state_0041A6E0;
    u32 *voices;
    s32 voice;
    u8 *stream;

    if (help_state_0041A6E0.f0 != 0) {
        voices = help_seen_table();
        if (help->f20 != -1) {
            voice = *(s32 *)(help_table + help->f20 * 16 + 8);
            if (voice != -1 && voices[voice] != 0) {
                stream = music_state;
                if (voice == *(s16 *)(stream + 0x98) - 0x1B58 || voice == *(s16 *)(stream + 0x70) - 0x1B58) {
                    if ((u16)(*(u16 *)(stream + 0x76) - 6) >= 2) {
                        *(s16 *)(stream + 0x76) = 5;
                    }
                    if ((u16)(*(u16 *)(stream + 0x9E) - 6) >= 2) {
                        *(s16 *)(stream + 0x9E) = 5;
                    }
                }
            }
        }
        help_state_0041A6E0.f0 = 0;
        help_state_0041A6E0.f24 = -1;
        help_state_0041A6E0.f20 = -1;
        help_state_0041A6E0.f4 = 0;
    }
}
/* localdecomp:end func_L01_0041A6E0 */

/* localdecomp:start func_L01_0041A7D0 */
/* Clears the top bit of the flags word in all 356 help slot records. */
void help_records_clear_high_bit(void) {
    s32 i;
    for (i = 0; i < 0x164; i++) {
        help_slots[i].x8 &= 0x7FFFFFFF;
    }
}
/* localdecomp:end func_L01_0041A7D0 */
