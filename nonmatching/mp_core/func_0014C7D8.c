/* Near miss of func_0014C7D8 (src/mp_core/14BDB0.c), flags @ee296 @newas -O2 -G0 (the file's
   line): 25 diff (tools/check.py --target mp_core).
   What differs: retail copies target to $t1 and tests it against -1 held in a register
   (addiu -1; xor; movz $t1, 0xFFFE), and copies data through $v1; this C gives nor + movn
   into a 0xFFFE register, a shorter sequence. Same 25 with a ternary in the call, a u16
   local for the size, a switch on target, and (draft notes) a separate dest local, a (long)
   compare, 0xFFFFFFFF, target + 1 == 0, an inverted if. ServerApi's slot 0x30 is in the
   header's pad, hence the local ServerSendApi. */
#include "structs/mp_dme_transport.h"

extern ServerApi *D_001A1B64;
extern s32 func_0011E718(const char *format, ...);
typedef struct {
    u8 pad00[0x30];
    s32 (*send)(void *, s32, s32, void *, u16);
} ServerSendApi;
extern const char D_001B6E70[];
s32 func_0014C7D8(s8 kind, DmeConnection *connection, s32 target, s32 size, void *data) {
    s32 result;

    if (target == -1) {
        target = 0xFFFE;
    }
    result = ((ServerSendApi *)D_001A1B64)->send(connection->handle, target, kind, data, (u16)size);
    if (result) {
        func_0011E718(D_001B6E70, result);
        return 13;
    }
    return 0;
}
