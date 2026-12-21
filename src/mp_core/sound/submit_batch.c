#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void sound_submit_batch(void);
/* --- end of declarations from other files --- */

/* localdecomp:start sound_submit_batch */
extern void func_001264E0(s32);
typedef struct { s32 firstWord, secondWord; } SoundRpcClient;
extern SoundRpcClient sound_command_client;
extern void func_0011E718();
extern s32 sce_sif_check_stat_rpc(void *);
extern s32 sce_sif_call_rpc();
extern s32 sce_sif_check_stat_rpc();
extern s32 *sound_command_buffers[2];
extern s32 sound_bytes_free[2];
extern u8 *sound_reply_buffers[2];
extern s32 sound_write_buffer;
extern s32 sound_quiet_mode;
extern char sound_client_busy_text[];
__asm__(".extern sound_command_client, 16");
/* sound_submit_batch: Send the populated buffer to the sound server and switch to the other
 * buffer for new commands. */
void sound_submit_batch(void) {
    extern void sound_prepare_reply(void *, s32, void *);
    extern s32 sce_sif_check_stat_rpc(void *);
    extern void func_0011E718();
    extern void func_001264E0(s32);
    extern s32 sce_sif_call_rpc();
    sound_prepare_reply(sound_reply_buffers[sound_write_buffer], *sound_command_buffers[sound_write_buffer], sound_command_buffers[sound_write_buffer]);
    while (sce_sif_check_stat_rpc(&sound_command_client)) {
        if (sound_quiet_mode == 0)
            func_0011E718(sound_client_busy_text);
        func_001264E0(0);
    }
    /* Command 0x4D returns one word per record plus two markers. */
    sce_sif_call_rpc(&sound_command_client, 0x4D, 1, sound_command_buffers[sound_write_buffer], 0x1000-sound_bytes_free[sound_write_buffer], sound_reply_buffers[sound_write_buffer], (*sound_command_buffers[sound_write_buffer] << 2)+8, 0, 0);
    {
        int nextBuffer = (sound_write_buffer ^ 1) != 0;
        sound_write_buffer = nextBuffer;
        *sound_command_buffers[nextBuffer] = 0;
        sound_bytes_free[nextBuffer] = 0xFFC;
    }
}
/* localdecomp:end sound_submit_batch */
