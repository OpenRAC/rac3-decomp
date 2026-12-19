#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_0015D7D8(u32 *, const void *, u32);
extern void func_0015D938(u8 *, u32 *);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0015D7D8 */
typedef struct { u8 b[64]; } Block_0015D7D8;
extern void *func_0011D380(void *, const void *, u32);
extern void func_001BAC40(u32 *);

void func_0015D7D8(u32 *context, const void *data, u32 size) {
    const u8 *input = data;
    u32 index;
    u32 partLen;

    index = context[4] & 0x3F;
    if ((context[4] += size) < size) {
        context[5]++;
    }
    partLen = 64 - index;
    if (size >= partLen) {
        func_0011D380((u8 *)(context + 6) + index, input, partLen);
        index = 0;
        func_001BAC40(context);
        size -= partLen;
        input += partLen;
        while (size >= 64) {
            *(Block_0015D7D8 *)(context + 6) = *(Block_0015D7D8 *)input;
            size -= 64;
            input += 64;
            func_001BAC40(context);
        }
    }
    func_0011D380((u8 *)(context + 6) + index, input, size);
}
/* localdecomp:end func_0015D7D8 */
/* localdecomp:start func_0015D938 */
extern u8 D_001A2A08[];
extern void *func_001BB9F0(void *, const void *, u32);
extern void *func_0011D534(void *, s32, u32);

void func_0015D938(u8 *digest, u32 *context) {
    u8 bits[8];
    u32 count[2];
    u32 index;
    u32 padLen;

    count[0] = context[4];
    count[1] = context[5];
    index = count[0] & 0x3F;
    padLen = (index < 56) ? (56 - index) : (120 - index);
    func_0015D7D8(context, D_001A2A08, padLen);
    count[1] = (count[1] << 3) + (count[0] >> 29);
    count[0] = count[0] << 3;
    func_001BB9F0(bits, count, 8);
    func_0015D7D8(context, bits, 8);
    func_001BB9F0(digest, context, 16);
    func_0011D534(context, 0, 0x58);
}
/* localdecomp:end func_0015D938 */
