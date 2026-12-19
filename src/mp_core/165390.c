#include "structs/mp_dme_item.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00165400(DmeService *, DmeRemote *, s32);
/* --- end of declarations from other files --- */

/* The word at 0x1A4 of a DmeService (inside its padding): this player's id. */
typedef struct {
    u8 pad000[0x1A4];
    u32 playerId;
} DmeServiceId;

typedef struct {
    u32 magic;
    u32 type;
    u32 playerId;
} DmeLeaveMessage;

extern s32 func_00165300(DmeService *, DmePeerRef *, u8, DmeLeaveMessage *, u32);

/* localdecomp:start func_00165390 */
s32 func_00165390(DmeService *svc, u32 index)
{
    DmeLeaveMessage message;

    if (index >= svc->count) {
        return 8;
    }
    message.magic = 0xEFF0CDAB;
    message.type = 2;
    message.playerId = ((DmeServiceId *)svc)->playerId;
    return func_00165300(svc, &svc->entries[index], 7, &message, sizeof(message));
}
/* localdecomp:end func_00165390 */
INCLUDE_ASM("asm/mp_core/nonmatchings/core", func_00165400);
