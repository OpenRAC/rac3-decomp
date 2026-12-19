#include "structs/mp_voice_rpc.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0018FB50(VoiceEvent *);
/* --- end of declarations from other files --- */

extern VoiceRpc *D_001A348C;
extern s32 D_001A3494;
extern s32 func_00126290(s32);

/* localdecomp:start func_0018FB50 */
void func_0018FB50(VoiceEvent *event) {
    *event->out = D_001A348C->payload.size;
    event->status = D_001A348C->result;
    func_00126290(D_001A3494);
}
/* localdecomp:end func_0018FB50 */
