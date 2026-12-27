#include "common.h"
#include "structs/mp_core_records.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void rt_sha1_select_order(s32 *);
/* --- end of declarations from other files --- */

extern u16 rt_sha1_order_marker;

/* localdecomp:start rt_sha1_select_order */
/* Set out to one if the mode marker's high byte is 0x23 or zero otherwise. */
void rt_sha1_select_order(s32 *out) {
    if ((rt_sha1_order_marker >> 8) == 0x23) {
        *out = 1;
    } else {
        *out = 0;
    }
}
/* localdecomp:end rt_sha1_select_order */

extern void func_0015D798(struct Class0015d798Record *state);
extern void func_0015D7D8(struct Class0015d7d8Context *, const void *, u32);
extern void func_0015D938(u8 *, struct Class0015d7d8Context *);

/* localdecomp:start func_0015D6A8 */
/* rt_md5: Hash size bytes of data into a 16-byte digest using the four-word digest state. */
void func_0015D6A8(const void *data, u32 size, u8 *digest) {
    u32 state[22];

    func_0015D798(state);
    func_0015D7D8(state, data, size);
    func_0015D938(digest, state);
}
/* localdecomp:end func_0015D6A8 */


/* localdecomp:start func_0015D708 */
/* rt_md5_prefixed: Hash keySize bytes of optional key followed by dataSize bytes of data. Write
 * the 16-byte digest to out. */
void func_0015D708(const void *key, u32 keySize, const void *data, u32 dataSize, u8 *out)
{
    u32 ctx[24];

    func_0015D798(ctx);
    if (key && keySize) {
        func_0015D7D8(ctx, key, keySize);
    }
    func_0015D7D8(ctx, data, dataSize);
    func_0015D938(out, ctx);
}
/* localdecomp:end func_0015D708 */

/* localdecomp:start func_0015D798 */
/* rt_md5_init: Set the four initial digest words in state and clear its two-word byte count. */
void func_0015D798(struct Class0015d798Record *state) {
    state->unk_14 = 0;
    state->unk_10 = 0;
    state->unk_00 = 0x67452301;
    state->unk_04 = 0xEFCDAB89;
    state->unk_08 = 0x98BADCFE;
    state->unk_0C = 0x10325476;
}
/* localdecomp:end func_0015D798 */

/* localdecomp:start func_0015D7D8 */
typedef struct {
    /* 0x00 */ u8 bytes[64];
} DigestBlock;
extern void *func_0011D380(void *, const void *, u32);
extern void func_001BAC40(struct Class0015d7d8Context *);

/* rt_md5_update: Feed size bytes of data to context. Count bytes and submit complete 64-byte
 * blocks to the digest transform. */
void func_0015D7D8(struct Class0015d7d8Context *context, const void *data, u32 size) {
    const u8 *input = data;
    u32 index;
    u32 partLen;

    index = context->unk_10 & 0x3F;
    if ((context->unk_10 += size) < size) {
        context->counter++;
    }
    partLen = 64 - index;
    if (size >= partLen) {
        func_0011D380((u8 *)((u32 *)context + 6) + index, input, partLen);
        index = 0;
        func_001BAC40(context);
        size -= partLen;
        input += partLen;
        while (size >= 64) {
            *(DigestBlock *)&((u32 *)context)[6] = *(DigestBlock *)input;
            size -= 64;
            input += 64;
            func_001BAC40(context);
        }
    }
    func_0011D380((u8 *)((u32 *)context + 6) + index, input, size);
}
/* localdecomp:end func_0015D7D8 */
/* localdecomp:start func_0015D938 */
extern u8 rt_digest_padding[];
extern void *func_001BB9F0(void *, const void *, u32);
extern void *func_0011D534(void *, s32, u32);

/* rt_md5_final: Append padding and the bit count to context, serialize the 16-byte digest and
 * clear the state. */
void func_0015D938(u8 *digest, struct Class0015d7d8Context *context) {
    u8 bits[8];
    u32 count[2];
    u32 index;
    u32 padLen;

    count[0] = context->unk_10;
    count[1] = context->counter;
    index = count[0] & 0x3F;
    padLen = (index < 56) ? (56 - index) : (120 - index);
    func_0015D7D8(context, rt_digest_padding, padLen);
    count[1] = (count[1] << 3) + (count[0] >> 29);
    count[0] = count[0] << 3;
    func_001BB9F0(bits, count, 8);
    func_0015D7D8(context, bits, 8);
    func_001BB9F0(digest, context, 16);
    func_0011D534(context, 0, 0x58);
}
/* localdecomp:end func_0015D938 */
