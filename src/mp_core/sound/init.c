#include "common.h"
#include "structs/globals_gameplay.h"
#include "structs/mp_sound_command.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start sound_initialize */
extern s32 sound_quiet_mode;
extern s32 *sound_command_buffers[2];
extern s32 sound_bytes_free[2];
extern struct SoundCallbackArrays *sound_callback_arrays[2];
extern u8 *sound_reply_buffers[2];
extern s32 sound_loader_busy;
extern s32 sound_loader_callback;
extern u8 sound_commands_a[];
extern u8 sound_commands_b[];
extern u8 sound_callbacks_a[];
extern u8 sound_callbacks_b[];
extern u8 sound_results_a[];
extern u8 sound_results_b[];
extern char sound_bind_error_format[];
extern char sound_bind_source[];
extern void sce_sif_init_rpc(s32);
extern s32 sce_sif_bind_rpc(void *, s32, s32);
extern void func_0011E718();
extern s32 sound_send_command_sync(s32, s32, void *);
/*
 * Retail (Ps2EeAs) reaches the second slot of each pointer pair, D_001D4DF8, D_1D4A00, the two RPC
 * client records (0x28 bytes, bound flag) and the two status words with lui while gcc schedules
 * them as small data: per-function aliases with a size hint over 8 keep this file's assembler from
 * making them $gp-relative (the method of `snd_ServiceRpcCompletion` in 13B808.c and `cd_start_read` in
 * 13CC10.c).
 */
__asm__(".extern sound_command_buffers_00193368, 16");
__asm__(".extern sound_bytes_free_00193368, 16");
__asm__(".extern sound_callback_arrays_00193368, 16");
__asm__(".extern sound_reply_buffers_00193368, 16");
__asm__(".extern sound_loader_context, 16");
__asm__(".extern sound_loader_result_00193368, 16");
__asm__(".extern sound_command_client_00193368, 40");
__asm__(".extern sound_loader_client_00193368, 40");
extern s32 *sound_command_buffers_00193368[2];
extern s32 sound_bytes_free_00193368[2];
extern struct SoundCallbackArrays *sound_callback_arrays_00193368[2];
extern u8 *sound_reply_buffers_00193368[2];
extern long sound_loader_context;
extern s32 sound_loader_result_00193368;
extern SoundRpcClient sound_command_client_00193368;
extern SoundRpcClient sound_loader_client_00193368;
/* sound-server status words, written by the IOP transfer (as `cd_start_read`) */
extern volatile s32 sound_shared_status_00193368;
extern volatile s32 sound_shared_status_tail;

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ s32 unk_24;
} InitSoundLoaderClient;

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ s32 unk_24;
} InitSoundCommandClient;


__asm__(".extern sound_shared_status_00193368, 16");
__asm__(".extern sound_shared_status_tail, 16");
/*
 * Set up two command buffers and their callback and result arrays. Bind both sound services and
 * submit flags with the shared status address.
 */
void sound_initialize(s32 flags) {
    s32 delay;
    s32 server;
    s32 initArgs[2];

    sound_command_buffers[0] = (s32 *)sound_commands_a;
    sound_command_buffers_00193368[1] = (s32 *)sound_commands_b;
    sound_reply_buffers[0] = sound_results_a;
    sound_reply_buffers_00193368[1] = sound_results_b;
    sound_callback_arrays[0] = (struct SoundCallbackArrays *)sound_callbacks_a;
    sound_callback_arrays_00193368[1] = (struct SoundCallbackArrays *)sound_callbacks_b;
    /* Bit 1 suppresses warnings while polling the sound server. */
    if (flags & 2) sound_quiet_mode = 1;
    else sound_quiet_mode = 0;
    sce_sif_init_rpc(0);
    do {
        if (sce_sif_bind_rpc(&sound_command_client_00193368, 0x123456, 0) < 0) {
            func_0011E718(sound_bind_error_format, sound_bind_source, 0xB5);
            for (;;) ;
        }
        server = *(s32 *)&((InitSoundCommandClient *)(&sound_command_client_00193368))->unk_24;
        do { for (delay = 9999; delay != -1; delay--) ; } while (0);
    } while (server == 0);
    sound_loader_busy = 0;
    sound_loader_callback = 0;
    sound_loader_context = 0;
    sound_loader_result_00193368 = 0;
    do {
        if (sce_sif_bind_rpc(&sound_loader_client_00193368, 0x123457, 0) < 0) {
            func_0011E718(sound_bind_error_format, sound_bind_source, 0xCA);
            for (;;) ;
        }
        server = *(s32 *)&((InitSoundLoaderClient *)(&sound_loader_client_00193368))->unk_24;
        do { for (delay = 9999; delay != -1; delay--) ; } while (0);
    } while (server == 0);
    /* The command count occupies the first word of each 4 KiB buffer. */
    sound_bytes_free[0] = 0xFFC;
    sound_shared_status_00193368 = 0;
    *(s32 *)sound_commands_a = 0;
    *(s32 *)sound_commands_b = 0;
    sound_bytes_free_00193368[1] = 0xFFC;
    initArgs[1] = flags;
    initArgs[0] = (s32)&sound_shared_status_00193368;
    sound_shared_status_tail = 0;
    sound_send_command_sync(0, 8, initArgs);
}
/* localdecomp:end sound_initialize */
