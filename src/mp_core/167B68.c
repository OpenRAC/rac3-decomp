#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u32 size;
    u32 field04;
} PacketBuffer;
extern u8 *func_00162610(u8 *record);

/* localdecomp:start func_00167B68 */
s32 func_00167B68(PacketBuffer *packet, u32 value) {
    if (packet && packet->size > 24) {
        u8 *data = func_00162610((u8 *)packet);
        __builtin_memcpy(data + packet->size - 4, &value, sizeof(value));
    }
    return 0;
}
/* localdecomp:end func_00167B68 */
