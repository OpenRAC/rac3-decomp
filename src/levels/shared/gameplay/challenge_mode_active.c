#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_01.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001dfb40.h"
#include "names/variants/levels/shared/gameplay/challenge_mode_active.h"
#include "structs/shared_audio_records.h"
#include "structs/globals_ui.h"
#include "structs/stream.h"


/* localdecomp:start func_L01_0041A4C0 */
extern s32 level_exit_requested;

/* Returns whether `level_exit_requested` is nonzero. */
s32 level_exit_is_requested(void) {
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
void temp_buffer_flag_clear_level(void) {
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
extern struct HelpState help_state_0041A528;

/* Dismisses the current help message: sends an opening or open one into its closing state at the
   matching point, and drops a queued request when none is up. */
void dismiss_help(void) {
    switch (help_state_0041A528.state) {
    case 0:
        help_state_0041A528.request = -1;
        return;
    case 1:
    case 2:
        help_state_0041A528.state = 7;
        help_state_0041A528.timer = 0;
        return;
    case 3:
        help_state_0041A528.state = 7;
        help_state_0041A528.timer = 0;
        return;
    case 4:
        help_state_0041A528.state = 6;
        help_state_0041A528.timer = 4 - help_state_0041A528.timer;
        return;
    case 5:
        help_state_0041A528.state = 6;
        help_state_0041A528.timer = 0;
        return;
    case 7:
        return;
    }
}
/* localdecomp:end func_L01_0041A528 */

/* localdecomp:start func_L01_0041A5B0 */
typedef struct {
    s32 unk_00;
    u8 pad[32];
    s32 unk_24;
    s32 unk_28;
    u8 pad2[20];
    s32 unk_40;
    s32 unk_44;
    s32 unk_48;
    f32 unk_4C;
} HelpState;


extern HelpState help_state;
extern StreamState sound_stream_state;
extern struct HelpSlots help_slots[];
extern s32 game_mode_current;
extern s32 frame_counter;
extern void help_history_add(s32);

/* Asks for a help message from the help table, recorded under the given help slot, unless one is
   already up or blocked. Returns whether the request was taken. */
s32 help_show(s32 text, s32 slot) {
    HelpState *help = &help_state;
    StreamState *stream;

    if (help->unk_00 != 0) {
        return 0;
    }
    if (help->unk_24 == -1) {
        stream = &sound_stream_state;
        if (stream->channels[1].handle == 0 && stream->voice_request == help->unk_24 && stream->channels[2].handle == 0) {
            if (help_slots[slot].count == 0xFFFF || game_mode_current == 6 || frame_counter < 6) {
                return 0;
            }
            help->unk_28 = slot;
            help->unk_24 = text;
            help->unk_40 = 0;
            help->unk_44 = 0;
#ifdef VERSION_ASIA
            help->unk_4C = 1.0f;
            help->unk_48 = 0;
#endif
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
extern struct HelpState help_state_0041A6E0;
extern u32 *help_seen_table(void);
extern struct HelpTable *help_table;
extern u8 music_state[];

__asm__(".extern D_L01_001DFCC0, 4");

/* Resets the help system if a message is active: stops its voice line if it is the one
   streaming, then clears the state. */
void help_reset(void) {
    struct HelpState *help = &help_state_0041A6E0;
    u32 *voices;
    s32 voice;
    struct MusicState2 *stream;

    if (help_state_0041A6E0.state != 0) {
        voices = help_seen_table();
        if (help->index != -1) {
            voice = help_table[help->index].voice;
            if (voice != -1 && voices[voice] != 0) {
                stream = music_state;
                if (voice == stream->unk_98 - 0x1B58 || voice == stream->unk_70 - 0x1B58) {
                    if ((u16)(stream->unk_76 - 6) >= 2) {
                        stream->unk_76 = 5;
                    }
                    if ((u16)(stream->unk_9E - 6) >= 2) {
                        stream->unk_9E = 5;
                    }
                }
            }
        }
        help_state_0041A6E0.state = 0;
        help_state_0041A6E0.request = -1;
        help_state_0041A6E0.index = -1;
        help_state_0041A6E0.timer = 0;
    }
}
/* localdecomp:end func_L01_0041A6E0 */

/* localdecomp:start func_L01_0041A7D0 */
/* Clears the top bit of the flags word in all 356 help slot records. */
void help_records_clear_high_bit(void) {
    s32 i;
    for (i = 0; i < HELP_SLOT_COUNT; i++) {
        help_slots[i].mask &= 0x7FFFFFFF;
    }
}
/* localdecomp:end func_L01_0041A7D0 */
