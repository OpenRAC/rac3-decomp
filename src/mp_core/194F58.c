#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    s32 sector;
    s32 length;
    s32 header;
    s32 headerLength;
    s32 payload;
    s32 payloadLength;
} DiscEntry;

typedef struct {
    u8 pad0[0x7400];
    DiscEntry entries[60];
    u8 header[0x60];
    u8 index[0x1818];
} DiscDirectory;

extern DiscDirectory D_001F0A00;
extern u8 D_001F9C18[];
extern void func_00194EA0(u8 *, u8 *, s32);
extern s32 func_00194ED8(s32, s32, void *);

/* localdecomp:start func_00194F58 */
void func_00194F58(s32 index, void *buffer)
{
    func_00194ED8(D_001F0A00.entries[index].header, 1, buffer);
    func_00194EA0(D_001F0A00.header, buffer, sizeof(D_001F0A00.header));
    func_00194ED8(D_001F0A00.entries[38].sector, 4, buffer);
    func_00194EA0(D_001F0A00.index, buffer, sizeof(D_001F0A00.index));
    func_00194ED8(D_001F0A00.entries[index].payload, 5, buffer);
    func_00194EA0(D_001F9C18, buffer, 0x26F0);
}
/* localdecomp:end func_00194F58 */
