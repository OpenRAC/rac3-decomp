#include "common.h"

/* localdecomp:start func_L39_004D4700 */
extern s32 func_L39_004D1DC8(s32, s32, s32, s32, s32, s32, s32);

/* dnas_encode_record_block: Encode one input block with the record material into output. Return
 * zero or -1. */
s32 func_L39_004D4700(s32 output, s32 input, s32 material)
{
    return func_L39_004D1DC8(input, material, material + 8, material + 16, output, material + 24, 1);
}
/* localdecomp:end func_L39_004D4700 */

/* localdecomp:start func_L39_004D4730 */
#include "dnas.h"

extern void func_L39_004F7890(s32, s32, s32, u32);
extern s32 func_L39_004D0C78(void);
extern s32 func_L39_004D1C18(s32, s32, s32, s32);
extern s32 func_L39_004D1EF8(s32, s32, s32, s32, s32, s32);
extern u8 D_L39_0046A240[];
extern u8 D_L39_0046A260[];

/* copy_004D4730: Copy n bytes from the source to the destination. */
static __inline__ void copy_004D4730(u8 *dst, u8 *src, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

/* dnas_pack_record: Frame len input bytes and the identifier with the supplied key material and
 * type. Set outlen and return zero if the record fits and encodes in out, otherwise -1. */
s32 func_L39_004D4730(u8 *out, u32 capacity, u32 *outlen, u8 *input, u32 len, s32 key, s32 identifier, s32 material, s32 wrapping_key, u8 type)
{
    u8 scratch[capacity];
    u8 record_keys[32];
    u8 builtin_keys[32];
    s32 ret;
    u32 padded;
    u8 *cursor;
    u8 *fill;
    u8 *dst;
    u8 *second_block;
    u8 *builtin_keys_ptr;
    s32 i;
    u32 j;
    s32 k;
    u32 input_index;

    ret = -1;
    DNAS_BEGIN(func_L39_004D4730, 0, func_L39_004F7890);
    padded = (len + 7) / 8 * 8;
    *outlen = padded + 0x18;
    if (capacity < padded + 0x18) {
        *outlen = 0;
        goto wipe;
    }
    /* Layout before encryption: 8 random bytes (the first carries the type), 8 more random
       bytes, the 8-byte encoded identifier, then the input. */
    cursor = scratch;
    fill = scratch;
    for (i = 0; i < 8; i++) {
        fill[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
    }
    cursor[0] = cursor[0] * 4 + type;
    cursor += 8;
    for (i = 0; i < 8; i++) {
        cursor[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
    }
    cursor += 8;
    if (func_L39_004D4700((s32)cursor, identifier, material) < 0) {
        ret = -1;
        goto wipe;
    }
    dst = cursor + 8;
    for (input_index = 0; input_index < len; input_index++) {
        dst[input_index] = input[input_index];
    }
    if (func_L39_004D1C18(key, wrapping_key, (s32)record_keys, 4) < 0) {
        ret = -1;
        goto wipe;
    }
    second_block = scratch + 8;
    if (func_L39_004D1DC8((s32)second_block, (s32)(record_keys + 0x18), (s32)(record_keys + 8), (s32)(record_keys + 0x10), (s32)second_block, (s32)record_keys, (*outlen - 8) / 8) < 0) {
        ret = -1;
        goto wipe;
    }
    /* The encrypted second random block moves from offset 8 to the end of the record. */
    for (k = 0; k < 8; k++) {
        out[k] = scratch[k];
    }
    cursor = out + 8;
    copy_004D4730(cursor, scratch + 16, padded + 8);
    dst = out + padded + 16;
    for (k = 0; k < 8; k++) {
        dst[k] = second_block[k];
    }
    if (func_L39_004D1EF8((s32)(out + 0x18), (s32)out, (s32)(out + 0x10), (s32)(out + 0x18), (s32)cursor, (*outlen - 0x18) / 8) < 0) {
        ret = -1;
        goto wipe;
    }
    builtin_keys_ptr = builtin_keys;
    ret = -1;
    if (func_L39_004D1C18((s32)D_L39_0046A240, (s32)D_L39_0046A260, (s32)builtin_keys_ptr, 4) < 0) {
        goto wipe;
    }
    if (func_L39_004D1DC8((s32)cursor, (s32)builtin_keys_ptr, (s32)(builtin_keys_ptr + 0x10), (s32)(builtin_keys_ptr + 8), (s32)cursor, (s32)(builtin_keys_ptr + 0x18), (*outlen - 8) / 8) >= 0) {
        ret = 0;
    }
wipe:
    for (j = 0; j < capacity; j++) {
        scratch[j] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
    }
    fill = record_keys;
    for (i = 0; i < 32; i++) {
        fill[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
    }
    builtin_keys_ptr = builtin_keys;
    for (j = 0; j < 32; j++) {
        builtin_keys_ptr[j] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
    }
    DNAS_END(func_L39_004D4730, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004D4730 */

LINKER_REMNANT("asm/levels", func_L39_004D4D10);

/* localdecomp:start func_L39_004D4D18 */
#include "dnas.h"

extern void func_L39_004F7890(s32, s32, s32, u32);
extern s32 func_0012AA38(char *, s32);
extern s32 func_0012AE40(s32, s32, s32);
extern s32 func_0012ACC8(s32);

/* dnas_file_size: Open path and seek to the end. Return the file size or -1. */
s32 func_L39_004D4D18(char *path) {
    s32 ret = -1;
    s32 fd;
    s32 size;

    DNAS_BEGIN(func_L39_004D4D18, 0, func_L39_004F7890);
    fd = func_0012AA38(path, 1);
    if (fd >= 0) {
        size = func_0012AE40(fd, 0, 2);
        if (size >= 0 && func_0012ACC8(fd) >= 0) {
            ret = size;
            fd = -1;
        }
        if (fd >= 0) {
            func_0012ACC8(fd);
        }
    }
    DNAS_END(func_L39_004D4D18, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004D4D18 */

/* localdecomp:start func_L39_004D4E68 */
#include "dnas.h"

extern void func_L39_004F7890(s32, s32, s32, u32);
extern s32 func_L39_004D1CA0(void *, void *, void *, s32);
extern s32 func_L39_004D1F30(void *, void *, void *, void *, s32);
extern s32 func_L39_004D0C78(void);
extern u8 D_L39_0046A270[];
extern u8 D_L39_0046A268[];

/* dnas_decode_file_field: Decode the fixed 32-byte file field in place. Return zero or -1. */
s32 func_L39_004D4E68(void *field) {
    u8 key[16];
    s32 ret = -1;
    u32 i;
    u8 *scrub;

    DNAS_BEGIN(func_L39_004D4E68, 0, func_L39_004F7890);
    if (func_L39_004D1CA0(D_L39_0046A270, D_L39_0046A268, key, 1) >= 0) {
        if (func_L39_004D1F30(field, key, field, D_L39_0046A268, 4) >= 0) {
            ret = 0;
        }
    }
    scrub = key;
    for (i = 0; i < 8; i++) {
        scrub[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
    }
    DNAS_END(func_L39_004D4E68, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004D4E68 */

/* localdecomp:start func_L39_004D5030 */
#include "dnas.h"

extern void func_L39_004F7890(s32, s32, s32, u32);
extern s32 func_L39_004D4D18(char *);
extern s32 func_0012AA38(char *, s32);
extern s32 func_0012AE40(s32, s32, s32);
extern s32 func_0012B080(s32, void *, s32);
extern s32 func_0012ACC8(s32);

/* dnas_read_file_trailer: Read the last 160 bytes of path into field and signature. Return zero
 * only on complete reads and close, otherwise -1. */
s32 func_L39_004D5030(char *path, void *field, void *signature) {
    s32 fd = -1;
    s32 ret = -1;
    s32 size;

    DNAS_BEGIN(func_L39_004D5030, 0, func_L39_004F7890);
    size = func_L39_004D4D18(path);
    if (size >= 0) {
        fd = func_0012AA38(path, 1);
        if (fd >= 0 && func_0012AE40(fd, size - 0xA0, 0) >= 0
            && func_0012B080(fd, field, 0x20) == 0x20
            && func_0012AE40(fd, size - 0x80, 0) >= 0
            && func_0012B080(fd, signature, 0x80) == 0x80
            && func_0012ACC8(fd) >= 0) {
            fd = -1;
            ret = 0;
        }
    }
    if (fd >= 0) {
        func_0012ACC8(fd);
    }
    DNAS_END(func_L39_004D5030, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004D5030 */

LINKER_REMNANT("asm/levels", func_L39_004D51E8);

/* localdecomp:start func_L39_004D51F0 */
extern s32 func_00129C38(s32, s32, s32);
extern s32 func_00127108(s32);

/* dnas_rpc_bind: Bind client to the RPC service using mode. Retry until the server appears.
 * Return zero or -1. */
s32 func_L39_004D51F0(s32 *client, s32 service, s32 mode) {
    s32 attempt;
    s32 ret;

    attempt = 0;
    while (1) {
        if (++attempt > 1000) {
            ret = -1;
            break;
        }
        if (func_00129C38((s32)client, service, mode) < 0) {
            if (func_00127108(10000) < 0) {
                ret = -1;
                break;
            }
            continue;
        }
        if (client[0x24 / 4] != 0) {
            ret = 0;
            break;
        }
        if (func_00127108(10000) < 0) {
            ret = -1;
            break;
        }
    }
    return ret;
}
/* localdecomp:end func_L39_004D51F0 */

/* localdecomp:start func_L39_004D5288 */
extern s32 func_00129E18(void *, s32, s32, s32, s32, void *, s32, s32, s32);
extern s32 func_00127108(s32);

/* call the RPC, retrying up to 100 times with a 10 ms delay between tries */
/* dnas_rpc_call: Issue the RPC command with the supplied mode, buffers and completion callback.
 * Retry up to 100 times and return zero or -1. */
s32 func_L39_004D5288(void *client, s32 command, s32 mode, s32 request, s32 request_size, void *reply, s32 reply_size, s32 callback, s32 argument) {
    s32 attempt;
    s32 ret;

    attempt = 0;
    for (;;) {
        attempt++;
        if (attempt > 100) {
            ret = -1;
            break;
        }
        if (func_00129E18(client, command, mode, request, request_size, reply, reply_size, callback, argument) == 0) {
            ret = 0;
            break;
        }
        if (func_00127108(10000) < 0) {
            ret = -1;
            break;
        }
    }
    return ret;
}
/* localdecomp:end func_L39_004D5288 */

/* localdecomp:start func_L39_004D5370 */
extern u8 D_L39_00453FB0[];
extern s32 func_001262A0(s32);
extern s32 func_L39_004D5488(s32, s32, s32);

/* dnas_finish_operation: Close the transport, clear the session token and publish the error or
 * an aborted result. */
void func_L39_004D5370(s32 error, s32 aborted)
{
    u8 *session = D_L39_00453FB0;
    u8 *token = session + 0x10544;
    u32 i;

    (*(void (**)(void))(session + 0x10720))();
    for (i = 0; i < 0x20; i++) {
        token[i] = 0;
    }
    session = D_L39_00453FB0;
    func_001262A0(*(s32 *)(session + 0x106D4));
    func_L39_004D5488(0, aborted ? -1 : *(s32 *)(session + 0x106B4), error);
}
/* localdecomp:end func_L39_004D5370 */

/* localdecomp:start func_L39_004D5420 */
extern u8 D_L39_00453FB0[];
extern void func_L39_004D5370(s32, s32);
extern void func_001262B0(s32);
extern s32 func_001262A0(s32);
extern void func_00126280(s32);

/* dnas_reset_after_abort: Finish a cancelled operation, consume a pending wakeup and clear the
 * abort flag under lock. */
void func_L39_004D5420(void)
{
    u8 *session = D_L39_00453FB0;

    func_L39_004D5370(0, 1);
    func_001262B0(*(s32 *)(session + 0x106C4));
    func_001262A0(*(s32 *)(session + 0x106C8));
    *(s32 *)(session + 0x106F4) = 0;
    func_00126280(*(s32 *)(session + 0x106C8));
}
/* localdecomp:end func_L39_004D5420 */

/* localdecomp:start func_L39_004D5488 */
extern u8 D_L39_00453FB0[];
extern void func_001262B0(s32);

typedef struct {
    u8 pad0[0x10684];
    u8 result_class;
    u8 result_detail;
    u8 result_flags;
    u8 pad1[0x106B4 - 0x10687];
    s32 state;
    s32 pad2;
    s32 semB;
    s32 pad3;
    s32 semA;
    s32 lock;
} DnasState_004D5488;

typedef struct {
    s32 count;
    s32 maxCount;
    s32 initCount;
    s32 waitThreads;
    s32 attr;
    u32 option;
} SemaphoreStatus_004D5488;

typedef struct {
    s32 type;
    s32 result;
    s32 phase;
} PublicStatus_004D5488;


extern PublicStatus_004D5488 D_L39_004646B0;
extern s32 func_001262A0(s32);
extern void func_00126280(s32);
extern s32 func_001262D0(s32, SemaphoreStatus_004D5488 *);


/* word_004D5488: Pack completion code c with the worker result fields and return the public
 * status word. */
static __inline__ s32 word_004D5488(s32 code) {
    s32 result_class = ((DnasState_004D5488 *)D_L39_00453FB0)->result_class;
    s32 result_detail = ((DnasState_004D5488 *)D_L39_00453FB0)->result_detail;
    s32 result_flags = ((DnasState_004D5488 *)D_L39_00453FB0)->result_flags;

    return (((result_detail << 4) | (result_class << 8)) & 0x3F0) | ((code << 24) | (result_flags << 2));
}

/* dnas_transition: Check the current state before entering next_state. On reset, translate
 * previous and error into public status. Return zero or a negative error. */
s32 func_L39_004D5488(s32 next_state, s32 previous, s32 error) {
    s32 ret = 0;
    SemaphoreStatus_004D5488 sema;
    s32 i;
    s32 code;
    PublicStatus_004D5488 *status = &D_L39_004646B0;

    func_001262A0(((DnasState_004D5488 *)D_L39_00453FB0)->lock);
    switch (next_state) {
    /* Drain pending signals before publishing a terminal result. */
    case 0:
        ret = func_001262D0(((DnasState_004D5488 *)D_L39_00453FB0)->semA, &sema);
        if (ret < 0) goto out;
        for (i = 0; i < sema.count; i++) ((s32 (*)(s32))func_001262B0)(((DnasState_004D5488 *)D_L39_00453FB0)->semA);
        ret = func_001262D0(((DnasState_004D5488 *)D_L39_00453FB0)->semB, &sema);
        if (ret < 0) goto out;
        for (i = 0; i < sema.count; i++) ((s32 (*)(s32))func_001262B0)(((DnasState_004D5488 *)D_L39_00453FB0)->semB);
        if (previous < 0) {
            status->type = 2;
            status->result = 0;
        } else if (previous == 10 || previous == 11) {
            if (previous == 10) {
                status->type = 6;
            } else if (previous == 11) {
                status->type = 7;
            }
            status->result = error;
        } else {
            switch (previous) {
            case 4: code = 1; status->type = 5; break;
            case 8: code = 2; status->type = 5; break;
            case 7: code = 3; status->type = 5; break;
            case 13: code = 4; status->type = 5; break;
            default: ret = -1; goto out;
            }
            status->result = word_004D5488(code);
        }
        status->phase = 0;
        break;
    case 1:
        if (((DnasState_004D5488 *)D_L39_00453FB0)->state != 0) { ret = -1; goto out; }
        break;
    case 2:
        if (((DnasState_004D5488 *)D_L39_00453FB0)->state != 1) { ret = -1; goto out; }
        break;
    case 3:
        if (((DnasState_004D5488 *)D_L39_00453FB0)->state != 2) { ret = -1; goto out; }
        status->phase = 2;
        break;
    case 4:
        if (((DnasState_004D5488 *)D_L39_00453FB0)->state != 3) { ret = -1; goto out; }
        break;
    case 5:
        switch (((DnasState_004D5488 *)D_L39_00453FB0)->state) {
        case 4:
            status->phase = 3;
            break;
        case 7:
            status->type = 8;
            status->phase = 7;
            status->result = word_004D5488(3);
            break;
        default:
            ret = -1;
            goto out;
        }
        break;
    case 7:
        if (((DnasState_004D5488 *)D_L39_00453FB0)->state != 5) { ret = -1; goto out; }
        status->phase = 5;
        break;
    case 12:
        if (((DnasState_004D5488 *)D_L39_00453FB0)->state != 4) { ret = -1; goto out; }
        status->phase = 3;
        break;
    case 13:
        if (((DnasState_004D5488 *)D_L39_00453FB0)->state != 12) { ret = -1; goto out; }
        status->phase = 8;
        break;
    case 6:
        if (((DnasState_004D5488 *)D_L39_00453FB0)->state != 4) { ret = -1; goto out; }
        status->phase = 3;
        break;
    case 8:
        if (((DnasState_004D5488 *)D_L39_00453FB0)->state != 6) { ret = -1; goto out; }
        status->phase = 4;
        break;
    }
    ((DnasState_004D5488 *)D_L39_00453FB0)->state = next_state;
out:
    func_00126280(((DnasState_004D5488 *)D_L39_00453FB0)->lock);
    return ret;
}
/* localdecomp:end func_L39_004D5488 */

/* localdecomp:start func_L39_004D58E0 */
extern s32 D_L39_00464694[];

/* dnas_waiting_for_request: Return whether the authentication worker is waiting for a start
 * request. */
s32 func_L39_004D58E0(void) {
    return D_L39_00464694[0] > 0;
}
/* localdecomp:end func_L39_004D58E0 */

/* localdecomp:start func_L39_004D58F0 */
extern s32 D_L39_00464698[];

/* dnas_waiting_for_followup: Return whether the worker is waiting for the second request. */
s32 func_L39_004D58F0(void) {
    return D_L39_00464698[0] > 0;
}
/* localdecomp:end func_L39_004D58F0 */

/* localdecomp:start func_L39_004D5900 */
extern s32 D_L39_00464670[];
extern void func_00126280(s32);

/* dnas_wake_request: Signal the initial request semaphore and return zero. */
s32 func_L39_004D5900(void) {
    s32 r;

    do {
        func_00126280(D_L39_00464670[0]);
        r = 0;
    } while (0);
    return r;
}
/* localdecomp:end func_L39_004D5900 */

/* localdecomp:start func_L39_004D5928 */
extern s32 D_L39_00464674[];
extern void func_00126280(s32);

/* dnas_wake_followup: Signal the follow-up semaphore and return zero. */
s32 func_L39_004D5928(void) {
    do {
        func_00126280(D_L39_00464674[0]);
    } while (0);
    return 0;
}
/* localdecomp:end func_L39_004D5928 */

/* localdecomp:start func_L39_004D5950 */
extern void func_L39_004B4AA0(void *);
extern s32 func_L39_004D0C78(void);

/* dnas_mode_is: Return whether the upper mode bits in the request header select mode. */
s32 func_L39_004D5950(s32 mode) {
    u8 header[16];
    u8 *bytes;
    u32 i;
    s32 ok;
    func_L39_004B4AA0(header);
    ok = ((*(u16 *)header >> 11) & 7) == mode;
    bytes = header;
    for (i = 0; i < 2; i++) {
        bytes[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
    }
    return ok;
}
/* localdecomp:end func_L39_004D5950 */

/* localdecomp:start func_L39_004D5A40 */
extern void func_L39_004B4AA0(void *);
extern s32 func_L39_004D0C78(void);

/* dnas_submode_is: Return whether bits 8 through 10 of the request header select submode. */
s32 func_L39_004D5A40(s32 submode) {
    u8 header[16];
    u8 *bytes;
    u32 i;
    s32 ok;
    func_L39_004B4AA0(header);
    ok = ((*(u16 *)header >> 8) & 7) == submode;
    bytes = header;
    for (i = 0; i < 2; i++) {
        bytes[i] = (u32)((f32)func_L39_004D0C78() / 2147483520.0f * 256.0f);
    }
    return ok;
}
/* localdecomp:end func_L39_004D5A40 */

/* localdecomp:start func_L39_004D5B30 */
extern s32 D_L39_004646A0[];

/* dnas_is_shutting_down: Return whether the DNAS client requested worker termination. */
s32 func_L39_004D5B30(void) {
    return D_L39_004646A0[0] > 0;
}
/* localdecomp:end func_L39_004D5B30 */

/* localdecomp:start func_L39_004D5B40 */
extern s32 D_L39_004646A4[];

/* dnas_abort_pending: Return whether the DNAS client requested cancellation. */
s32 func_L39_004D5B40(void) {
    return D_L39_004646A4[0] > 0;
}
/* localdecomp:end func_L39_004D5B40 */

/* localdecomp:start func_L39_004D5B50 */
typedef struct DnasTimeoutWorkerView_004D5B50 {
    u8 pad0[0x106C8];
    s32 status_lock;
    u8 pad106CC[0x106D8 - 0x106CC];
    s32 alarm_signal;
    u8 pad106DC[0x106F8 - 0x106DC];
    s32 timed_out;
} DnasTimeoutWorkerView_004D5B50;
extern DnasTimeoutWorkerView_004D5B50 D_L39_00453FB0_004D5B50;
extern s32 func_00126150(void);
extern s32 func_L01_003EC898_004D5B50(s32);
extern s32 func_001262A0(s32);
extern void func_00126280(s32);
extern s32 func_L39_004B3E10(void);

/* dnas_timeout_worker: Wait for the alarm and request cancellation with the timeout flag set.
 * Return zero if thread setup fails. */
s32 func_L39_004D5B50(void) {
    DnasTimeoutWorkerView_004D5B50 *session;

    if (func_L01_003EC898_004D5B50(func_00126150()) < 0) {
        return 0;
    }
    session = &D_L39_00453FB0_004D5B50;
    for (;;) {
        func_001262A0(session->alarm_signal);
        func_001262A0(session->status_lock);
        session->timed_out = 1;
        func_00126280(session->status_lock);
        func_L39_004B3E10();
    }
}
/* localdecomp:end func_L39_004D5B50 */

/* localdecomp:start func_L39_004D5BE8 */
/* The DNAS client's worker loop: three start-up calls through the context's function table, then a
   state machine on the context's state (0x106B4), with one error handler and one cancel path. */
typedef struct DnasAuthWorkerView_004D5BE8 {
    u8 pad0[0x200];
    s32 secure;
    u8 pad204[0x10684 - 0x204];
    u8 result_class;
    u8 result_detail;
    u8 result_flags;
    u8 pad10687;
    union {
        u64 d;
        struct {
            s32 lo;
            s32 hi;
        } w;
    } flags;
    s32 tagged_request;
    s32 request;
    u8 pad10698[0x106B4 - 0x10698];
    s32 state;
    s32 pad106B8;
    s32 sema[8];
    s32 err;
    s32 request_flag;
    s32 request_waiters;
    s32 followup_waiters;
    u8 pad106EC[0x106F8 - 0x106EC];
    s32 timed_out;
    s32 pad106FC;
    s32 status_type;
    s32 result;
    u8 pad10708[0x10710 - 0x10708];
    void *transport[9];
} DnasAuthWorkerView_004D5BE8;

typedef struct SEMA_004D5BE8 {
    s32 count;
    s32 maxCount;
    s32 initCount;
    s32 waitThreads;
    s32 attr;
    u32 option;
} SEMA_004D5BE8;

extern DnasAuthWorkerView_004D5BE8 D_L39_00453FB0_004D5BE8;

/* dnas_auth_worker: Run the authentication state machine. Wait for requests, exchange DNAS
 * messages and publish progress. Return a startup error or the transport cleanup result. */
s32 func_L39_004D5BE8(void) {
    extern s32 func_001262B0_004D5BE8(s32);
    extern s32 func_001262D0_004D5BE8(s32, SEMA_004D5BE8 *);
    extern s32 func_L39_004D5B30(void);
    extern s32 func_L39_004D5B40(void);
    extern void func_L39_004D5370(s32, s32);
    extern void func_L39_004D5420(void);
    extern s32 func_L39_004D5A40(s32);
    extern s32 func_L39_004D7B38(s32, s32, s32);
    extern s32 func_L39_004D98F8(s32, s32, s32);
    SEMA_004D5BE8 sema;
    s32 ret;
    s32 error;
    s32 i;

    error = 0;
    ret = ((s32 (*)(void))D_L39_00453FB0_004D5BE8.transport[0])();
    if (ret < 0) {
        D_L39_00453FB0_004D5BE8.err = ret;
        func_00126280(D_L39_00453FB0_004D5BE8.sema[0]);
        return ret;
    }
    ret = ((s32 (*)(DnasAuthWorkerView_004D5BE8 *, s32))D_L39_00453FB0_004D5BE8.transport[7])(&D_L39_00453FB0_004D5BE8, 0x1BB);
    if (ret < 0) {
        D_L39_00453FB0_004D5BE8.err = ret;
        func_00126280(D_L39_00453FB0_004D5BE8.sema[0]);
        return ret;
    }
    ret = ((s32 (*)(s32))D_L39_00453FB0_004D5BE8.transport[8])(1);
    if (ret < 0) {
        D_L39_00453FB0_004D5BE8.err = ret;
        func_00126280(D_L39_00453FB0_004D5BE8.sema[0]);
        return ret;
    }
    D_L39_00453FB0_004D5BE8.secure = 1;
    for (;;) {
        switch ((u32)D_L39_00453FB0_004D5BE8.state) {
        /* Announce readiness, then wait for a request on semaphore 1. */
        case 0:
            func_001262A0(D_L39_00453FB0_004D5BE8.sema[3]);
            D_L39_00453FB0_004D5BE8.request_waiters++;
            func_00126280(D_L39_00453FB0_004D5BE8.sema[3]);
            if (func_001262D0_004D5BE8(D_L39_00453FB0_004D5BE8.sema[6], &sema) < 0) {
                goto error;
            }
            for (i = 0; i < sema.count; i++) {
                func_001262B0_004D5BE8(D_L39_00453FB0_004D5BE8.sema[6]);
            }
            func_00126280(D_L39_00453FB0_004D5BE8.sema[6]);
            func_00126280(D_L39_00453FB0_004D5BE8.sema[0]);
            func_001262A0(D_L39_00453FB0_004D5BE8.sema[1]);
            func_001262A0(D_L39_00453FB0_004D5BE8.sema[3]);
            D_L39_00453FB0_004D5BE8.request_waiters--;
            func_00126280(D_L39_00453FB0_004D5BE8.sema[3]);
            if (func_L39_004D5B30() > 0) {
                goto exit;
            }
            if (func_L39_004D5B40() > 0) {
                func_L39_004D5420();
                break;
            }
            if (func_L39_004D5488(1, 0, 0) < 0) {
                error = -0x6B;
                goto error;
            }
            break;
        case 1:
            if (D_L39_00453FB0_004D5BE8.result == -0x25B) {
                func_001262A0(D_L39_00453FB0_004D5BE8.sema[3]);
                D_L39_00453FB0_004D5BE8.result = 0;
                func_00126280(D_L39_00453FB0_004D5BE8.sema[3]);
            }
            error = func_L39_004D7B38(0, 0, 0);
            if (func_L39_004D5B40() > 0) {
                error = -0x259;
                func_L39_004D5420();
                break;
            }
            if (error < 0) {
                goto error;
            }
            if (func_L39_004D5488(2, 0, 0) < 0) {
                error = -0x6B;
                goto error;
            }
            break;
        /* Type 5 carries the gateway challenge. */
        case 2:
            error = func_L39_004D98F8(5, 0, 0);
            if (func_L39_004D5B40() > 0) {
                error = -0x259;
                func_L39_004D5420();
                break;
            }
            if (error == -0x6E) {
                if (func_L39_004D5488(0, 4, 0) < 0) {
                    error = -0x6B;
                    goto error;
                }
                if (func_L39_004D5950(1) > 0) {
                    goto error;
                }
                D_L39_00453FB0_004D5BE8.result_flags = 1;
                D_L39_00453FB0_004D5BE8.result_class = 1;
                D_L39_00453FB0_004D5BE8.result_detail = 2;
                D_L39_00453FB0_004D5BE8.result = 0x1000124;
                break;
            }
            if (error == -0x6D) {
                D_L39_00453FB0_004D5BE8.flags.d &= ~0xC000;
                D_L39_00453FB0_004D5BE8.state = 0;
                if (func_L39_004D5488(1, 0, 0) < 0) {
                    error = -0x6B;
                    goto error;
                }
                break;
            }
            if (error < 0) {
                goto error;
            }
            if (func_L39_004D5488(3, 0, 0) < 0) {
                error = -0x6B;
                goto error;
            }
            break;
        case 3:
            if (func_L39_004D5950(2) == 0 && func_L39_004D5950(3) == 0) {
                error = func_L39_004D7B38(1, 0, 0);
                if (func_L39_004D5B40() > 0) {
                    error = -0x259;
                    func_L39_004D5420();
                    break;
                }
                if (error < 0) {
                    goto error;
                }
            } else {
                error = func_L39_004D7B38(1, 0, D_L39_00453FB0_004D5BE8.request_flag);
                if (func_L39_004D5B40() > 0) {
                    error = -0x259;
                    func_L39_004D5420();
                    break;
                }
                if (error < 0) {
                    goto error;
                }
            }
            if (func_L39_004D5488(4, 0, 0) < 0) {
                error = -0x6B;
                goto error;
            }
            break;
        case 4:
            if (func_L39_004D5950(2) == 0 && func_L39_004D5950(3) == 0) {
                error = func_L39_004D98F8(6, 0, 0);
                if (func_L39_004D5B40() > 0) {
                    error = -0x259;
                    func_L39_004D5420();
                    break;
                }
                if (error < 0) {
                    goto error;
                }
            } else {
                error = func_L39_004D98F8(6, 0, 1);
                if (func_L39_004D5B40() > 0) {
                    error = -0x259;
                    func_L39_004D5420();
                    break;
                }
                if (error < 0) {
                    goto error;
                }
            }
            if (func_L39_004D5950(2) > 0) {
                func_L39_004D5370(0, 0);
                break;
            }
            if (func_L39_004D5950(3) > 0) {
                func_L39_004D5370(0, 0);
                break;
            }
            if (func_L39_004D5950(4) > 0) {
                if (func_L39_004D5488(5, 0, 0) < 0) {
                    error = -0x6B;
                    goto error;
                }
                break;
            }
            if (func_L39_004D5950(1) > 0) {
                if (func_L39_004D5488(12, 0, 0) < 0) {
                    error = -0x6B;
                    goto error;
                }
                break;
            }
            if (func_L39_004D5950(5) > 0) {
                if (func_L39_004D5488(6, 0, 0) < 0) {
                    error = -0x6B;
                    goto error;
                }
            }
            break;
        /* Wait on semaphore 2 for the tagged follow-up request. */
        case 5:
            func_001262A0(D_L39_00453FB0_004D5BE8.sema[3]);
            D_L39_00453FB0_004D5BE8.followup_waiters++;
            func_00126280(D_L39_00453FB0_004D5BE8.sema[3]);
            func_001262A0(D_L39_00453FB0_004D5BE8.sema[2]);
            func_001262A0(D_L39_00453FB0_004D5BE8.sema[3]);
            D_L39_00453FB0_004D5BE8.followup_waiters--;
            func_00126280(D_L39_00453FB0_004D5BE8.sema[3]);
            if (func_L39_004D5B30() > 0) {
                goto exit;
            }
            if (func_L39_004D5B40() > 0) {
                func_L39_004D5420();
                break;
            }
            if (func_L39_004D5A40(2) == 0) {
                break;
            }
            error = func_L39_004D7B38(3, D_L39_00453FB0_004D5BE8.tagged_request, D_L39_00453FB0_004D5BE8.request_flag);
            if (func_L39_004D5B40() > 0) {
                error = -0x259;
                func_L39_004D5420();
                break;
            }
            if (error < 0) {
                goto error;
            }
            if (func_L39_004D5488(7, 0, 0) < 0) {
                error = -0x6B;
                goto error;
            }
            break;
        case 7:
            error = func_L39_004D98F8(7, D_L39_00453FB0_004D5BE8.tagged_request, D_L39_00453FB0_004D5BE8.request_flag);
            if (func_L39_004D5B40() > 0) {
                error = -0x259;
                func_L39_004D5420();
                break;
            }
            if (error < 0) {
                goto error;
            }
            if (D_L39_00453FB0_004D5BE8.request_flag > 0) {
                func_L39_004D5370(0, 0);
                break;
            }
            if (func_L39_004D5488(5, 0, 0) < 0) {
                error = -0x6B;
                goto error;
            }
            break;
        /* Send the application request and expect a type 13 response. */
        case 12:
            error = func_L39_004D7B38(8, D_L39_00453FB0_004D5BE8.request, 1);
            if (func_L39_004D5B40() > 0) {
                error = -0x259;
                func_L39_004D5420();
                break;
            }
            if (error < 0) {
                goto error;
            }
            if (func_L39_004D5488(13, 0, 0) < 0) {
                error = -0x6B;
                goto error;
            }
            break;
        case 13:
            error = func_L39_004D98F8(13, D_L39_00453FB0_004D5BE8.request, 1);
            if (func_L39_004D5B40() > 0) {
                error = -0x259;
                func_L39_004D5420();
                break;
            }
            if (error < 0) {
                goto error;
            }
            func_L39_004D5370(0, 0);
            break;
        case 6:
            error = func_L39_004D7B38(2, D_L39_00453FB0_004D5BE8.flags.w.hi, 1);
            if (func_L39_004D5B40() > 0) {
                error = -0x259;
                func_L39_004D5420();
                break;
            }
            if (error < 0) {
                goto error;
            }
            if (func_L39_004D5488(8, 0, 0) < 0) {
                error = -0x6B;
                goto error;
            }
            break;
        case 8:
            error = func_L39_004D98F8(12, D_L39_00453FB0_004D5BE8.flags.w.hi, 1);
            if (func_L39_004D5B40() > 0) {
                error = -0x259;
                func_L39_004D5420();
                break;
            }
            if (error < 0) {
                goto error;
            }
            func_L39_004D5370(0, 0);
            break;
        case 10:
        case 11:
            func_L39_004D5370(error, 0);
            break;
        case 9:
            break;
        }
        /* Timeout takes its own public error code even though it uses the abort path. */
        if (D_L39_00453FB0_004D5BE8.timed_out != 0) {
            func_001262A0(D_L39_00453FB0_004D5BE8.sema[3]);
            D_L39_00453FB0_004D5BE8.status_type = 7;
            D_L39_00453FB0_004D5BE8.result = -0x25B;
            D_L39_00453FB0_004D5BE8.timed_out = 0;
            func_00126280(D_L39_00453FB0_004D5BE8.sema[3]);
        }
        continue;
    error:
        if ((error >= -0x2BB && error <= -0x258) || error >= -0x63) {
            func_L39_004D5488(11, 0, 0);
        } else {
            if (error == -0x6E) {
                error = -0x2C0;
            }
            func_L39_004D5488(10, 0, 0);
        }
    }
exit:
    ret = ((s32 (*)(void))D_L39_00453FB0_004D5BE8.transport[5])();
    func_00126280(D_L39_00453FB0_004D5BE8.sema[4]);
    return ret;
}
/* localdecomp:end func_L39_004D5BE8 */
