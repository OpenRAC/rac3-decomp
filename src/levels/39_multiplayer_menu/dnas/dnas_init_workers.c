#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/dnas/dnas_init_workers.h"
#include "dnas.h"

/* the first library's driver: driver(block, k1, k2, k3) (include/dnas.h) */
extern void dnas_block_driver(s32, s32, s32, u32);

/* localdecomp:start func_L39_004B3230 */
typedef struct {
    u16 flags;             /* 0x00 */
    u16 pad2;
    u8 *unk4;              /* 0x04 */
    s32 unk8;
    u8 *unkC;              /* 0x0C */
    s32 version;           /* 0x10 */
} S_004B3230_arg;

typedef struct {
    u32 unk0;
    s32 unk4;
} S_004B3230_opt;

typedef struct {
    u8 host[0x200];        /* 0x000 */
    u8 pad200[0x404 - 0x200];
    s32 unk404;            /* 0x404 */
    u8 pad408[0x410 - 0x408];
    long unk410;           /* 0x410 */
    s32 unk418;            /* 0x418 */
    s32 unk41C;            /* 0x41C */
    s32 unk420;            /* 0x420 */
    s32 unk424;            /* 0x424 */
    s32 unk428;            /* 0x428 */
    u8 pad42C[0x434 - 0x42C];
    u8 unk434[0x10688 - 0x434];
    unsigned long flags;   /* 0x10688 */
    u8 pad10690[0x1069C - 0x10690];
    void *unk1069C;        /* 0x1069C */
    u8 pad106A0[4];
    void *unk106A4;        /* 0x106A4 */
    u8 pad106A8[4];
    void *unk106AC;        /* 0x106AC */
    u8 pad106B0[0x106BC - 0x106B0];
    s32 sema[8];           /* 0x106BC */
    s32 unk106DC;          /* 0x106DC */
    u8 pad106E0[0x10710 - 0x106E0];
    void *unk10710[9];     /* 0x10710 */
    s32 unk10734;          /* 0x10734 */
    s32 unk10738;          /* 0x10738 */
} DnasSession;

extern s32 dnas_initialized;
extern DnasSession dnas_session_004B3230;
extern u8 dnas_http_buffer[];
extern u8 dnas_message_buffer[];
extern u8 dnas_send_buffer[];
extern u8 dnas_timeout_stack[];
extern char dnas_startup_semaphore_option[];
extern char dnas_semaphore_1_option[];
extern char dnas_semaphore_2_option[];
extern char dnas_status_semaphore_option[];
extern char dnas_semaphore_4_option[];
extern char dnas_semaphore_5_option[];
extern char dnas_semaphore_6_option[];
extern char dnas_timeout_semaphore_option[];
extern char dnas_timeout_label[];
extern char dnas_worker_label[];
extern s32 _sce_dnas_malloc_init(void);
extern s32 dnas_set_id(u8 *);
extern s32 dnas_set_input_block(u8 *);
extern long timer_ticks_from_time(u32, s32);
extern s32 dnas_device_init_buffer(void *);
extern s32 dnas_device_init(s32);
extern s32 dnas_init_transport_ops(void **);
extern s32 dnas_create_semaphore(s32, s32, s32);
extern void mp_strncpy(void *, void *, s32);
extern s32 dnas_transition(s32, s32, s32);
extern s32 dnas_start_thread(s32, s32, s32, s32, s32, s32);
extern void dnas_timeout_worker(void);
extern void dnas_auth_worker(void);
extern s32 dnas_alloc_aligned(u32, u32);
extern s32 mp_wait_sema(s32);
extern void mp_terminate_thread(s32);
extern void mp_delete_thread(s32);
extern s32 mp_delete_sema(s32);
extern void _sce_dnas_free(s32);
extern void dnas_heap_shutdown(void);

/* dnas_init_workers: Validate the version and test settings, prepare the arena and start the
 * authentication worker. Options supply an optional timeout thread. Return zero when ready or a
 * negative error. */
s32 dnas_init_workers(s32 config, s32 priority, s32 test_server, s32 test_error, s32 mode, s32 unused, s32 options) {
    S_004B3230_arg *params = (S_004B3230_arg *)config;
    S_004B3230_opt *timeout = (S_004B3230_opt *)options;
    u8 *bytes;
    u32 i;
    s32 ret;
    char *gate;
    char *ts;

    if (test_error > 0 || test_error < -0x41F) {
        return -9;
    }
    if (dnas_initialized > 0) {
        return -7;
    }
    if (params->version != 0x10000) {
        return -5;
    }
    if (_sce_dnas_malloc_init() < 0) {
        ret = -1;
        goto fail;
    }
    bytes = (u8 *)&dnas_session_004B3230;
    for (i = 0; i <= 0x1073F; i++) {
        bytes[i] = 0;
    }
    /* The two input pointers supply the eight-byte ID and the 64 KiB input block. */
    dnas_set_id(params->unk4);
    dnas_set_input_block(params->unkC);
    if (timeout != 0) {
        if (timeout->unk0 > 0xE10) {
            ret = -10;
            goto fail;
        }
        dnas_session_004B3230.unk410 = timer_ticks_from_time(timeout->unk0, 0);
    }
    dnas_session_004B3230.unk428 = mode;
    if (mode > 0) {
        ret = dnas_device_init_buffer(dnas_session_004B3230.unk434);
        if (ret < 0) {
            goto fail;
        }
    } else {
        ret = dnas_device_init((s32)dnas_session_004B3230.unk434);
        if (ret < 0) {
            goto fail;
        }
    }
    dnas_session_004B3230.flags = (dnas_session_004B3230.flags & ~1) | (params->flags & 1);
    dnas_init_transport_ops(dnas_session_004B3230.unk10710);
    /* Semaphore 0 reports worker startup. Slot 3 starts unlocked for status updates. */
    dnas_session_004B3230.sema[0] = dnas_create_semaphore(0, 0xFF, (s32)dnas_startup_semaphore_option);
    if (dnas_session_004B3230.sema[0] < 0) {
        ret = dnas_session_004B3230.sema[0];
        goto fail;
    }
    dnas_session_004B3230.sema[1] = dnas_create_semaphore(0, 0xFF, (s32)dnas_semaphore_1_option);
    if (dnas_session_004B3230.sema[1] < 0) {
        ret = dnas_session_004B3230.sema[1];
        goto fail;
    }
    dnas_session_004B3230.sema[2] = dnas_create_semaphore(0, 0xFF, (s32)dnas_semaphore_2_option);
    if (dnas_session_004B3230.sema[2] < 0) {
        ret = dnas_session_004B3230.sema[2];
        goto fail;
    }
    dnas_session_004B3230.sema[3] = dnas_create_semaphore(1, 0xFF, (s32)dnas_status_semaphore_option);
    if (dnas_session_004B3230.sema[3] < 0) {
        ret = dnas_session_004B3230.sema[3];
        goto fail;
    }
    dnas_session_004B3230.sema[4] = dnas_create_semaphore(0, 0xFF, (s32)dnas_semaphore_4_option);
    if (dnas_session_004B3230.sema[4] < 0) {
        ret = dnas_session_004B3230.sema[4];
        goto fail;
    }
    dnas_session_004B3230.sema[5] = dnas_create_semaphore(0, 0xFF, (s32)dnas_semaphore_5_option);
    if (dnas_session_004B3230.sema[5] < 0) {
        ret = dnas_session_004B3230.sema[5];
        goto fail;
    }
    dnas_session_004B3230.sema[6] = dnas_create_semaphore(0, 0xFF, (s32)dnas_semaphore_6_option);
    if (dnas_session_004B3230.sema[6] < 0) {
        ret = dnas_session_004B3230.sema[6];
        goto fail;
    }
    if (timeout != 0) {
        dnas_session_004B3230.sema[7] = dnas_create_semaphore(0, 0xFF, (s32)dnas_timeout_semaphore_option);
    if (dnas_session_004B3230.sema[7] < 0) {
        ret = dnas_session_004B3230.sema[7];
        goto fail;
    }
    }
    if (test_server > 0) {
        dnas_session_004B3230.unk10734 = test_server;
    }
    if (test_error != 0) {
        dnas_session_004B3230.unk10738 = test_error;
    }
    dnas_session_004B3230.unk404 = 0;
    DNAS_BEGIN(func_L39_004B3230, 0, func_L39_004BD350);
    gate = DNAS_STRING("gate1.eu.dnas.playstation.org");
    ts = DNAS_STRING("ts01.eu.dnas.playstation.org");
    if (dnas_session_004B3230.unk10734 > 0) {
        mp_strncpy(dnas_session_004B3230.host, ts, 0x200);
    } else {
        mp_strncpy(dnas_session_004B3230.host, gate, 0x200);
    }
    DNAS_END(func_L39_004B3230, 0, func_L39_004BD350);
    ret = -107;
    /* Set the HTTP header, message body and combined send buffers. */
    dnas_session_004B3230.unk1069C = dnas_http_buffer;
    dnas_session_004B3230.unk106A4 = dnas_message_buffer;
    dnas_session_004B3230.unk106AC = dnas_send_buffer;
    if (dnas_transition(0, -1, 0) < 0) {
        goto fail;
    }
    if (timeout != 0) {
        dnas_session_004B3230.unk424 = (s32)dnas_timeout_stack;
        dnas_session_004B3230.unk41C = dnas_start_thread((s32)dnas_timeout_worker, (s32)dnas_timeout_stack, 0x1000, timeout->unk4, 0, (s32)dnas_timeout_label);
    if (dnas_session_004B3230.unk41C < 0) {
        ret = dnas_session_004B3230.unk41C;
        goto fail;
    }
    }
    if ((dnas_session_004B3230.unk420 = dnas_alloc_aligned(0x10, 0x10000)) == 0) {
        ret = -2;
        goto fail;
    }
    dnas_session_004B3230.unk418 = dnas_start_thread((s32)dnas_auth_worker, dnas_session_004B3230.unk420, 0x10000, priority, 0, (s32)dnas_worker_label);
    if (dnas_session_004B3230.unk418 < 0) {
        ret = dnas_session_004B3230.unk418;
        goto fail;
    }
    mp_wait_sema(dnas_session_004B3230.sema[0]);
    if (dnas_session_004B3230.unk106DC < 0) {
        ret = dnas_session_004B3230.unk106DC;
        goto fail;
    }
    dnas_initialized = 1;
    return 0;

fail:
    if (dnas_session_004B3230.unk418 > 0) {
        mp_terminate_thread(dnas_session_004B3230.unk418);
        mp_delete_thread(dnas_session_004B3230.unk418);
    }
    if (dnas_session_004B3230.unk420 != 0) {
        _sce_dnas_free(dnas_session_004B3230.unk420);
    }
    if (dnas_session_004B3230.sema[0] > 0) mp_delete_sema(dnas_session_004B3230.sema[0]);
    if (dnas_session_004B3230.sema[1] > 0) mp_delete_sema(dnas_session_004B3230.sema[1]);
    if (dnas_session_004B3230.sema[2] > 0) mp_delete_sema(dnas_session_004B3230.sema[2]);
    if (dnas_session_004B3230.sema[3] > 0) mp_delete_sema(dnas_session_004B3230.sema[3]);
    if (dnas_session_004B3230.sema[4] > 0) mp_delete_sema(dnas_session_004B3230.sema[4]);
    if (dnas_session_004B3230.sema[5] > 0) mp_delete_sema(dnas_session_004B3230.sema[5]);
    if (dnas_session_004B3230.sema[6] > 0) mp_delete_sema(dnas_session_004B3230.sema[6]);
    if (timeout != 0) {
        if (dnas_session_004B3230.unk41C > 0) {
            mp_terminate_thread(dnas_session_004B3230.unk41C);
            mp_delete_thread(dnas_session_004B3230.unk41C);
        }
        if (dnas_session_004B3230.sema[7] > 0) mp_delete_sema(dnas_session_004B3230.sema[7]);
    }
    dnas_heap_shutdown();
    return ret;
}
/* localdecomp:end func_L39_004B3230 */

/* localdecomp:start func_L39_004B3910 */
extern s32 dnas_init_workers(s32, s32, s32, s32, s32, s32, s32);

/* dnas_init: Initialize DNAS for the lobby with the given configuration, priority, test settings
 * and timeout options. Return -11 for missing configuration or the worker setup result. */
s32 dnas_init(s32 config, s32 priority, s32 test_server, s32 test_error, s32 options)
{
    if (config == 0) {
        return -11;
    }
    return dnas_init_workers(config, priority, test_server, test_error, 1, 0, options);
}
/* localdecomp:end func_L39_004B3910 */

LINKER_REMNANT("asm/levels", func_L39_004B3948);

/* localdecomp:start func_L39_004B3950 */
typedef struct {
    u8 pad0[0x10688];
    unsigned long flags;
    u8 pad1[0x4];
    s32 request;
    u8 pad2[0x20];
    s32 retry_flags;
    u8 pad3[0xC];
    s32 status_lock;
    u8 pad4[0x14];
    s32 command;
    u8 pad5[0x1C];
    s32 status[3];
} DnasAuthView;

extern s32 dnas_initialized;
extern DnasAuthView dnas_session_004B3950;
extern s32 dnas_optional_mode(void);
extern s32 dnas_device_ready(void);
extern s32 dnas_waiting_for_request(void);
extern void dnas_wake_request(void);
extern void dnas_wake_followup(void);
extern s32 mp_wait_sema(s32);
extern void mp_signal_sema(s32);

/* dnas_auth: Queue the authentication request and wake the worker. Return zero once queued or a
 * negative error. The lobby polls for completion separately. */
s32 dnas_auth(s32 request) {
    DnasAuthView *session = &dnas_session_004B3950;
    s32 *status = session->status;
    s32 result;

    if (request == 0) {
        return -11;
    }
    if (dnas_initialized == 0) {
        return -8;
    }
    result = dnas_optional_mode();
    if (result > 0) {
        result = dnas_device_ready();
        if (result < 0) {
            return result;
        }
        if (result == 0) {
            return -0x194;
        }
    } else if (result < 0) {
        return result;
    }
    if (dnas_waiting_for_request() == 0) {
        return -3;
    }
    session->request = request;
    session->flags = (((session->flags & ~0x3800) | 0x800) & ~0x700);
    result = dnas_optional_mode();
    if (result > 0) {
        if (!(dnas_session_004B3950.retry_flags & 1)) {
            session->flags = (session->flags & ~0xC000) | 0x8000;
        } else {
            session->flags = session->flags & ~0xC000;
        }
    } else if (result != 0) {
        return result;
    } else {
        session->flags = session->flags & ~0xC000;
    }
    session->command = 1;
    mp_wait_sema(dnas_session_004B3950.status_lock);
    /* Publish the pending state under the status lock. */
    status[0] = 9;
    status[2] = 1;
    mp_signal_sema(dnas_session_004B3950.status_lock);
    dnas_wake_request();
    dnas_wake_followup();
    return 0;
}
/* localdecomp:end func_L39_004B3950 */

/* localdecomp:start func_L39_004B3B18 */
typedef struct {
    u8 pad0[0x410];
    long timeout_ticks;           /* 0x410 */
    s32 worker_thread;            /* 0x418 */
    s32 timer_thread;            /* 0x41C */
    s32 worker_stack;            /* 0x420 */
    u8 pad424[0x106BC - 0x424];
    s32 sema[8];           /* 0x106BC */
    u8 pad106DC[0x106F0 - 0x106DC];
    s32 shutting_down;          /* 0x106F0 */
} DnasShutdownView;

extern s32 dnas_initialized;
extern DnasShutdownView dnas_session_004B3B18;
extern s32 dnas_device_shutdown(void);
extern s32 dnas_waiting_for_request(void);
extern s32 dnas_waiting_for_followup(void);
extern void dnas_wake_request(void);
extern void dnas_wake_followup(void);
extern void moby_ground_probe_thunk(s32);
extern void _sce_dnas_free(s32);
extern s32 dnas_random(void);
extern void dnas_heap_shutdown(void);
extern s32 mp_wait_sema(s32);
extern void mp_signal_sema(s32);
extern void mp_terminate_thread(s32);
extern void mp_delete_thread(s32);
extern s32 mp_delete_sema(s32);

/* dnas_shutdown: Stop the DNAS threads, release their semaphores and overwrite the session.
 * Return zero when inactive or finished, or a shutdown error. */
s32 dnas_shutdown(void) {
    u8 *bytes;
    u32 i;
    s32 result;

    dnas_device_shutdown();
    if (dnas_initialized != 0 && dnas_session_004B3B18.shutting_down <= 0) {
        mp_wait_sema(dnas_session_004B3B18.sema[6]);
        mp_signal_sema(dnas_session_004B3B18.sema[6]);
        if (dnas_waiting_for_request() == 0) {
            return -3;
        }
        dnas_session_004B3B18.shutting_down = 1;
        if (dnas_waiting_for_request() > 0) {
            dnas_wake_request();
        } else if (dnas_waiting_for_followup() > 0) {
            dnas_wake_followup();
        }
        mp_wait_sema(dnas_session_004B3B18.sema[4]);
        if (dnas_session_004B3B18.timeout_ticks != 0) {
            mp_terminate_thread(dnas_session_004B3B18.timer_thread);
            moby_ground_probe_thunk(dnas_session_004B3B18.timer_thread);
            mp_delete_thread(dnas_session_004B3B18.timer_thread);
            if (dnas_session_004B3B18.sema[7] > 0) {
                mp_delete_sema(dnas_session_004B3B18.sema[7]);
            }
        }
        mp_terminate_thread(dnas_session_004B3B18.worker_thread);
        mp_delete_thread(dnas_session_004B3B18.worker_thread);
        if ((result = mp_delete_sema(dnas_session_004B3B18.sema[0])) != dnas_session_004B3B18.sema[0]) return result;
        if ((result = mp_delete_sema(dnas_session_004B3B18.sema[1])) != dnas_session_004B3B18.sema[1]) return result;
        if ((result = mp_delete_sema(dnas_session_004B3B18.sema[2])) != dnas_session_004B3B18.sema[2]) return result;
        if ((result = mp_delete_sema(dnas_session_004B3B18.sema[3])) != dnas_session_004B3B18.sema[3]) return result;
        if ((result = mp_delete_sema(dnas_session_004B3B18.sema[4])) != dnas_session_004B3B18.sema[4]) return result;
        if ((result = mp_delete_sema(dnas_session_004B3B18.sema[5])) != dnas_session_004B3B18.sema[5]) return result;
        if ((result = mp_delete_sema(dnas_session_004B3B18.sema[6])) != dnas_session_004B3B18.sema[6]) return result;
        if (dnas_session_004B3B18.worker_stack != 0) {
            _sce_dnas_free(dnas_session_004B3B18.worker_stack);
        }
        bytes = (u8 *)&dnas_session_004B3B18;
        for (i = 0; i <= 0x1073F; i++) {
            bytes[i] = (u32)((f32)dnas_random() / 2147483647.0f * 256.0f);
        }
        dnas_heap_shutdown();
        dnas_initialized = 0;
    }
    return 0;
}
/* localdecomp:end func_L39_004B3B18 */

/* localdecomp:start func_L39_004B3E10 */
typedef struct {
    u8 pad0[0x418];
    s32 worker_thread;             /* 0x418 */
    u8 pad41c[0x106C8 - 0x41C];
    s32 status_lock;           /* 0x106C8 */
    s32 pad106CC;
    s32 io_gate;           /* 0x106D0 */
    u8 pad106D4[0x106F4 - 0x106D4];
    s32 abort_requested;           /* 0x106F4 */
    u8 pad106F8[0x10728 - 0x106F8];
    s32 (*cancel_io)(void);      /* 0x10728 */
} DnasAbortView;
extern s32 dnas_initialized;
extern DnasAbortView dnas_session_004B3E10;
extern s32 dnas_waiting_for_request(void);
extern s32 dnas_waiting_for_followup(void);
extern s32 mp_refer_thread_status(s32, s32 *);
extern s32 mp_wait_sema(s32 a0);
extern void mp_signal_sema(s32 a0);
extern s32 mp_poll_sema(s32);

/* dnas_abort: Mark the current authentication for cancellation and interrupt pending I/O where
 * possible. Return zero or a negative status. */
s32 dnas_abort(void) {
    s32 thread_status[12];
    s32 result;

    if (dnas_initialized == 0) {
        return -8;
    }
    if (dnas_waiting_for_request() > 0 || dnas_waiting_for_followup() > 0) {
        result = mp_refer_thread_status(dnas_session_004B3E10.worker_thread, thread_status);
        if (result < 0) {
            return result;
        }
        if (thread_status[0] != 2) {
            return -6;
        }
        mp_wait_sema(dnas_session_004B3E10.status_lock);
        dnas_session_004B3E10.abort_requested = 1;
        mp_signal_sema(dnas_session_004B3E10.status_lock);
        return 0;
    }
    mp_wait_sema(dnas_session_004B3E10.status_lock);
    dnas_session_004B3E10.abort_requested = 1;
    mp_signal_sema(dnas_session_004B3E10.status_lock);
    if (mp_poll_sema(dnas_session_004B3E10.io_gate) >= 0 && dnas_session_004B3E10.cancel_io() < 0) {
        return -6;
    }
    return 0;
}
/* localdecomp:end func_L39_004B3E10 */

/* localdecomp:start func_L39_004B3F28 */
extern s32 dnas_initialized;
extern u8 dnas_public_status[];

/* dnas_status: Copy the current 16-byte status to the caller, preserving its last word. The
 * lobby waits for type 5. Return zero or a negative error. */
s32 dnas_status(u8 *status)
{
    s32 saved = *(s32 *)(status + 0xC);
    u8 *src;
    u32 i;

    if (status == 0) {
        return -11;
    }
    if (dnas_initialized == 0) {
        return -8;
    }
    src = dnas_public_status;
    for (i = 0; i < 16; i++) {
        status[i] = src[i];
    }
    *(s32 *)(status + 0xC) = saved;
    return 0;
}
/* localdecomp:end func_L39_004B3F28 */

/* localdecomp:start func_L39_004B3F88 */
typedef struct {
    u8 pad0[0x204];
    s8 proxy_host[0x200];
    s32 mode;
    u16 proxy_port;
} DnasProxyView;

extern s32 dnas_initialized;
extern DnasProxyView dnas_session;
extern void mp_strncpy(void *, void *, s32);

/* dnas_proxy: Set the proxy host and port in mode 1 or disable the proxy in other modes. Return
 * zero or a negative error. */
s32 dnas_proxy(s32 mode, void *host, u16 port)
{
    if (host == 0 || port == 0) {
        return -11;
    }
    if (dnas_initialized == 0) {
        return -8;
    }
    if (mode == 1) {
        mp_strncpy(dnas_session.proxy_host, host, 0x200);
        dnas_session.proxy_port = port;
        if (dnas_session.proxy_host[0x1FF] != 0) {
            return -5;
        }
        dnas_session.mode = mode;
    } else {
        dnas_session.mode = 0;
    }
    return 0;
}
/* localdecomp:end func_L39_004B3F88 */

/* localdecomp:start func_L39_004B4020 */
/* dnas_get_proxy: Return the proxy mode and copy the active host and port into the supplied
 * outputs. Return zero or a negative error. */
s32 dnas_get_proxy(s32 *mode, void *host, s32 capacity, u16 *port)
{
    if (host == 0 || port == 0 || capacity <= 0) {
        return -11;
    }
    if (dnas_initialized == 0) {
        return -8;
    }
    if (dnas_session.mode != 0) {
        *mode = dnas_session.mode;
        /* `mp_strncpy` copies like memcpy and returns a pointer: the void declaration of the file gives $v0 for the lhu below */
        ((void *(*)(void *, void *, s32))mp_strncpy)(host, dnas_session.proxy_host, capacity);
        *port = dnas_session.proxy_port;
    } else {
        *mode = 0;
    }
    return 0;
}
/* localdecomp:end func_L39_004B4020 */

/* localdecomp:start func_L39_004B40C8 */
extern u32 dnas_swap_u16(u32);

/* dnas_write_version: Write protocol version 2.5 as two network order words at dst. Return four
 * bytes. */
s32 dnas_write_version(u16 *dst)
{
    dst[0] = dnas_swap_u16(2);
    dst[1] = dnas_swap_u16(5);
    return 4;
}
/* localdecomp:end func_L39_004B40C8 */

/* localdecomp:start func_L39_004B4108 */
extern u8 dnas_client_id[];

/* dnas_write_id: Copy the eight-byte identifier into the request at dst and return 8. */
s32 dnas_write_id(u8 *dst) {
    u8 *src;
    u32 i;

    DNAS_BEGIN(func_L39_004B4108, 0, func_L39_004BD350);
    src = dnas_client_id;
    for (i = 0; i < 8; i++) {
        dst[i] = src[i];
    }
    DNAS_END(func_L39_004B4108, 0, func_L39_004BD350);
    return 8;
}
/* localdecomp:end func_L39_004B4108 */

/* localdecomp:start func_L39_004B4208 */
extern u8 dnas_client_id[];

/* dnas_set_id: Save the eight-byte identifier from src for the initial request. Return 8. */
s32 dnas_set_id(u8 *src) {
    u8 *dst = dnas_client_id;
    u32 i;

    DNAS_BEGIN(func_L39_004B4208, 0, func_L39_004BD350);
    for (i = 0; i < 8; i++) {
        dst[i] = src[i];
    }
    DNAS_END(func_L39_004B4208, 0, func_L39_004BD350);
    return 8;
}
/* localdecomp:end func_L39_004B4208 */

/* localdecomp:start func_L39_004B4310 */
extern u8 dnas_input_block[];

/* dnas_set_input_block: Copy the 64 KiB input from src into session storage. Return its size in
 * bytes. */
s32 dnas_set_input_block(u8 *src) {
    u8 *dst = dnas_input_block;
    u32 i;

    DNAS_BEGIN(func_L39_004B4310, 0, func_L39_004BD350);
    for (i = 0; i < 0x10000; i++) {
        dst[i] = src[i];
    }
    DNAS_END(func_L39_004B4310, 0, func_L39_004BD350);
    return 0x10000;
}
/* localdecomp:end func_L39_004B4310 */

/* localdecomp:start func_L39_004B4420 */
extern u8 dnas_header_token[];

/* dnas_write_token: Put the server token into the outgoing header at dst. Return 32. */
s32 dnas_write_token(u8 *dst) {
    u8 *src;
    u32 i;

    DNAS_BEGIN(func_L39_004B4420, 0, func_L39_004BD350);
    src = dnas_header_token;
    for (i = 0; i < 0x20; i++) {
        dst[i] = src[i];
    }
    DNAS_END(func_L39_004B4420, 0, func_L39_004BD350);
    return 0x20;
}
/* localdecomp:end func_L39_004B4420 */

/* localdecomp:start func_L39_004B4520 */
extern u8 dnas_header_token[];

/* dnas_save_token: Save 32 bytes from the incoming header for later requests. Return 32. */
s32 dnas_save_token(u8 *src) {
    u8 *dst;
    u32 i;

    DNAS_BEGIN(func_L39_004B4520, 0, func_L39_004BD350);
    dst = dnas_header_token;
    for (i = 0; i < 0x20; i++) {
        dst[i] = src[i];
    }
    DNAS_END(func_L39_004B4520, 0, func_L39_004BD350);
    return 0x20;
}
/* localdecomp:end func_L39_004B4520 */

/* localdecomp:start func_L39_004B4620 */
extern u8 dnas_challenge_flag;

/* dnas_save_challenge_flag: Save the optional leading challenge byte from src and return 1. */
s32 dnas_save_challenge_flag(u8 *src) {
    DNAS_BEGIN(func_L39_004B4620, 0, func_L39_004BD350);
    dnas_challenge_flag = *src;
    DNAS_END(func_L39_004B4620, 0, func_L39_004BD350);
    return 1;
}
/* localdecomp:end func_L39_004B4620 */

/* localdecomp:start func_L39_004B4700 */
extern u8 dnas_challenge[];

/* dnas_save_challenge: Copy the 288-byte challenge from src into the session and return 288. */
s32 dnas_save_challenge(u8 *src) {
    u8 *dst;
    u32 i;

    DNAS_BEGIN(func_L39_004B4700, 0, func_L39_004BD350);
    dst = dnas_challenge;
    for (i = 0; i < 0x120; i++) {
        dst[i] = src[i];
    }
    DNAS_END(func_L39_004B4700, 0, func_L39_004BD350);
    return 0x120;
}
/* localdecomp:end func_L39_004B4700 */

/* localdecomp:start func_L39_004B4800 */
extern u8 dnas_result_code;

/* dnas_save_result_code: Save the first byte of the final reply from src and return 1. */
s32 dnas_save_result_code(u8 *src) {
    DNAS_BEGIN(func_L39_004B4800, 0, func_L39_004BD350);
    dnas_result_code = *src;
    DNAS_END(func_L39_004B4800, 0, func_L39_004BD350);
    return 1;
}
/* localdecomp:end func_L39_004B4800 */

/* localdecomp:start func_L39_004B48E0 */
/* log: same form as `dnas_save_challenge_flag` in this file; first try */
extern u8 dnas_result_detail;

/* dnas_save_result_detail: Save the second byte of the final reply from src and return 1. */
s32 dnas_save_result_detail(u8 *src) {
    DNAS_BEGIN(func_L39_004B48E0, 0, func_L39_004BD350);
    dnas_result_detail = *src;
    DNAS_END(func_L39_004B48E0, 0, func_L39_004BD350);
    return 1;
}
/* localdecomp:end func_L39_004B48E0 */

/* localdecomp:start func_L39_004B49C0 */
extern u8 dnas_tagged_status;

/* dnas_save_tagged_status: Read the status byte before a tagged payload and return 1. */
s32 dnas_save_tagged_status(u8 *src) {
    DNAS_BEGIN(func_L39_004B49C0, 0, func_L39_004BD350);
    dnas_tagged_status = *src;
    DNAS_END(func_L39_004B49C0, 0, func_L39_004BD350);
    return 1;
}
/* localdecomp:end func_L39_004B49C0 */

/* localdecomp:start func_L39_004B4AA0 */
extern u8 dnas_header_pair[];

/* dnas_write_header_pair: Copy the two session bytes into the request header at dst and return
 * 2. */
s32 dnas_write_header_pair(u8 *dst) {
    u8 *src;
    s32 i;

    DNAS_BEGIN(func_L39_004B4AA0, 0, func_L39_004BD350);
    src = dnas_header_pair;
    for (i = 0; i < 2; i++) {
        dst[i] = src[i];
    }
    DNAS_END(func_L39_004B4AA0, 0, func_L39_004BD350);
    return 2;
}
/* localdecomp:end func_L39_004B4AA0 */

/* localdecomp:start func_L39_004B4BA0 */
extern u16 *dnas_request_word;

/* dnas_write_request_word: Store the request word at dst in network order and return 2. */
s32 dnas_write_request_word(u8 *dst) {
    DNAS_BEGIN(func_L39_004B4BA0, 0, func_L39_004BD350);
    *(u16 *)dst = dnas_swap_u16(*dnas_request_word);
    DNAS_END(func_L39_004B4BA0, 0, func_L39_004BD350);
    return 2;
}
/* localdecomp:end func_L39_004B4BA0 */

/* localdecomp:start func_L39_004B4C88 */
typedef struct {
    u8 pad0[4];
    u8 tag[6];
} DnasWriteTagView;

/* dnas_write_tag: Write the six-byte tag from record to dst and return 6. */
s32 dnas_write_tag(u8 *dst, u8 *record) {
    DnasWriteTagView *view = (DnasWriteTagView *)record;
    s32 i;

    DNAS_BEGIN(func_L39_004B4C88, 0, func_L39_004BD350);
    for (i = 0; i < 6; i++) {
        dst[i] = view->tag[i];
    }
    DNAS_END(func_L39_004B4C88, 0, func_L39_004BD350);
    return 6;
}
/* localdecomp:end func_L39_004B4C88 */

/* localdecomp:start func_L39_004B4D90 */
/* log: struct view of a1 (6-byte field at 4), the copy of `dnas_write_tag` turned round */
typedef struct {
    u8 pad0[4];
    u8 tag[6];
} DnasReadTagView;

/* dnas_read_tag: Copy the six-byte tag at src into record and return 6. */
s32 dnas_read_tag(u8 *src, u8 *record) {
    DnasReadTagView *view = (DnasReadTagView *)record;
    s32 i;

    DNAS_BEGIN(func_L39_004B4D90, 0, func_L39_004BD350);
    for (i = 0; i < 6; i++) {
        view->tag[i] = src[i];
    }
    DNAS_END(func_L39_004B4D90, 0, func_L39_004BD350);
    return 6;
}
/* localdecomp:end func_L39_004B4D90 */

/* localdecomp:start func_L39_004B4E98 */
typedef struct {
    u8 pad0[0x10];
    u8 *buf;
} DnasReadTaggedLengthView;

extern u32 dnas_swap_u32(u32);

/* copy_004B4E98: Copy n bytes from the source to the destination. */
static __inline__ void copy_004B4E98(u8 *dst, u8 *src, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

/* from `dnas_read_payload_length` in this file (the same code with the buffer field at 8) */
/* dnas_read_tagged_length: Decode the four bytes at src into the tagged reply length at dst.
 * Return 4 or -106 outside 1 through 32768. */
s32 dnas_read_tagged_length(u8 *src, DnasReadTaggedLengthView *dst) {
    u32 length;
    s32 ret;
    u32 decoded;

    DNAS_BEGIN(func_L39_004B4E98, 0, func_L39_004BD350);
    ret = 4;
    copy_004B4E98((u8 *)&length, src, 4);
    decoded = dnas_swap_u32(length);
    length = decoded;
    if (decoded == 0 || length > 0x8000) {
        ret = -106;
    } else {
        copy_004B4E98(dst->buf, (u8 *)&length, 4);
    }
    DNAS_END(func_L39_004B4E98, 0, func_L39_004BD350);
    return ret;
}
/* localdecomp:end func_L39_004B4E98 */

/* localdecomp:start func_L39_004B5000 */
typedef struct {
    u8 pad0[0xC];
    u8 *buf;
    s32 *len;
} DnasReadTaggedPayloadView;

/* dnas_read_tagged_payload: Fill the tagged reply buffer from src and return the previously
 * decoded length. */
s32 dnas_read_tagged_payload(u8 *src, DnasReadTaggedPayloadView *reply) {
    u8 *buf;
    s32 n;
    s32 i;

    DNAS_BEGIN(func_L39_004B5000, 0, func_L39_004BD350);
    buf = reply->buf;
    n = *reply->len;
    for (i = 0; i < n; i++) {
        buf[i] = src[i];
    }
    DNAS_END(func_L39_004B5000, 0, func_L39_004BD350);
    return n;
}
/* localdecomp:end func_L39_004B5000 */

/* localdecomp:start func_L39_004B5118 */
extern u32 dnas_swap_u32(u32);
extern u32 *dnas_request_size;

/* dnas_write_request_size: Write the session size word at dst in network order and return 4. */
s32 dnas_write_request_size(u32 *dst) {
    DNAS_BEGIN(func_L39_004B5118, 0, func_L39_004BD350);
    *dst = dnas_swap_u32(*dnas_request_size);
    DNAS_END(func_L39_004B5118, 0, func_L39_004BD350);
    return 4;
}
/* localdecomp:end func_L39_004B5118 */

/* localdecomp:start func_L39_004B5200 */
/* dnas_copy_fixed_block: Copy the fixed 128-byte field from src to dst and return 128. */
s32 dnas_copy_fixed_block(u8 *dst, u8 *src) {
    u32 i;

    DNAS_BEGIN(func_L39_004B5200, 0, func_L39_004BD350);
    for (i = 0; i < 0x80; i++) {
        dst[i] = src[i];
    }
    DNAS_END(func_L39_004B5200, 0, func_L39_004BD350);
    return 0x80;
}
/* localdecomp:end func_L39_004B5200 */

/* localdecomp:start func_L39_004B5308 */
/* log: same form as `dnas_save_challenge_flag` in this file; first try */
extern u8 dnas_payload_status;

/* dnas_save_payload_status: Save the status byte preceding a variable reply from src and return
 * 1. */
s32 dnas_save_payload_status(u8 *src) {
    DNAS_BEGIN(func_L39_004B5308, 0, func_L39_004BD350);
    dnas_payload_status = *src;
    DNAS_END(func_L39_004B5308, 0, func_L39_004BD350);
    return 1;
}
/* localdecomp:end func_L39_004B5308 */

/* localdecomp:start func_L39_004B53E8 */
extern u8 dnas_ack_byte;

/* dnas_save_ack: Save the single acknowledgement byte from src and return 1. */
s32 dnas_save_ack(u8 *src) {
    DNAS_BEGIN(func_L39_004B53E8, 0, func_L39_004BD350);
    dnas_ack_byte = *src;
    DNAS_END(func_L39_004B53E8, 0, func_L39_004BD350);
    return 1;
}
/* localdecomp:end func_L39_004B53E8 */

/* localdecomp:start func_L39_004B54C8 */
typedef struct {
    u8 pad0[8];
    u8 *buf;
} DnasReadPayloadLengthView;

extern u32 dnas_swap_u32(u32);

/* copy_004B54C8: Copy n bytes from the source to the destination. */
static __inline__ void copy_004B54C8(u8 *dst, u8 *src, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        dst[i] = src[i];
    }
}

/* dnas_read_payload_length: Read the four bytes at src into the untagged reply length at dst.
 * Return 4 or -106 outside 1 through 32768. */
s32 dnas_read_payload_length(u8 *src, DnasReadPayloadLengthView *dst) {
    u32 length;
    s32 ret;
    u32 decoded;

    DNAS_BEGIN(func_L39_004B54C8, 0, func_L39_004BD350);
    ret = 4;
    copy_004B54C8((u8 *)&length, src, 4);
    decoded = dnas_swap_u32(length);
    length = decoded;
    if (decoded == 0 || length > 0x8000) {
        ret = -106;
    } else {
        copy_004B54C8(dst->buf, (u8 *)&length, 4);
    }
    DNAS_END(func_L39_004B54C8, 0, func_L39_004BD350);
    return ret;
}
/* localdecomp:end func_L39_004B54C8 */

/* localdecomp:start func_L39_004B5630 */
typedef struct {
    u8 pad0[0x4];
    u8 *buf;
    s32 *len;
} DnasReadPayloadView;

/* dnas_read_payload: Copy the untagged payload from src to the reply buffer and return its
 * decoded length. */
s32 dnas_read_payload(u8 *src, DnasReadPayloadView *reply) {
    u8 *buf;
    s32 n;
    s32 i;

    DNAS_BEGIN(func_L39_004B5630, 0, func_L39_004BD350);
    buf = reply->buf;
    n = *reply->len;
    for (i = 0; i < n; i++) {
        buf[i] = src[i];
    }
    DNAS_END(func_L39_004B5630, 0, func_L39_004BD350);
    return n;
}
/* localdecomp:end func_L39_004B5630 */

/* localdecomp:start func_L39_004B5748 */
/* bcopy_004B5748: Copy n bytes from the source to the destination. */
static __inline__ void bcopy_004B5748(void *src, void *dst, u32 n) {
    u8 *s = src;
    u8 *d = dst;
    u32 k = 0;
    do {
        d[k] = s[k];
        if (++k >= n) {
            break;
        }
    } while (1);
}

/* dnas_decode_error: Translate the response byte at src into a negative DNAS error at out.
 * Return one byte consumed. */
s32 dnas_decode_error(u8 *src, s32 *out) {
    u8 code;

    DNAS_BEGIN(func_L39_004B5748, 0, func_L39_004BD350);
    bcopy_004B5748(src, &code, 1);
    switch (code) {
    case 0:
        *out = -108;
        break;
    case 1:
        *out = -101;
        break;
    case 2:
        *out = -102;
        break;
    case 3:
        *out = -103;
        break;
    case 4:
        *out = -104;
        break;
    case 5:
        *out = -105;
        break;
    case 9:
        *out = -110;
        break;
    /* Only the first such reply requests a retry. */
    case 0x60:
        if (!(dnas_session_004B3950.retry_flags & 1)) {
            *out = -109;
            dnas_session_004B3950.retry_flags |= 1;
            break;
        }
        /* fall through */
    default:
        *out = -800 - code;
        break;
    }
    DNAS_END(func_L39_004B5748, 0, func_L39_004BD350);
    return 1;
}
/* localdecomp:end func_L39_004B5748 */
