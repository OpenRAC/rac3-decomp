#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 sound_reply_ready(void);
/* --- end of declarations from other files --- */

/* localdecomp:start sound_reply_ready */
__asm__(".extern sound_pending_reply, 4");
__asm__(".extern sound_result_count, 4");
__asm__(".extern sound_quiet_mode, 4");
/* the size hint over 8 keeps the assembler from making this small data:
   retail builds the address with lui/addiu (one macro), not with $gp */
__asm__(".extern sound_command_client_00193788, 16");
extern s32 sound_result_count;
extern s32 *sound_pending_reply;
extern s32 sound_quiet_mode;
extern s32 sound_command_client_00193788[2];
extern char sound_marker_error_text[];
extern void func_001264E0(s32);
extern s32 sce_sif_check_stat_rpc(void *);
extern s32 func_0011E718_00193788(const char *, ...);
/* sound_reply_ready: Return 1 if idle or if the server finished and wrote both reply markers.
 * Clear the pending pointer on completion. Return 0 while waiting. */
s32 sound_reply_ready(void) {
    s32 *reply;
    func_001264E0(0);
    if (sound_pending_reply == 0) return 1;
    if (sce_sif_check_stat_rpc(sound_command_client_00193788) != 0) return 0;
    reply = sound_pending_reply;
    /* The results sit between two all-ones markers. */
    if ((u32)reply[0] == 0xFFFFFFFF && reply[sound_result_count + 1] == reply[0]) {
        sound_pending_reply = 0;
        return 1;
    }
    if (sound_quiet_mode == 0) func_0011E718_00193788(sound_marker_error_text);
    return 0;
}
/* localdecomp:end sound_reply_ready */

/* localdecomp:start sound_prepare_reply */
__asm__(".extern sound_pending_reply, 4");
__asm__(".extern sound_result_count, 4");
extern s32 sound_result_count;
extern s32 *sound_pending_reply;
extern void func_00126B28(void *, void *);
/* sound_prepare_reply: Save reply and resultCount for polling. Clear and flush the two marker
 * words that bracket the results. */
void sound_prepare_reply(s32 *reply, s32 resultCount) {
    sound_result_count = resultCount;
    sound_pending_reply = reply;
    reply[resultCount + 1] = 0;
    reply[0] = 0;
    func_00126B28(reply, (u8 *)reply + 3);
    reply = &reply[resultCount + 1];
    func_00126B28(reply, (u8 *)reply + 3);
}
/* localdecomp:end sound_prepare_reply */

LINKER_REMNANT("asm/mp_core/remnants", func_00193880);
