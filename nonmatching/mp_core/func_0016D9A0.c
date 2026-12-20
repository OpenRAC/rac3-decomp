/* Near miss of func_0016D9A0 (src/mp_core/16D650.c), flags @ee296 @newas -O2 -G0 (the file's
   line): 17 diff (tools/check.py --target mp_core), all in the two places that cap the length
   at 0x1F3 (requests 0 and 13), plus the register choice they push onto request 12.
   What differs: the original loads the length into a register, keeps it with
   `sltiu; movz` against 0x1F3 and stores it back unconditionally; here request 0 keeps
   the `if` as a branch with two stores (`bnel`), and request 13 (a ?: expression) is
   folded into a minimum, `sltiu 0x1F4; movn`, where the original compares with `sltu`
   against the constant in a register. A register copy of the length, a block-local
   copy, the ?: spelled either way, `> 0x1F2` and a combined `out[0] = length = ...`
   give 22 to 73.
   It is the debug service of channel 29: the request byte, its sequence and an address,
   then a length; it answers with memory reads (0) and searches (12), 16-byte digests of
   memory through the D_001A1DE0 table (1, 2, and keyed with the rest of the request 5, 6),
   the counters (3, 4, 10), the thread list (11), two addresses (8, 9), the same reads and
   digests of a buffer func_0016A1B0 hands out (13 to 17), and from 18 to 22 the same again
   with the address and length first asked through func_0016A270 (queries "4" and "5" on
   the name in the request) and the buffer decoded by func_0016A410; 23 to 28 return one
   value of func_0016A270 each. The answer goes out through func_0016CA28 with the request
   byte, the sequence and address, then the result. */
#include "common.h"
#include "structs/mp_dme_item.h"

/* The client key table at D_001A1DE0, as 16D650.c declares it. */
typedef struct {
    u8 pad00[0x2C];
    void (*setKey)(u32 id, u32 channel, u8 *key);
} ClientKeyApi;

extern ClientKeyApi *D_001A1DE0;

/* The slots of D_001A1DE0 the debug service calls: two digests and two keyed digests. */
typedef struct {
    u8 pad00[0x64];
    s32 (*digest)(const void *data, u32 size, u8 *out, u32 outSize);
    s32 (*digestDefault)(const void *data, u32 size, u8 *out);
    s32 (*keyedDigest)(const u8 *key, u32 keySize, const void *data, u32 size, u8 *out, u32 outSize);
    s32 (*keyedDigestDefault)(const u8 *key, u32 keySize, const void *data, u32 size, u8 *out);
} DigestApi_16D9A0;

/* The answer: the request byte, its sequence and address, then the result words. */
typedef struct {
    u8 pad00[3];
    u8 op;
    u32 sequence;
    u32 address;
    u32 data[0x7D];
} DebugReply_16D9A0;

typedef struct {
    void *base;
    void *data;
} DebugBuffer_16D9A0;

extern u8 D_001A2AC0[];
extern char D_001BC038[];
extern char D_001BC040[];
extern char D_001BC048[];
extern char D_001BC050[];
extern char D_001BC058[];
extern char D_001BC060[];
extern s32 func_0016EA98();
extern s32 func_00152478(u8 *dst, u32 value);
extern s32 func_001524B0(u8 *src, u32 *value);
extern void *func_0011D380(void *, const void *, u32);
extern void *func_0011D534(void *, s32, u32);
extern s32 func_00169E08(s32 *count);
extern s32 func_00169FA8(s32 *outCount);
extern s32 func_0016A030(s32 *outCount);
extern s32 func_0016A0C8(s32 handle, ThreadStatus *output, u32 capacity, u32 *written);
extern s32 func_0016A1B0(void *context, s32 index, DebugBuffer_16D9A0 *entry);
extern s32 func_0016A250();
extern s32 func_0016A270(const char *path, const char *arguments, u32 *result);
extern s32 func_0016A410(u32 *code, u32 size);
extern s32 func_0016CA28(void *, s32, s32, const void *, u32, s32);

/* The debug service on channel 29: memory reads and searches, digests of memory or of the
   files named by keys "4" and "5", the thread list and the counters, each answered with
   the request byte, its sequence and address. */
s32 func_0016D9A0(void *conn, s32 type, u8 *data, u32 size) {
    DebugReply_16D9A0 reply;
    DebugBuffer_16D9A0 entry;
    u32 sequence;
    u32 address;
    u32 length;
    u32 count;
    u32 *out;
    u8 *msg;
    u32 op;
    u32 n;
    s32 decode = 0;
    u32 skip;
    u32 i;
    u32 j;
    u8 *found;

    if (size < 13) {
        return 0;
    }
    op = *data++;
    func_001524B0(data, &sequence);
    data += 4;
    func_001524B0(data, &address);
    data += 4;
    size -= 13;
    func_001524B0(data, &length);
    data += 4;
    n = 9;
    msg = &reply.op;
    out = reply.data;
    *msg = op;
    count = 0;
    skip = 0;
    reply.sequence = sequence;
    reply.address = address;
    out[0] = 16;
    switch (op) {
    case 0:
        if (length >= 0x1F3) {
            length = 0x1F3;
        }
        out[0] = length;
        func_0011D380(out + 1, (void *)address, length);
        n = length + 13;
        break;
    case 1:
        n = 29;
        ((DigestApi_16D9A0 *)D_001A1DE0)->digest((void *)address, length, (u8 *)(out + 1), 16);
        break;
    case 2:
        n = 29;
        ((DigestApi_16D9A0 *)D_001A1DE0)->digestDefault((void *)address, length, (u8 *)(out + 1));
        break;
    case 3:
        func_00169FA8((s32 *)&count);
        n = 13;
        out[0] = count;
        break;
    case 4:
        func_0016A030((s32 *)&count);
        n = 13;
        out[0] = count;
        break;
    case 5:
        n = 29;
        ((DigestApi_16D9A0 *)D_001A1DE0)->keyedDigest(data, size, (void *)address, length, (u8 *)(out + 1), 16);
        break;
    case 6:
        n = 29;
        ((DigestApi_16D9A0 *)D_001A1DE0)->keyedDigestDefault(data, size, (void *)address, length, (u8 *)(out + 1));
        break;
    case 8:
        out[0] = 4;
        out[1] = (u32)D_001A2AC0;
        n = 17;
        break;
    case 9:
        out[0] = 4;
        out[1] = (u32)func_0016EA98;
        n = 17;
        break;
    case 10:
        func_00169E08((s32 *)&count);
        n = 13;
        out[0] = count;
        break;
    case 11:
        func_0016A0C8(address, (ThreadStatus *)(out + 1), 0x1F3, &count);
        out[0] = count;
        n = count + 13;
        break;
    case 12:
        *out++ = 4;
        found = 0;
        for (i = 0, j = 0; i < length && j < size; i++, j++) {
            if (((u8 *)address)[i] != data[j]) {
                j = 0;
                found = 0;
            } else if (found == 0) {
                found = (u8 *)address + i;
            }
        }
        *out = (u32)found;
        n = 17;
        break;
    case 18:
        func_0016A270(D_001BC038, (char *)data, &address);
        func_0016A270(D_001BC040, (char *)data, &length);
        decode = 1;
    case 13:
        length = length < 0x1F3 ? length : 0x1F3;
        func_00152478((u8 *)out++, length);
        func_0016A1B0((void *)address, length, &entry);
        if (entry.data != 0) {
            if (decode) {
                func_0016A410(entry.data, length);
            }
            func_0011D380(out, entry.data, length);
            func_0016A250(&entry);
        } else {
            func_0011D534(out, 0, length);
        }
        n = length + 13;
        break;
    case 19:
        func_0016A270(D_001BC038, (char *)data, &address);
        func_0016A270(D_001BC040, (char *)data, &length);
        decode = 1;
    case 14:
        func_00152478((u8 *)out++, 16);
        func_0016A1B0((void *)address, length, &entry);
        if (entry.data != 0) {
            if (decode) {
                func_0016A410(entry.data, length);
            }
            ((DigestApi_16D9A0 *)D_001A1DE0)->digest(entry.data, length, (u8 *)out, 16);
            func_0016A250(&entry);
        } else {
            func_0011D534(out, 0, 16);
        }
        n = 29;
        break;
    case 20:
        func_0016A270(D_001BC038, (char *)data, &address);
        func_0016A270(D_001BC040, (char *)data, &length);
        decode = 1;
    case 15:
        func_00152478((u8 *)out++, 16);
        func_0016A1B0((void *)address, length, &entry);
        if (entry.data != 0) {
            if (decode) {
                func_0016A410(entry.data, length);
            }
            ((DigestApi_16D9A0 *)D_001A1DE0)->digestDefault(entry.data, length, (u8 *)out);
            func_0016A250(&entry);
        } else {
            func_0011D534(out, 0, 16);
        }
        n = 29;
        break;
    case 21:
        func_0016A270(D_001BC038, (char *)data, &address);
        func_0016A270(D_001BC040, (char *)data, &length);
        while (data[skip] != 0) {
            skip++;
            if (skip >= size) {
                func_0011D534(out, 0, 16);
                n = 25;
                break;
            }
        }
        skip++;
        decode = 1;
    case 16:
        func_00152478((u8 *)out++, 16);
        n += 4;
        func_0016A1B0((void *)address, length, &entry);
        if (entry.data != 0) {
            if (decode) {
                func_0016A410(entry.data, length);
            }
            ((DigestApi_16D9A0 *)D_001A1DE0)->keyedDigest(data + skip, size - skip, entry.data, length, (u8 *)out, 16);
            func_0016A250(&entry);
        } else {
            func_0011D534(out, 0, 16);
        }
        n += 16;
        break;
    case 22:
        func_0016A270(D_001BC038, (char *)data, &address);
        func_0016A270(D_001BC040, (char *)data, &length);
        while (data[skip] != 0) {
            skip++;
            if (skip >= size) {
                func_0011D534(out, 0, 16);
                n = 25;
                break;
            }
        }
        skip++;
        decode = 1;
    case 17:
        func_00152478((u8 *)out++, 16);
        n += 4;
        func_0016A1B0((void *)address, length, &entry);
        if (entry.data != 0) {
            if (decode) {
                func_0016A410(entry.data, length);
            }
            ((DigestApi_16D9A0 *)D_001A1DE0)->keyedDigestDefault(data + skip, size - skip, entry.data, length, (u8 *)out);
            func_0016A250(&entry);
        } else {
            func_0011D534(out, 0, 16);
        }
        n += 16;
        break;
    case 23:
        func_0016A270(D_001BC048, 0, &count);
        func_00152478((u8 *)out, count);
        n = 13;
        break;
    case 24:
        func_0016A270(D_001BC038, (char *)data, &count);
        func_00152478((u8 *)out, count);
        n = 13;
        break;
    case 25:
        func_0016A270(D_001BC040, (char *)data, &count);
        func_00152478((u8 *)out, count);
        n = 13;
        break;
    case 26:
        func_0016A270(D_001BC050, 0, &count);
        func_00152478((u8 *)out, count);
        n = 13;
        break;
    case 27:
        func_0016A270(D_001BC058, 0, &count);
        func_00152478((u8 *)out, count);
        n = 13;
        break;
    case 28:
        func_0016A270(D_001BC060, 0, &count);
        func_00152478((u8 *)out, count);
        n = 13;
        break;
    default:
        out[0] = 0;
        n = 13;
        break;
    }
    func_0016CA28(conn, 0x1D, 0xFFFF, msg, n, 0);
    return 0;
}
