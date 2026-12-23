#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/dnas/dnas_encode_record_block.h"

/* localdecomp:start func_L39_004D4700 */
extern s32 dnas_triple_cbc_encrypt(s32, s32, s32, s32, s32, s32, s32);

/* dnas_encode_record_block: Encode one input block with the record material into output. Return
 * zero or -1. */
s32 dnas_encode_record_block(s32 output, s32 input, s32 material)
{
    return dnas_triple_cbc_encrypt(input, material, material + 8, material + 16, output, material + 24, 1);
}
/* localdecomp:end func_L39_004D4700 */

/* localdecomp:start func_L39_004D4730 */
#include "dnas.h"

extern void dnas_block_driver_2(s32, s32, s32, u32);
extern s32 dnas_random(void);
extern s32 dnas_des_encrypt(s32, s32, s32, s32);
extern s32 dnas_two_key_cbc_encrypt(s32, s32, s32, s32, s32, s32);
extern u8 dnas_record_packing_material[];
extern u8 dnas_record_packing_key[];

/* copy_004D4730: Copy n bytes from the source to the destination. */
static __inline__ void copy_004D4730(u8 *dst, u8 *src, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

/* dnas_pack_record: Frame len input bytes and the identifier with the supplied key material and
 * type. Set outlen and return zero if the record fits and encodes in out, otherwise -1. */
s32 dnas_pack_record(u8 *out, u32 capacity, u32 *outlen, u8 *input, u32 len, s32 key, s32 identifier, s32 material, s32 wrapping_key, u8 type)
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
        fill[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
    cursor[0] = cursor[0] * 4 + type;
    cursor += 8;
    for (i = 0; i < 8; i++) {
        cursor[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
    cursor += 8;
    if (dnas_encode_record_block((s32)cursor, identifier, material) < 0) {
        ret = -1;
        goto wipe;
    }
    dst = cursor + 8;
    for (input_index = 0; input_index < len; input_index++) {
        dst[input_index] = input[input_index];
    }
    if (dnas_des_encrypt(key, wrapping_key, (s32)record_keys, 4) < 0) {
        ret = -1;
        goto wipe;
    }
    second_block = scratch + 8;
    if (dnas_triple_cbc_encrypt((s32)second_block, (s32)(record_keys + 0x18), (s32)(record_keys + 8), (s32)(record_keys + 0x10), (s32)second_block, (s32)record_keys, (*outlen - 8) / 8) < 0) {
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
    if (dnas_two_key_cbc_encrypt((s32)(out + 0x18), (s32)out, (s32)(out + 0x10), (s32)(out + 0x18), (s32)cursor, (*outlen - 0x18) / 8) < 0) {
        ret = -1;
        goto wipe;
    }
    builtin_keys_ptr = builtin_keys;
    ret = -1;
    if (dnas_des_encrypt((s32)dnas_record_packing_material, (s32)dnas_record_packing_key, (s32)builtin_keys_ptr, 4) < 0) {
        goto wipe;
    }
    if (dnas_triple_cbc_encrypt((s32)cursor, (s32)builtin_keys_ptr, (s32)(builtin_keys_ptr + 0x10), (s32)(builtin_keys_ptr + 8), (s32)cursor, (s32)(builtin_keys_ptr + 0x18), (*outlen - 8) / 8) >= 0) {
        ret = 0;
    }
wipe:
    for (j = 0; j < capacity; j++) {
        scratch[j] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
    fill = record_keys;
    for (i = 0; i < 32; i++) {
        fill[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
    builtin_keys_ptr = builtin_keys;
    for (j = 0; j < 32; j++) {
        builtin_keys_ptr[j] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
    DNAS_END(func_L39_004D4730, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004D4730 */

LINKER_REMNANT("asm/levels", func_L39_004D4D10);

/* localdecomp:start func_L39_004D4D18 */
#include "dnas.h"

extern void dnas_block_driver_2(s32, s32, s32, u32);
extern s32 sce_open(char *, s32);
extern s32 sce_lseek(s32, s32, s32);
extern s32 sce_close(s32);

/* dnas_file_size: Open path and seek to the end. Return the file size or -1. */
s32 dnas_file_size(char *path) {
    s32 ret = -1;
    s32 fd;
    s32 size;

    DNAS_BEGIN(func_L39_004D4D18, 0, func_L39_004F7890);
    fd = sce_open(path, 1);
    if (fd >= 0) {
        size = sce_lseek(fd, 0, 2);
        if (size >= 0 && sce_close(fd) >= 0) {
            ret = size;
            fd = -1;
        }
        if (fd >= 0) {
            sce_close(fd);
        }
    }
    DNAS_END(func_L39_004D4D18, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004D4D18 */

/* localdecomp:start func_L39_004D4E68 */
#include "dnas.h"

extern void dnas_block_driver_2(s32, s32, s32, u32);
extern s32 dnas_des_decrypt(void *, void *, void *, s32);
extern s32 dnas_des_cbc_decrypt(void *, void *, void *, void *, s32);
extern s32 dnas_random(void);
extern u8 dnas_file_field_material[];
extern u8 dnas_file_field_iv[];

/* dnas_decode_file_field: Decode the fixed 32-byte file field in place. Return zero or -1. */
s32 dnas_decode_file_field(void *field) {
    u8 key[16];
    s32 ret = -1;
    u32 i;
    u8 *scrub;

    DNAS_BEGIN(func_L39_004D4E68, 0, func_L39_004F7890);
    if (dnas_des_decrypt(dnas_file_field_material, dnas_file_field_iv, key, 1) >= 0) {
        if (dnas_des_cbc_decrypt(field, key, field, dnas_file_field_iv, 4) >= 0) {
            ret = 0;
        }
    }
    scrub = key;
    for (i = 0; i < 8; i++) {
        scrub[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
    DNAS_END(func_L39_004D4E68, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004D4E68 */

/* localdecomp:start func_L39_004D5030 */
#include "dnas.h"

extern void dnas_block_driver_2(s32, s32, s32, u32);
extern s32 dnas_file_size(char *);
extern s32 sce_open(char *, s32);
extern s32 sce_lseek(s32, s32, s32);
extern s32 sce_read(s32, void *, s32);
extern s32 sce_close(s32);

/* dnas_read_file_trailer: Read the last 160 bytes of path into field and signature. Return zero
 * only on complete reads and close, otherwise -1. */
s32 dnas_read_file_trailer(char *path, void *field, void *signature) {
    s32 fd = -1;
    s32 ret = -1;
    s32 size;

    DNAS_BEGIN(func_L39_004D5030, 0, func_L39_004F7890);
    size = dnas_file_size(path);
    if (size >= 0) {
        fd = sce_open(path, 1);
        if (fd >= 0 && sce_lseek(fd, size - 0xA0, 0) >= 0
            && sce_read(fd, field, 0x20) == 0x20
            && sce_lseek(fd, size - 0x80, 0) >= 0
            && sce_read(fd, signature, 0x80) == 0x80
            && sce_close(fd) >= 0) {
            fd = -1;
            ret = 0;
        }
    }
    if (fd >= 0) {
        sce_close(fd);
    }
    DNAS_END(func_L39_004D5030, 0, func_L39_004F7890);
    return ret;
}
/* localdecomp:end func_L39_004D5030 */

LINKER_REMNANT("asm/levels", func_L39_004D51E8);

/* localdecomp:start func_L39_004D51F0 */
extern s32 sce_sif_bind_rpc(s32, s32, s32);
extern s32 mp_delay_thread_us(s32);

/* dnas_rpc_bind: Bind client to the RPC service using mode. Retry until the server appears.
 * Return zero or -1. */
s32 dnas_rpc_bind(s32 *client, s32 service, s32 mode) {
    s32 attempt;
    s32 ret;

    attempt = 0;
    while (1) {
        if (++attempt > 1000) {
            ret = -1;
            break;
        }
        if (sce_sif_bind_rpc((s32)client, service, mode) < 0) {
            if (mp_delay_thread_us(10000) < 0) {
                ret = -1;
                break;
            }
            continue;
        }
        if (client[0x24 / 4] != 0) {
            ret = 0;
            break;
        }
        if (mp_delay_thread_us(10000) < 0) {
            ret = -1;
            break;
        }
    }
    return ret;
}
/* localdecomp:end func_L39_004D51F0 */

/* localdecomp:start func_L39_004D5288 */
extern s32 sce_sif_call_rpc(void *, s32, s32, s32, s32, void *, s32, s32, s32);
extern s32 mp_delay_thread_us(s32);

/* call the RPC, retrying up to 100 times with a 10 ms delay between tries */
/* dnas_rpc_call: Issue the RPC command with the supplied mode, buffers and completion callback.
 * Retry up to 100 times and return zero or -1. */
s32 dnas_rpc_call(void *client, s32 command, s32 mode, s32 request, s32 request_size, void *reply, s32 reply_size, s32 callback, s32 argument) {
    s32 attempt;
    s32 ret;

    attempt = 0;
    for (;;) {
        attempt++;
        if (attempt > 100) {
            ret = -1;
            break;
        }
        if (sce_sif_call_rpc(client, command, mode, request, request_size, reply, reply_size, callback, argument) == 0) {
            ret = 0;
            break;
        }
        if (mp_delay_thread_us(10000) < 0) {
            ret = -1;
            break;
        }
    }
    return ret;
}
/* localdecomp:end func_L39_004D5288 */

/* localdecomp:start func_L39_004D5370 */
extern u8 dnas_session[];
extern s32 mp_wait_sema(s32);
extern s32 dnas_transition(s32, s32, s32);

/* dnas_finish_operation: Close the transport, clear the session token and publish the error or
 * an aborted result. */
void dnas_finish_operation(s32 error, s32 aborted)
{
    u8 *session = dnas_session;
    u8 *token = session + 0x10544;
    u32 i;

    (*(void (**)(void))(session + 0x10720))();
    for (i = 0; i < 0x20; i++) {
        token[i] = 0;
    }
    session = dnas_session;
    mp_wait_sema(*(s32 *)(session + 0x106D4));
    dnas_transition(0, aborted ? -1 : *(s32 *)(session + 0x106B4), error);
}
/* localdecomp:end func_L39_004D5370 */

/* localdecomp:start func_L39_004D5420 */
extern u8 dnas_session[];
extern void dnas_finish_operation(s32, s32);
extern void mp_poll_sema(s32);
extern s32 mp_wait_sema(s32);
extern void mp_signal_sema(s32);

/* dnas_reset_after_abort: Finish a cancelled operation, consume a pending wakeup and clear the
 * abort flag under lock. */
void dnas_reset_after_abort(void)
{
    u8 *session = dnas_session;

    dnas_finish_operation(0, 1);
    mp_poll_sema(*(s32 *)(session + 0x106C4));
    mp_wait_sema(*(s32 *)(session + 0x106C8));
    *(s32 *)(session + 0x106F4) = 0;
    mp_signal_sema(*(s32 *)(session + 0x106C8));
}
/* localdecomp:end func_L39_004D5420 */

/* localdecomp:start func_L39_004D5488 */
extern u8 dnas_session[];
extern void mp_poll_sema(s32);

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
} DnasStateView;

typedef struct {
    s32 count;
    s32 maxCount;
    s32 initCount;
    s32 waitThreads;
    s32 attr;
    u32 option;
} DnasSemaStatus;

typedef struct {
    s32 type;
    s32 result;
    s32 phase;
} DnasPublicStatus;


extern DnasPublicStatus dnas_public_status;
extern s32 mp_wait_sema(s32);
extern void mp_signal_sema(s32);
extern s32 mp_refer_sema_status(s32, DnasSemaStatus *);


/* word_004D5488: Pack completion code c with the worker result fields and return the public
 * status word. */
static __inline__ s32 word_004D5488(s32 code) {
    s32 result_class = ((DnasStateView *)dnas_session)->result_class;
    s32 result_detail = ((DnasStateView *)dnas_session)->result_detail;
    s32 result_flags = ((DnasStateView *)dnas_session)->result_flags;

    return (((result_detail << 4) | (result_class << 8)) & 0x3F0) | ((code << 24) | (result_flags << 2));
}

/* dnas_transition: Check the current state before entering next_state. On reset, translate
 * previous and error into public status. Return zero or a negative error. */
s32 dnas_transition(s32 next_state, s32 previous, s32 error) {
    s32 ret = 0;
    DnasSemaStatus sema;
    s32 i;
    s32 code;
    DnasPublicStatus *status = &dnas_public_status;

    mp_wait_sema(((DnasStateView *)dnas_session)->lock);
    switch (next_state) {
    /* Drain pending signals before publishing a terminal result. */
    case 0:
        ret = mp_refer_sema_status(((DnasStateView *)dnas_session)->semA, &sema);
        if (ret < 0) goto out;
        for (i = 0; i < sema.count; i++) ((s32 (*)(s32))mp_poll_sema)(((DnasStateView *)dnas_session)->semA);
        ret = mp_refer_sema_status(((DnasStateView *)dnas_session)->semB, &sema);
        if (ret < 0) goto out;
        for (i = 0; i < sema.count; i++) ((s32 (*)(s32))mp_poll_sema)(((DnasStateView *)dnas_session)->semB);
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
        if (((DnasStateView *)dnas_session)->state != 0) { ret = -1; goto out; }
        break;
    case 2:
        if (((DnasStateView *)dnas_session)->state != 1) { ret = -1; goto out; }
        break;
    case 3:
        if (((DnasStateView *)dnas_session)->state != 2) { ret = -1; goto out; }
        status->phase = 2;
        break;
    case 4:
        if (((DnasStateView *)dnas_session)->state != 3) { ret = -1; goto out; }
        break;
    case 5:
        switch (((DnasStateView *)dnas_session)->state) {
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
        if (((DnasStateView *)dnas_session)->state != 5) { ret = -1; goto out; }
        status->phase = 5;
        break;
    case 12:
        if (((DnasStateView *)dnas_session)->state != 4) { ret = -1; goto out; }
        status->phase = 3;
        break;
    case 13:
        if (((DnasStateView *)dnas_session)->state != 12) { ret = -1; goto out; }
        status->phase = 8;
        break;
    case 6:
        if (((DnasStateView *)dnas_session)->state != 4) { ret = -1; goto out; }
        status->phase = 3;
        break;
    case 8:
        if (((DnasStateView *)dnas_session)->state != 6) { ret = -1; goto out; }
        status->phase = 4;
        break;
    }
    ((DnasStateView *)dnas_session)->state = next_state;
out:
    mp_signal_sema(((DnasStateView *)dnas_session)->lock);
    return ret;
}
/* localdecomp:end func_L39_004D5488 */

/* localdecomp:start func_L39_004D58E0 */
extern s32 dnas_request_waiters[];

/* dnas_waiting_for_request: Return whether the authentication worker is waiting for a start
 * request. */
s32 dnas_waiting_for_request(void) {
    return dnas_request_waiters[0] > 0;
}
/* localdecomp:end func_L39_004D58E0 */

/* localdecomp:start func_L39_004D58F0 */
extern s32 dnas_followup_waiters[];

/* dnas_waiting_for_followup: Return whether the worker is waiting for the second request. */
s32 dnas_waiting_for_followup(void) {
    return dnas_followup_waiters[0] > 0;
}
/* localdecomp:end func_L39_004D58F0 */

/* localdecomp:start func_L39_004D5900 */
extern s32 dnas_request_signal[];
extern void mp_signal_sema(s32);

/* dnas_wake_request: Signal the initial request semaphore and return zero. */
s32 dnas_wake_request(void) {
    s32 r;

    do {
        mp_signal_sema(dnas_request_signal[0]);
        r = 0;
    } while (0);
    return r;
}
/* localdecomp:end func_L39_004D5900 */

/* localdecomp:start func_L39_004D5928 */
extern s32 dnas_followup_signal[];
extern void mp_signal_sema(s32);

/* dnas_wake_followup: Signal the follow-up semaphore and return zero. */
s32 dnas_wake_followup(void) {
    do {
        mp_signal_sema(dnas_followup_signal[0]);
    } while (0);
    return 0;
}
/* localdecomp:end func_L39_004D5928 */

/* localdecomp:start func_L39_004D5950 */
extern void dnas_write_header_pair(void *);
extern s32 dnas_random(void);

/* dnas_mode_is: Return whether the upper mode bits in the request header select mode. */
s32 dnas_mode_is(s32 mode) {
    u8 header[16];
    u8 *bytes;
    u32 i;
    s32 ok;
    dnas_write_header_pair(header);
    ok = ((*(u16 *)header >> 11) & 7) == mode;
    bytes = header;
    for (i = 0; i < 2; i++) {
        bytes[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
    return ok;
}
/* localdecomp:end func_L39_004D5950 */

/* localdecomp:start func_L39_004D5A40 */
extern void dnas_write_header_pair(void *);
extern s32 dnas_random(void);

/* dnas_submode_is: Return whether bits 8 through 10 of the request header select submode. */
s32 dnas_submode_is(s32 submode) {
    u8 header[16];
    u8 *bytes;
    u32 i;
    s32 ok;
    dnas_write_header_pair(header);
    ok = ((*(u16 *)header >> 8) & 7) == submode;
    bytes = header;
    for (i = 0; i < 2; i++) {
        bytes[i] = (u32)((f32)dnas_random() / 2147483520.0f * 256.0f);
    }
    return ok;
}
/* localdecomp:end func_L39_004D5A40 */

/* localdecomp:start func_L39_004D5B30 */
extern s32 dnas_shutdown_requested[];

/* dnas_is_shutting_down: Return whether the DNAS client requested worker termination. */
s32 dnas_is_shutting_down(void) {
    return dnas_shutdown_requested[0] > 0;
}
/* localdecomp:end func_L39_004D5B30 */

/* localdecomp:start func_L39_004D5B40 */
extern s32 dnas_cancel_requested[];

/* dnas_abort_pending: Return whether the DNAS client requested cancellation. */
s32 dnas_abort_pending(void) {
    return dnas_cancel_requested[0] > 0;
}
/* localdecomp:end func_L39_004D5B40 */

/* localdecomp:start func_L39_004D5B50 */
typedef struct DnasTimeoutWorkerView {
    u8 pad0[0x106C8];
    s32 status_lock;
    u8 pad106CC[0x106D8 - 0x106CC];
    s32 alarm_signal;
    u8 pad106DC[0x106F8 - 0x106DC];
    s32 timed_out;
} DnasTimeoutWorkerView;
extern DnasTimeoutWorkerView dnas_session_004D5B50;
extern s32 mp_get_thread_id(void);
extern s32 camera_swing_cond(s32);
extern s32 mp_wait_sema(s32);
extern void mp_signal_sema(s32);
extern s32 dnas_abort(void);

/* dnas_timeout_worker: Wait for the alarm and request cancellation with the timeout flag set.
 * Return zero if thread setup fails. */
s32 dnas_timeout_worker(void) {
    DnasTimeoutWorkerView *session;

    if (camera_swing_cond(mp_get_thread_id()) < 0) {
        return 0;
    }
    session = &dnas_session_004D5B50;
    for (;;) {
        mp_wait_sema(session->alarm_signal);
        mp_wait_sema(session->status_lock);
        session->timed_out = 1;
        mp_signal_sema(session->status_lock);
        dnas_abort();
    }
}
/* localdecomp:end func_L39_004D5B50 */

/* localdecomp:start func_L39_004D5BE8 */
/* The DNAS client's worker loop: three start-up calls through the context's function table, then a
   state machine on the context's state (0x106B4), with one error handler and one cancel path. */
typedef struct DnasAuthWorkerView {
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
} DnasAuthWorkerView;

typedef struct SEMA_004D5BE8 {
    s32 count;
    s32 maxCount;
    s32 initCount;
    s32 waitThreads;
    s32 attr;
    u32 option;
} SEMA_004D5BE8;

extern DnasAuthWorkerView dnas_session_004D5BE8;

/* dnas_auth_worker: Run the authentication state machine. Wait for requests, exchange DNAS
 * messages and publish progress. Return a startup error or the transport cleanup result. */
s32 dnas_auth_worker(void) {
    extern s32 mp_poll_sema_004D5BE8(s32);
    extern s32 mp_refer_sema_status_004D5BE8(s32, SEMA_004D5BE8 *);
    extern s32 dnas_is_shutting_down(void);
    extern s32 dnas_abort_pending(void);
    extern void dnas_finish_operation(s32, s32);
    extern void dnas_reset_after_abort(void);
    extern s32 dnas_submode_is(s32);
    extern s32 dnas_send_request(s32, s32, s32);
    extern s32 dnas_receive_reply(s32, s32, s32);
    SEMA_004D5BE8 sema;
    s32 ret;
    s32 error;
    s32 i;

    error = 0;
    ret = ((s32 (*)(void))dnas_session_004D5BE8.transport[0])();
    if (ret < 0) {
        dnas_session_004D5BE8.err = ret;
        mp_signal_sema(dnas_session_004D5BE8.sema[0]);
        return ret;
    }
    ret = ((s32 (*)(DnasAuthWorkerView *, s32))dnas_session_004D5BE8.transport[7])(&dnas_session_004D5BE8, 0x1BB);
    if (ret < 0) {
        dnas_session_004D5BE8.err = ret;
        mp_signal_sema(dnas_session_004D5BE8.sema[0]);
        return ret;
    }
    ret = ((s32 (*)(s32))dnas_session_004D5BE8.transport[8])(1);
    if (ret < 0) {
        dnas_session_004D5BE8.err = ret;
        mp_signal_sema(dnas_session_004D5BE8.sema[0]);
        return ret;
    }
    dnas_session_004D5BE8.secure = 1;
    for (;;) {
        switch ((u32)dnas_session_004D5BE8.state) {
        /* Announce readiness, then wait for a request on semaphore 1. */
        case 0:
            mp_wait_sema(dnas_session_004D5BE8.sema[3]);
            dnas_session_004D5BE8.request_waiters++;
            mp_signal_sema(dnas_session_004D5BE8.sema[3]);
            if (mp_refer_sema_status_004D5BE8(dnas_session_004D5BE8.sema[6], &sema) < 0) {
                goto error;
            }
            for (i = 0; i < sema.count; i++) {
                mp_poll_sema_004D5BE8(dnas_session_004D5BE8.sema[6]);
            }
            mp_signal_sema(dnas_session_004D5BE8.sema[6]);
            mp_signal_sema(dnas_session_004D5BE8.sema[0]);
            mp_wait_sema(dnas_session_004D5BE8.sema[1]);
            mp_wait_sema(dnas_session_004D5BE8.sema[3]);
            dnas_session_004D5BE8.request_waiters--;
            mp_signal_sema(dnas_session_004D5BE8.sema[3]);
            if (dnas_is_shutting_down() > 0) {
                goto exit;
            }
            if (dnas_abort_pending() > 0) {
                dnas_reset_after_abort();
                break;
            }
            if (dnas_transition(1, 0, 0) < 0) {
                error = -0x6B;
                goto error;
            }
            break;
        case 1:
            if (dnas_session_004D5BE8.result == -0x25B) {
                mp_wait_sema(dnas_session_004D5BE8.sema[3]);
                dnas_session_004D5BE8.result = 0;
                mp_signal_sema(dnas_session_004D5BE8.sema[3]);
            }
            error = dnas_send_request(0, 0, 0);
            if (dnas_abort_pending() > 0) {
                error = -0x259;
                dnas_reset_after_abort();
                break;
            }
            if (error < 0) {
                goto error;
            }
            if (dnas_transition(2, 0, 0) < 0) {
                error = -0x6B;
                goto error;
            }
            break;
        /* Type 5 carries the gateway challenge. */
        case 2:
            error = dnas_receive_reply(5, 0, 0);
            if (dnas_abort_pending() > 0) {
                error = -0x259;
                dnas_reset_after_abort();
                break;
            }
            if (error == -0x6E) {
                if (dnas_transition(0, 4, 0) < 0) {
                    error = -0x6B;
                    goto error;
                }
                if (dnas_mode_is(1) > 0) {
                    goto error;
                }
                dnas_session_004D5BE8.result_flags = 1;
                dnas_session_004D5BE8.result_class = 1;
                dnas_session_004D5BE8.result_detail = 2;
                dnas_session_004D5BE8.result = 0x1000124;
                break;
            }
            if (error == -0x6D) {
                dnas_session_004D5BE8.flags.d &= ~0xC000;
                dnas_session_004D5BE8.state = 0;
                if (dnas_transition(1, 0, 0) < 0) {
                    error = -0x6B;
                    goto error;
                }
                break;
            }
            if (error < 0) {
                goto error;
            }
            if (dnas_transition(3, 0, 0) < 0) {
                error = -0x6B;
                goto error;
            }
            break;
        case 3:
            if (dnas_mode_is(2) == 0 && dnas_mode_is(3) == 0) {
                error = dnas_send_request(1, 0, 0);
                if (dnas_abort_pending() > 0) {
                    error = -0x259;
                    dnas_reset_after_abort();
                    break;
                }
                if (error < 0) {
                    goto error;
                }
            } else {
                error = dnas_send_request(1, 0, dnas_session_004D5BE8.request_flag);
                if (dnas_abort_pending() > 0) {
                    error = -0x259;
                    dnas_reset_after_abort();
                    break;
                }
                if (error < 0) {
                    goto error;
                }
            }
            if (dnas_transition(4, 0, 0) < 0) {
                error = -0x6B;
                goto error;
            }
            break;
        case 4:
            if (dnas_mode_is(2) == 0 && dnas_mode_is(3) == 0) {
                error = dnas_receive_reply(6, 0, 0);
                if (dnas_abort_pending() > 0) {
                    error = -0x259;
                    dnas_reset_after_abort();
                    break;
                }
                if (error < 0) {
                    goto error;
                }
            } else {
                error = dnas_receive_reply(6, 0, 1);
                if (dnas_abort_pending() > 0) {
                    error = -0x259;
                    dnas_reset_after_abort();
                    break;
                }
                if (error < 0) {
                    goto error;
                }
            }
            if (dnas_mode_is(2) > 0) {
                dnas_finish_operation(0, 0);
                break;
            }
            if (dnas_mode_is(3) > 0) {
                dnas_finish_operation(0, 0);
                break;
            }
            if (dnas_mode_is(4) > 0) {
                if (dnas_transition(5, 0, 0) < 0) {
                    error = -0x6B;
                    goto error;
                }
                break;
            }
            if (dnas_mode_is(1) > 0) {
                if (dnas_transition(12, 0, 0) < 0) {
                    error = -0x6B;
                    goto error;
                }
                break;
            }
            if (dnas_mode_is(5) > 0) {
                if (dnas_transition(6, 0, 0) < 0) {
                    error = -0x6B;
                    goto error;
                }
            }
            break;
        /* Wait on semaphore 2 for the tagged follow-up request. */
        case 5:
            mp_wait_sema(dnas_session_004D5BE8.sema[3]);
            dnas_session_004D5BE8.followup_waiters++;
            mp_signal_sema(dnas_session_004D5BE8.sema[3]);
            mp_wait_sema(dnas_session_004D5BE8.sema[2]);
            mp_wait_sema(dnas_session_004D5BE8.sema[3]);
            dnas_session_004D5BE8.followup_waiters--;
            mp_signal_sema(dnas_session_004D5BE8.sema[3]);
            if (dnas_is_shutting_down() > 0) {
                goto exit;
            }
            if (dnas_abort_pending() > 0) {
                dnas_reset_after_abort();
                break;
            }
            if (dnas_submode_is(2) == 0) {
                break;
            }
            error = dnas_send_request(3, dnas_session_004D5BE8.tagged_request, dnas_session_004D5BE8.request_flag);
            if (dnas_abort_pending() > 0) {
                error = -0x259;
                dnas_reset_after_abort();
                break;
            }
            if (error < 0) {
                goto error;
            }
            if (dnas_transition(7, 0, 0) < 0) {
                error = -0x6B;
                goto error;
            }
            break;
        case 7:
            error = dnas_receive_reply(7, dnas_session_004D5BE8.tagged_request, dnas_session_004D5BE8.request_flag);
            if (dnas_abort_pending() > 0) {
                error = -0x259;
                dnas_reset_after_abort();
                break;
            }
            if (error < 0) {
                goto error;
            }
            if (dnas_session_004D5BE8.request_flag > 0) {
                dnas_finish_operation(0, 0);
                break;
            }
            if (dnas_transition(5, 0, 0) < 0) {
                error = -0x6B;
                goto error;
            }
            break;
        /* Send the application request and expect a type 13 response. */
        case 12:
            error = dnas_send_request(8, dnas_session_004D5BE8.request, 1);
            if (dnas_abort_pending() > 0) {
                error = -0x259;
                dnas_reset_after_abort();
                break;
            }
            if (error < 0) {
                goto error;
            }
            if (dnas_transition(13, 0, 0) < 0) {
                error = -0x6B;
                goto error;
            }
            break;
        case 13:
            error = dnas_receive_reply(13, dnas_session_004D5BE8.request, 1);
            if (dnas_abort_pending() > 0) {
                error = -0x259;
                dnas_reset_after_abort();
                break;
            }
            if (error < 0) {
                goto error;
            }
            dnas_finish_operation(0, 0);
            break;
        case 6:
            error = dnas_send_request(2, dnas_session_004D5BE8.flags.w.hi, 1);
            if (dnas_abort_pending() > 0) {
                error = -0x259;
                dnas_reset_after_abort();
                break;
            }
            if (error < 0) {
                goto error;
            }
            if (dnas_transition(8, 0, 0) < 0) {
                error = -0x6B;
                goto error;
            }
            break;
        case 8:
            error = dnas_receive_reply(12, dnas_session_004D5BE8.flags.w.hi, 1);
            if (dnas_abort_pending() > 0) {
                error = -0x259;
                dnas_reset_after_abort();
                break;
            }
            if (error < 0) {
                goto error;
            }
            dnas_finish_operation(0, 0);
            break;
        case 10:
        case 11:
            dnas_finish_operation(error, 0);
            break;
        case 9:
            break;
        }
        /* Timeout takes its own public error code even though it uses the abort path. */
        if (dnas_session_004D5BE8.timed_out != 0) {
            mp_wait_sema(dnas_session_004D5BE8.sema[3]);
            dnas_session_004D5BE8.status_type = 7;
            dnas_session_004D5BE8.result = -0x25B;
            dnas_session_004D5BE8.timed_out = 0;
            mp_signal_sema(dnas_session_004D5BE8.sema[3]);
        }
        continue;
    error:
        if ((error >= -0x2BB && error <= -0x258) || error >= -0x63) {
            dnas_transition(11, 0, 0);
        } else {
            if (error == -0x6E) {
                error = -0x2C0;
            }
            dnas_transition(10, 0, 0);
        }
    }
exit:
    ret = ((s32 (*)(void))dnas_session_004D5BE8.transport[5])();
    mp_signal_sema(dnas_session_004D5BE8.sema[4]);
    return ret;
}
/* localdecomp:end func_L39_004D5BE8 */
