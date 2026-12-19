#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0016B370();
/* --- end of declarations from other files --- */

/* A transport peer seen through its word at 0x3C. */
typedef struct {
    u8 pad00[0x3C];
    s32 field3C;
} TransportPeerExt;

extern s32 func_0016A6F8(void);
extern void func_0016A738(void);
extern void *func_0016C668(u32);

/* localdecomp:start func_0016B370 */
s32 func_0016B370(u32 id, s32 value)
{
    TransportConnection *entry;
    s32 result;
    u32 i;
    TransportPeer **peers;

    result = func_0016A6F8();
    if (result != 0) {
        return result;
    }
    result = 2;
    entry = func_0016C668(id);
    peers = entry->peers;
    if (entry != 0) {
        for (i = 0; i < 2; i++) {
            if (*peers != 0) {
                ((TransportPeerExt *)*peers)->field3C = value;
            }
            peers++;
        }
        result = 0;
    }
    func_0016A738();
    return result;
}
/* localdecomp:end func_0016B370 */
