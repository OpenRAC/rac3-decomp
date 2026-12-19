#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_00161A18();
extern s32 func_00161A98(s32, s32 *);
/* --- end of declarations from other files --- */

extern s32 D_001A2A58;
extern u8 D_001D3CC0[];
extern u8 D_001D3D00[];
extern s32 func_001486F8(void *, void *, s32, void *, const char *, s32, s32);
extern u32 func_00160F80(const u8 *);
typedef struct {
    u8 padding[0x24];
    u8 data[0x28];
} Record;
extern s32 D_001A2A58;
extern u8 D_001D3CC0[];
extern u8 D_001D3D00[];
extern s32 func_00149AB0(void *, void *, s32, s32, Record *, u32);
extern u32 func_00160F80(const u8 *);

/* localdecomp:start func_00161A18 */
s32 func_00161A18(const char *name, u32 *result) {
    u8 addr[16];

    if (!D_001A2A58) {
        return 5;
    }
    if (!name) {
        return 2;
    }
    if (func_001486F8(D_001D3CC0, D_001D3D00, 0, addr, name, 0, 0) < 0) {
        return 1;
    }
    *result = func_00160F80(addr);
    return 0;
}
/* localdecomp:end func_00161A18 */

/* localdecomp:start func_00161A98 */
s32 func_00161A98(s32 index, s32 *out) {
    Record record;

    if (!D_001A2A58) {
        return 5;
    }
    if (index < 0) {
        return 2;
    }
    if (func_00149AB0(D_001D3CC0, D_001D3D00, index, 1, &record, sizeof(record)) != 1) {
        return 1;
    }
    *out = func_00160F80(record.data);
    return 0;
}
/* localdecomp:end func_00161A98 */
