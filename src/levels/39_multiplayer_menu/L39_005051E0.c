#include "common.h"

LINKER_REMNANT("asm/levels", func_L39_005051E0);

LINKER_REMNANT("asm/levels", func_L39_005051E8);

/* localdecomp:start func_L39_005051F0 */
/* FAILED: 16-byte sd save slots (library-code signature); prototypes/body below are a draft */
extern u8 D_L39_00453D48[];
extern void func_L39_004DFB38(void *);
extern void func_L39_004DFB88(void *, void *, void *);
extern void func_L39_004E00C8(void *, void *);
extern void func_0011D534(void *, s32, s32);

/* digest_buffer_oneshot: Hashes a buffer in one call: initialises a local 0x5C-byte digest context, feeds it the data, writes the digest to the output (a static buffer when none is given) and wipes the context.
 * Parameters: arg0 the data, arg1 its length, arg2 the output (or 0). Returns the output. */
void *func_L39_005051F0(void *data, void *len, void *out) {
    u8 local[0x5C];
    if (out == 0) {
        out = D_L39_00453D48;
    }
    func_L39_004DFB38(local);
    func_L39_004DFB88(local, data, len);
    func_L39_004E00C8(out, local);
    func_0011D534(local, 0, 0x5C);
    return out;
}
/* localdecomp:end func_L39_005051F0 */

/* localdecomp:start func_L39_00505270 */
typedef struct {
    u8 pad0[0xC];
    void *fC;
} S_00505270;
extern S_00505270 *D_0019D880 __attribute__((section(".data")));
extern u8 D_L39_004795B8[];
extern u8 D_L39_004795D0[];
extern void *func_L39_0050C218(void);
extern s32 func_L39_0050C230(void *, s32, void *, s32);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern void func_0011D534(void *, s32, s32);
extern s32 func_00120884(void *);
extern void func_0011AF90(void *, void *, s32);

/* PEM_def_callback: Default password callback: asks for a pass phrase with the default prompt into the buffer and repeats until it is at least 4 characters long.
 * Parameters: arg0 the buffer, arg1 its size, arg2 the verify flag. Returns the length, or -1 when reading fails (ERR reason 0x6D). */
s32 func_L39_00505270(void *buf, s32 num, s32 verify) {
    void *prompt;
    s32 len;

    prompt = func_L39_0050C218();
    if (prompt == 0) {
        prompt = D_L39_004795B8;
    }
    while (1) {
        if (func_L39_0050C230(buf, num, prompt, verify) != 0) {
            func_L39_004BC6C8(9, 0x77, 0x6D, 0, 0);
            func_0011D534(buf, 0, num);
            return -1;
        }
        len = func_00120884(buf);
        if (len >= 4) {
            return len;
        }
        func_0011AF90(D_0019D880->fC, D_L39_004795D0, 4);
    }
}
/* localdecomp:end func_L39_00505270 */

/* localdecomp:start func_L39_00505360 */
typedef struct {
    void *f0;
    void *f4;
    void *f8;
    int (*fC)(void *, int, int, int, int, int, int, int);
} Type1;
typedef struct {
    Type1 *f0;
} Type2;

/* from rac4-decomp's func_L00_0051EC00, renamed, constants adapted */
/* method_ctrl_10: Calls the method at +0xC of the object's method table with the command number 10 and six pass-through arguments.
 * Parameters: arg0 the object, arg1 to arg6 the arguments. Returns what the method returns. */
int func_L39_00505360(Type2 *obj, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6) {
    return obj->f0->fC(obj, 10, arg1, arg2, arg3, arg4, arg5, arg6);
}
/* localdecomp:end func_L39_00505360 */

/* localdecomp:start func_L39_005053B0 */
extern u8 D_L39_0046EBB0[];
/* rsa_method_table: Returns the address of a method table (D_L39_0046EBB0), the one used by the padding functions below. */
void *func_L39_005053B0(void) {
    return D_L39_0046EBB0;
}
/* localdecomp:end func_L39_005053B0 */

/* localdecomp:start func_L39_005053C0 */
extern s32 func_L39_004E42D8(void *, u8 *, s32, u8 *, s32, s32);
extern s32 func_L39_004E4FC8(void *, u8 *, s32);

/* RSA_padding_add_SSLv23: Builds the SSLv2 compatible block 00 02 <random non-zero bytes> 03 03 03 03 03 03 03 03 00 <data> in out, right aligned to max bytes. Without flag 0x800 it uses the plain PKCS#1 type 2 padding.
 * Parameters: rng the random source, out the block, max its size, in the data, inlen its length, flags. Returns 0 on success, 1 when the data is too long, 2 without a random source. */
s32 func_L39_005053C0(void *rand, u8 *out, s32 tlen, u8 *from, s32 flen, s32 flags) {
    s32 idx;
    s32 j;
    u8 *p;

    if (!(flags & 0x800)) {
        return func_L39_004E42D8(rand, out, tlen, from, flen, flags & ~0x800);
    }
    if (rand == 0) {
        return 2;
    }
    if (tlen < flen + 11) {
        return 1;
    }
    p = out + tlen - flen;
    for (idx = flen - 1; idx >= 0; idx--) {
        p[idx] = from[idx];
    }
    p = out;
    *p++ = 0;
    *p++ = 2;
    j = tlen - 3 - flen - 8;
    func_L39_004E4FC8(rand, p, j);
    for (idx = 0; idx < j; idx++) {
        if (p[idx] == 0) {
            func_L39_004E4FC8(rand, &p[idx], 1);
            idx--;
        }
    }
    p += j;
    func_0011D534(p, 3, 8);
    p[8] = 0;
    return 0;
}
/* localdecomp:end func_L39_005053C0 */

/* localdecomp:start func_L39_00505508 */
extern s32 func_L39_004E43F0(u8 *, s32 *, u8 *, s32, s32, s32);

/* RSA_padding_check_SSLv23: Checks and removes the SSLv23 padding block (02, random bytes, eight 03 bytes, 00) and copies out the data. Without flag 0x800 it uses the plain PKCS#1 check.
 * Parameters: out the data, outlen receives its length, in the block, inlen its length, max the output size, flags. Returns 0 on success, 2 on a bad block. */
s32 func_L39_00505508(u8 *out, s32 *outlen, u8 *in, s32 flen, s32 num, s32 flags)
{
    s32 i;
    s32 j;
    u8 *p;
    u8 *end;

    if (!(flags & 0x800)) {
        return func_L39_004E43F0(out, outlen, in, flen, num, flags & ~0x800);
    }
    if (flen >= num || flen < 10) {
        goto err;
    }
    p = in;
    end = p + flen;
    if (*p != 2) {
        goto err;
    }
    for (i = 1; i < flen && in[i] != 0; i++) {
    }
    if (i < 9 || i == flen) {
        goto err;
    }
    for (j = i - 8; j < i; j++) {
        if (in[j] != 3) {
            goto err;
        }
    }
    p = in + (i + 1);
    *outlen = end - p;
    while (p != end) {
        *out++ = *p++;
    }
    return 0;
err:
    return 2;
}
/* localdecomp:end func_L39_00505508 */

/* localdecomp:start func_L39_00505620 */
extern s32 func_00120884(void *);
extern void *func_0011D380(void *, const void *, u32);

/* asn1_encode_digest_info: Writes a DER DigestInfo: SEQUENCE { SEQUENCE { OBJECT IDENTIFIER (bytes in str), NULL }, OCTET STRING (len bytes) }. Only short lengths are handled.
 * Parameters: buf the output, out receives the total length, size the buffer size, str the encoded OID content, data the digest, len its length. Returns 0 on success, 1 when the buffer is too small. */
s32 func_L39_00505620(u8 *out_buf, s32 *total_len, s32 size, u8 *oid, void *digest, s32 len) {
    s32 oid_len;
    s32 body_len;
    s32 l2;
    u8 *q;
    s32 fixed_len;

    oid_len = func_00120884(oid);
    fixed_len = len + 8;
    body_len = oid_len + fixed_len;
    *total_len = body_len + 2;
    if (size < *total_len) {
        return 1;
    }
    l2 = body_len - 4;
    out_buf[0] = 0x30;
    out_buf[1] = body_len;
    out_buf[2] = 0x30;
    body_len = l2 - len;
    out_buf[3] = body_len;
    out_buf[4] = 6;
    out_buf[5] = oid_len;
    func_0011D380(out_buf + 6, oid, oid_len);
    q = out_buf + 6 + oid_len;
    q[0] = 5;
    q[1] = 0;
    q[2] = 4;
    q[3] = len;
    func_0011D380(q + 4, digest, len);
    return 0;
}
/* localdecomp:end func_L39_00505620 */

/* localdecomp:start func_L39_00505718 */
/* Library code (Sony ee-gcc 2.9: 16-byte save slots): the file's flags are @ee29 -O2 -G8 -fno-strict-aliasing.
   From rac4-decomp's func_L00_00541528 (the same wrapper). In NTSC-U this call goes to another copy of
   func_L39_00505BB8 (jal 0x5059b8, where the catalogue's place resolves to 0x4c2258), so it is called through an alias
   named for this function's address (docs/build/levels.md, "an alias of one of these"). */
extern s32 func_L39_00505BB8_00505718(void);
extern s32 func_L39_0050C338(s32, s32, s32, s32, s32, s32);

/* call_with_default_method: Calls func_L39_0050C338 with no first argument, the result of func_L39_00505BB8 (a default method) and four pass-through arguments.
 * Parameters: arg0 to arg3 the arguments. Returns the result. */
s32 func_L39_00505718(s32 a, s32 b, s32 c, s32 d)
{
    return func_L39_0050C338(0, func_L39_00505BB8_00505718(), a, b, c, d);
}
/* localdecomp:end func_L39_00505718 */

/* localdecomp:start func_L39_00505780 */
typedef struct {
    s32 pad[5];
    s32 f14;
} S_505780;

extern void *func_L39_004BEED8(s32);
extern void func_0011D534(void *, s32, s32);

/* record_0x18_new: Allocates a zeroed 0x18-byte record with its field at +0x14 set to 1.
 * Returns it, or 0 when out of memory. */
S_505780 *func_L39_00505780(void) {
    S_505780 *rec = func_L39_004BEED8(0x18);
    if (rec == 0) {
        return 0;
    }
    func_0011D534(rec, 0, 0x18);
    rec->f14 = 1;
    return rec;
}
/* localdecomp:end func_L39_00505780 */

/* localdecomp:start func_L39_005057D0 */
s32 func_L39_004E4578(void *, s32, s32, s32, s32, s32);

/* copy_with_flags: Calls func_L39_004E4578 with the words of arg1 (+0, +4, +0xC, +0x10) and a flag value that is 2 when either arg1's flags (+0x14) or arg2 has bit 1, then copies the word at +8 of arg1 into arg0.
 * Parameters: arg0 the destination, arg1 the source, arg2 the flags. */
void func_L39_005057D0(void *dst, void *src, s32 flags) {
    s32 copy_flags;
    if (((*(s32 *)((u8 *)(src) + 0x14)) & 2) || (copy_flags = 0, ((flags & 2) != 0))) {
        copy_flags = 2;
    }
    func_L39_004E4578(dst, (*(s32 *)((u8 *)(src) + 0)), (*(s32 *)((u8 *)(src) + 4)), (*(s32 *)((u8 *)(src) + 0xC)), (*(s32 *)((u8 *)(src) + 0x10)), copy_flags);
    (*(s32 *)((u8 *)(dst) + 8)) = (s32) (*(s32 *)((u8 *)(src) + 8));
}
/* localdecomp:end func_L39_005057D0 */

/* localdecomp:start func_L39_00505838 */
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 *fC;
    s32 f10;
    s32 f14;
} Item_00505838;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    Item_00505838 **fC;
    u8 *f10;
} S_00505838;

extern void *func_L39_004BEED8(s32);
extern void func_L39_004BEF28(void *);
extern void *func_0011D380(void *, const void *, u32);

/* items_data_compact: Joins the separately allocated data of the items in a list into one block: sums the lengths, allocates the block, copies each item's data into it (freeing the old copy when the item owned it, flag 2), and keeps the block pointer at +0x10. Returns 0, or 2 when out of memory.
 * Parameters: a0 the list (item count at +4, item array at +0xC), a1 unused. */
s32 func_L39_00505838(s32 list_arg, s32 a1) {
    S_00505838 *list = (S_00505838 *)list_arg;
    s32 total_len = 0;
    Item_00505838 **items = list->fC;
    Item_00505838 *item;
    u8 *block;
    u8 *out;
    s32 i;

    for (i = 0; i < list->f4; i++) {
        if (items[i]->fC != 0) {
            total_len += items[i]->f10;
        }
    }
    out = func_L39_004BEED8(total_len);
    if (out == 0) {
        return 2;
    }
    block = out;
    for (i = 0; i < list->f4; i++) {
        item = items[i];
        if (item->fC != 0 && item->f10 != 0) {
            func_0011D380(out, item->fC, item->f10);
            if (item->f14 & 2) {
                func_L39_004BEF28(item->fC);
            }
            item->fC = out;
            item->f14 &= ~2;
            out += item->f10;
        }
    }
    if (list->f10 != 0) {
        func_L39_004BEF28(list->f10);
    }
    list->f10 = block;
    return 0;
}
/* localdecomp:end func_L39_00505838 */

LINKER_REMNANT("asm/levels", func_L39_00505978);

/* localdecomp:start func_L39_00505980 */
extern s32 D_L39_00453D58[];
extern s32 D_L39_00453D5C[];
extern s32 D_L39_00453D60[];
extern u32 D_L39_0046EBD0[];

/* trace_min_site: Debug trace: records the arguments (a name, a line and a count) when arg0 is lower than the lowest value recorded so far (D_L39_0046EBD0). Returns 0.
 * Parameters: arg0 the key, arg1, arg2, arg3 the values kept. */
s32 func_L39_00505980(u32 key, s32 name, s32 line, s32 count) {
    if (key < (u32) D_L39_0046EBD0[0]) {
        D_L39_0046EBD0[0] = key;
        D_L39_00453D60[0] = name;
        D_L39_00453D58[0] = line;
        D_L39_00453D5C[0] = count;
    }
    return 0;
}
/* localdecomp:end func_L39_00505980 */

/* localdecomp:start func_L39_005059C0 */
typedef struct {
    s32 f0;
    void *f4;
    void *f8;
    s32 fC;
    s32 f10;
    s32 f14;
    s32 f18;
} S_005059C0;

extern void *func_L39_004BEED8(s32);
extern void func_L39_004BC6C8(s32, s32, s32, s32, s32);
extern void func_0011D534(void *, s32, s32);
extern void *func_L39_004E47A8(void);
extern s32 func_L39_004E5090(void);
extern void func_L39_004E48A8(void *, s32, s32, s32, s32, s32, s32);
extern void func_L39_004E47F8(void *);
extern void func_L39_004BEF28(void *);

/* rsa_new_from_method: Allocates a 0x1C-byte record for a non-null owner arg0 and builds its part from func_L39_004E47A8 (configured twice with func_L39_004E48A8); the record is freed again on failure.
 * Parameter arg0 the owner. Returns the record, or 0 on failure (reasons 0xE null argument, 0x21 out of memory, in library 4). */
S_005059C0 *func_L39_005059C0(void *owner) {
    S_005059C0 *rec;
    S_005059C0 *ret = 0;

    if (owner == 0) {
        func_L39_004BC6C8(4, 0x6B, 0xE, 0, 0);
        return 0;
    }
    rec = func_L39_004BEED8(0x1C);
    if (rec == 0) {
        func_L39_004BC6C8(4, 0x6B, 0x21, 0, 0);
        return 0;
    }
    func_0011D534(rec, 0, 0x1C);
    rec->f8 = owner;
    rec->f10 = 1;
    rec->fC = 0;
    rec->f18 = 0;
    rec->f4 = func_L39_004E47A8();
    if (rec->f4 != 0) {
        rec->f10 = 1;
        func_L39_004E48A8(rec->f4, 1, 2, 0, func_L39_004E5090(), 0, 0);
        func_L39_004E48A8(rec->f4, 1, 3, 0, 0, 0, 0);
        ret = rec;
        rec = 0;
    }
    if (rec != 0) {
        if (rec->f4 != 0) {
            func_L39_004E47F8(rec->f4);
        }
        func_L39_004BEF28(rec);
    }
    return ret;
}
/* localdecomp:end func_L39_005059C0 */

/* localdecomp:start func_L39_00505AE8 */
typedef struct {
    s32 f0;
    s32 f4;
} S_00505AE8;
extern S_00505AE8 *func_L39_004EA4A8(void);
extern s32 func_L39_0050C430(s32, s32, s32, void *);
extern s32 func_L39_00505838(s32, s32);
extern void func_L39_004EA410(S_00505AE8 *);

/* d2i_RSAPublicKey: Decodes a DER RSA public key into an RSA object (creating one when needed), then joins its data into one block with items_data_compact. d2i_PublicKey calls it for key type 6.
 * Parameters: arg0 an optional in/out object, arg1 the in/out read pointer, arg2 the bytes available. Returns the object, or 0 on error. */
S_00505AE8 *func_L39_00505AE8(S_00505AE8 **out_key, s32 *pp, s32 length) {
    S_00505AE8 *rsa = 0;
    s32 local;

    if (out_key != 0) {
        rsa = *out_key;
    }
    if (rsa == 0) {
        rsa = func_L39_004EA4A8();
        if (rsa == 0) {
            goto out;
        }
    }
    if (func_L39_0050C430(rsa->f4, *pp, length, &local) != 0 || func_L39_00505838(rsa->f4, 0) != 0) {
        if (out_key == 0 || rsa != *out_key) {
            func_L39_004EA410(rsa);
        }
        rsa = 0;
    }
out:
    if (out_key != 0 && rsa != 0) {
        *out_key = rsa;
    }
    return rsa;
}
/* localdecomp:end func_L39_00505AE8 */
