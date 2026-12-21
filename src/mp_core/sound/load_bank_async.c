#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

extern s32 sound_loader_reset_word;
extern s32 sound_loader_busy;
extern s32 sound_quiet_mode;
extern void (*sound_loader_callback)(s32, long);
typedef struct {
    void (*function)(s32, long);
    long argument;
} RpcCallback;

extern RpcCallback sound_loader_callback_00193888 __attribute__((section(".sdata")));
extern u32 sound_loader_result[] __attribute__((section(".sdata")));
extern u8 sound_loader_result_end[] __attribute__((section(".sdata")));
extern s32 sound_loader_request[] __attribute__((section(".sdata")));
extern u8 sound_loader_client[] __attribute__((section(".sdata")));
extern char sound_bank_busy_text[];
extern char sound_disc_busy_text[];
extern char sound_client_busy_text[];
extern void func_0011E718(const char *, ...);
extern s32 sound_disc_sync(s32);
extern void func_00126B28(void *, void *);
extern s32 sce_sif_check_stat_rpc(void *);
extern s32 sound_pump(void);
extern void func_001264E0(s32);
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);

/* localdecomp:start sound_load_bank_async */
/* sound_load_bank_async: Request a bank at source with count through command 3. Save callback and
 * cookie for the pump. Skip the request if the loader or disc is busy. */
void sound_load_bank_async(void *source, s32 count, void (*callback)(s32, long), long cookie)
{
    sound_loader_reset_word = 0;
    if (sound_loader_busy) {
        if (!sound_quiet_mode) {
            func_0011E718(sound_bank_busy_text);
        }
        return;
    }
    if (sound_disc_sync(1) == 1) {
        if (!sound_quiet_mode) {
            func_0011E718(sound_disc_busy_text);
        }
        return;
    }
    /* The loader replaces this sentinel with its result. */
    sound_loader_result[0] = -1u;
    func_00126B28(sound_loader_result, sound_loader_result_end);
    sound_loader_request[0] = (s32)source;
    sound_loader_request[1] = count;
    sound_loader_callback = callback;
    sound_loader_callback_00193888.argument = cookie;
    while (sce_sif_check_stat_rpc(sound_loader_client)) {
        if (!sound_quiet_mode) {
            func_0011E718(sound_client_busy_text);
        }
        sound_pump();
        func_001264E0(0);
    }
    sound_loader_busy = 1;
    sce_sif_call_rpc(sound_loader_client, 3, 1, sound_loader_request, 8, sound_loader_result, 4, 0, 0);
}
/* localdecomp:end sound_load_bank_async */

LINKER_REMNANT("asm/mp_core/remnants", func_001939F8);
