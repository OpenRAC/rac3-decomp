#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/shared_audio_records.h"
#include "structs/gameplay_types.h"

typedef struct {
    /* 0x00 */ u8 before[0xB8];
    /* 0xB8 */ s32 count;
    /* 0xBC */ u8 *table;
} CallbackGlobals;
typedef struct {
    /* 0x00 */ u8 active;
    /* 0x01 */ u8 pad[0x5F];
} Slot;

/* localdecomp:start func_L39_005F3828 */
extern u8 mp_sound_state[];
extern Slot mp_line_sounds[12];
extern void sound_line_emitter_update_mp(Slot *p);

/* Runs the callback of every entry in the sound state's callback table, then updates the active
   line emitters (12 of them). */
void sound_update_emitters_mp(void) {
    s32 index;
    for (index = 0; index < ((CallbackGlobals *)mp_sound_state)->count; index++) {
        u8 *entry = (u8 *)(index * 0x90 + (s32)((CallbackGlobals *)mp_sound_state)->table);
        void (*callback)(u8 *) = *(void (**)(u8 *))(entry + 4);
        if (callback) callback(entry);
    }
    for (index = 0; index < 12; index++) {
        if (mp_line_sounds[index].active) sound_line_emitter_update_mp(&mp_line_sounds[index]);
    }
}
/* localdecomp:end func_L39_005F3828 */

/* localdecomp:start func_L39_005F38D0 */

/* from rac2-decomp's func_L00_0035F8D0 */
/* Records the requested reverb type, depth, delay and feedback in the sound state, marking what
   changed so the next sound update applies it. */
void sound_reverb_request_mp(int value_b0, int reverb_type, int depth, int delay, int feedback)
{
    SoundStateReverb *state = (SoundStateReverb *)mp_sound_state;
    state->value_B0 = value_b0;
    if (state->selector_40 != reverb_type) {
        state->selector_40 = reverb_type;
        state->dirty_43 |= 1;
    }
    if (state->value_B4 != depth) {
        state->value_B4 = depth;
        state->dirty_43 |= 4;
    }
    if (state->axis_41 != delay || state->mode_42 != feedback) {
        state->mode_42 = feedback;
        state->axis_41 = delay;
        state->dirty_43 |= 2;
    }
}
/* localdecomp:end func_L39_005F38D0 */

/* localdecomp:start func_L39_005F3948 */
#include "vu0.h"

extern u8 mp_listener_history[];
extern s32 D_001D870C_sda;
extern void sound_before_pump_stub(void);
extern s32 sound_pump(void);
extern void sound_stop_all(void);
extern s32 mp_sce_gs_sync_v(s32);
extern void sound_records_reset_front(void);

/* Stops all sounds, waits up to 180 pumps for the driver, then clears the listener history and
   every sound slot. */
void sound_stop_all_mp(void) {
    s32 i;
    struct SoundStopAllSlot *slot;

    sound_before_pump_stub();
    sound_pump();
    sound_stop_all();
    D_001D870C_sda = 0xB4;
    while (sound_pump() != 0) {
        mp_sce_gs_sync_v(0);
        if (D_001D870C_sda == 0) {
            break;
        }
        D_001D870C_sda--;
    }
    for (i = 3; i >= 0; i--) {
        qzero(mp_listener_history + i * 0x10);
    }
    slot = (struct SoundStopAllSlot *)mp_sound_state;
    slot->unk_48 = 0;
    for (i = 0x33; i >= 0; i--) {
        slot->unk_C0 = 0;
        slot->unk_D0 = 0;
        slot = (struct SoundStopAllSlot *)(slot->unk_80);
    }
    sound_records_reset_front();
}
/* localdecomp:end func_L39_005F3948 */
