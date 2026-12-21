#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start sound_load_bank_from_ee */
__asm__(".extern sound_quiet_mode, 4");
__asm__(".extern sound_loader_result_00193A00, 16");
__asm__(".extern sound_loader_result_end_00193A00, 16");
__asm__(".extern sound_loader_request_00193A00, 16");
__asm__(".extern sound_loader_client_00193A00, 16");
/* func_00193A00: D_00240BD0 is the callback slot {fn, pad, long arg} (the layout of E_13B620).  The arg
 store goes through a per-function struct alias in .sdata: gcc sees D_00240BD0_00193A00+8 (a CONST,
 address of a small-data symbol), so it neither splits it nor counts it one insn long, and reorg leaves
 the loop-entry b + nop as retail (a plain long scalar was put in the delay slot). */
__asm__(".extern sound_loader_result_00193A00, 16");
__asm__(".extern sound_loader_result_end_00193A00, 16");
__asm__(".extern sound_loader_request_00193A00, 16");
__asm__(".extern sound_loader_client_00193A00, 16");
extern s32 sound_loader_reset_word;
extern s32 sound_loader_busy;
extern s32 sound_quiet_mode;
extern s32 sound_loader_callback;
extern u32 sound_loader_result_00193A00[2];
extern s32 sound_loader_result_end_00193A00[2];
extern s32 sound_loader_request_00193A00[2];
extern u8 sound_loader_client_00193A00[8];
typedef struct { s32 callback; s32 pad; long cookie; } BankLoadCompletion;
extern BankLoadCompletion sound_loader_callback_00193A00 __attribute__((section(".sdata")));
extern char sound_memory_bank_busy_text[];
extern char sound_client_busy_text[];
extern void func_0011E718();
extern void func_00126B28(void *, void *);
extern s32 sce_sif_check_stat_rpc();
extern s32 sce_sif_call_rpc();
extern s32 sound_pump(void);
extern void func_001264E0(s32);
/* sound_load_bank_from_ee: Request a bank from address in EE memory with command 0x57. Save
 * callback and cookie for the result. Ignore the request if another load is pending. */
void sound_load_bank_from_ee(s32 address, void *callback, unsigned long cookie) {
    sound_loader_reset_word = 0;
    if (sound_loader_busy != 0) {
        if (sound_quiet_mode == 0) func_0011E718(sound_memory_bank_busy_text);
        return;
    }
    sound_loader_result_00193A00[0] = -1u;
    func_00126B28(sound_loader_result_00193A00, sound_loader_result_end_00193A00);
    sound_loader_request_00193A00[0] = address;
    sound_loader_callback = (s32)callback;
    sound_loader_callback_00193A00.cookie = cookie;
    while (sce_sif_check_stat_rpc(sound_loader_client_00193A00) != 0) {
        if (sound_quiet_mode == 0) func_0011E718(sound_client_busy_text);
        sound_pump();
        func_001264E0(0);
    }
    sound_loader_busy = 1;
    sce_sif_call_rpc(sound_loader_client_00193A00, 0x57, 1, sound_loader_request_00193A00, 4, sound_loader_result_00193A00, 4, 0, 0);
}
/* localdecomp:end sound_load_bank_from_ee */

LINKER_REMNANT("asm/mp_core/remnants", func_00193B28);

/* localdecomp:start sound_resolve_bank_references */
extern s32 sound_queue_command(s32, s32, void *, s32, long);
/* sound_resolve_bank_references: Queue command 8 to resolve references between banks after
 * loading. Return the submission status. */
s32 sound_resolve_bank_references(void) {
    return sound_queue_command(0x8, 0, 0, 0, 0);
}
/* localdecomp:end sound_resolve_bank_references */

/* localdecomp:start sound_unload_bank */
extern s32 sound_queue_command(s32, s32, void *, s32, long);
/* sound_unload_bank: Queue command 6 to release bank. Return the submission status. */
s32 sound_unload_bank(s32 bank) {
    s32 request[4];
    request[0] = bank;
    return sound_queue_command(0x6, 4, request, 0, 0);
}
/* localdecomp:end sound_unload_bank */

/* localdecomp:start sound_set_master_volume */
extern s32 sound_queue_command(s32, s32, void *, s32, long);
/* sound_set_master_volume: Queue the master volume for group with command 9. Return the
 * submission status. */
s32 sound_set_master_volume(s32 group, s32 volume) {
    s32 request[4];
    request[0] = group;
    request[1] = volume;
    return sound_queue_command(0x9, 8, request, 0, 0);
}
/* localdecomp:end sound_set_master_volume */

/* localdecomp:start sound_set_effect_settings */
typedef struct { u8 bytes[0x18]; } EffectSettings;
typedef struct { s32 effect; EffectSettings settings; } EffectRequest;
extern s32 sound_queue_command(s32, s32, void *, s32, long);
/* sound_set_effect_settings: Queue the 24-byte settings for effect with command 0x60. A null
 * pointer sends a leading -1. Return the submission status. */
s32 sound_set_effect_settings(s32 effect, EffectSettings *settings) {
    EffectRequest request;
    request.effect = effect;
    if (settings != 0) {
        request.settings = *settings;
    } else {
        *(s32 *)&request.settings = -1;
    }
    return sound_queue_command(0x60, 0x1C, &request, 0, 0);
}
/* localdecomp:end sound_set_effect_settings */

/* localdecomp:start sound_set_playback_mode */
extern s32 sound_queue_command(s32, s32, void *, s32, long);
/* sound_set_playback_mode: Queue playback mode with command 0x0B. The menu inverts the stored
 * audio option. Return the submission status. */
s32 sound_set_playback_mode(s32 mode) {
    s32 request[4];
    request[0] = mode;
    return sound_queue_command(0xB, 4, request, 0, 0);
}
/* localdecomp:end sound_set_playback_mode */

LINKER_REMNANT("asm/mp_core/remnants", func_00193C90);
