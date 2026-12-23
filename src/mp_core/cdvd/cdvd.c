#include "common.h"
#include "structs/mp_cdvd.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_00128BF0(const char *, ...);
extern s32 cd_install_power_handler(void);
/* --- end of declarations from other files --- */

/* localdecomp:start cd_install_power_handler */
extern s32 mp_cd_power_inhibit_00138268[];
extern s32 mp_cd_power_registered_00138268[];
extern void cd_dispatch_power_event(void);
extern void sif_register_handler();
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);

/* cd_install_power_handler: Install the power event dispatcher for SIF command 0x80000012
 * while suppressing callbacks. Mark it installed and return one. */
s32 cd_install_power_handler(void) {
    s32 restoreInterrupts;
    mp_cd_power_inhibit_00138268[0] = 1;
    restoreInterrupts = func_0012CD60();
    sif_register_handler(0x80000012, cd_dispatch_power_event, 0);
    if (restoreInterrupts != 0) {
        func_0012CDB0();
    }
    mp_cd_power_inhibit_00138268[0] = 0;
    mp_cd_power_registered_00138268[0] = 1;
    return 1;
}
/* localdecomp:end cd_install_power_handler */

LINKER_REMNANT("asm/mp_core/remnants", func_001382E0);

/* localdecomp:start cd_acquire_normal */
/* libcdvd: init-style RPC bind under the sema (D_0019FC28); 2.9-ee-991111 */

extern void cd_init_semaphores_001382F0(void);
extern s32 func_001262B0(s32);
extern s32 func_00126280(s32);
extern void func_00128BF0_001382F0();
extern s32 sce_cd_sync(s32);
extern void sce_sif_init_rpc(s32);
extern s32 sce_sif_bind_rpc(void *, s32, s32);
extern volatile s32 mp_cd_normal_lock;
extern s32 mp_cd_debug;
extern s32 mp_cd_normal_command;
extern s32 mp_cd_normal_binding;
extern DiscClient_12AEA8 mp_cd_normal_client;
extern char mp_cd_normal_busy_format[];
extern char mp_cd_normal_bind_error[];

/* cd_acquire_normal: Reserve the normal command channel for command and bind service
 * 0x80000595 on demand. Return one with the lock held or zero if busy. */
s32 cd_acquire_normal(s32 command) {
    cd_init_semaphores_001382F0();
    if (mp_cd_normal_lock != func_001262B0(mp_cd_normal_lock)) {
        if (mp_cd_debug > 0) {
            func_00128BF0_001382F0(mp_cd_normal_busy_format, command, mp_cd_normal_command);
        }
        return 0;
    }
    mp_cd_normal_command = command;
    if (sce_cd_sync(1) != 0) {
        func_00126280(mp_cd_normal_lock);
        return 0;
    }
    sce_sif_init_rpc(0);
    if (mp_cd_normal_binding < 0) {
        while (1) {
            s32 delay;
            if (sce_sif_bind_rpc(&mp_cd_normal_client, 0x80000595, 0) < 0) {
                if (mp_cd_debug > 0) {
                    func_00128BF0_001382F0(mp_cd_normal_bind_error);
                }
                delay = 0x100000;
                while (--delay != -1) {
                }
            } else if (mp_cd_normal_client.server != 0) {
                mp_cd_normal_binding = 0;
                break;
            } else {
                delay = 0x100000;
                while (--delay != -1) {
                }
            }
        }
    }
    return 1;
}
/* localdecomp:end cd_acquire_normal */

/* localdecomp:start cd_check_read_ready */
extern s32 sce_sif_call_rpc();
extern volatile int mp_cd_normal_lock;

extern s32 func_00126280(s32);
extern volatile s32 mp_cd_normal_lock;
extern DiscClient_12AEA8 mp_cd_normal_client;
extern u8 mp_cd_read_ready_reply[];
/* cd_check_read_ready: Ask the normal command server for readiness with operation 14. Return
 * the reply or zero on failure. A reply of six prevents a read. */
s32 cd_check_read_ready(void) {
    s32 status;
    s32 readiness;

    if (cd_acquire_normal(2) == 0) {
        return 0;
    }
    status = sce_sif_call_rpc(&mp_cd_normal_client, 0xE, 0, 0, 0, mp_cd_read_ready_reply, 4, 0, 0);
    if (status < 0) {
        func_00126280(*(s32 *)&mp_cd_normal_lock);
        return 0;
    }
    readiness = *(s32 *)((u32)mp_cd_read_ready_reply | 0x20000000);
    func_00126280(*(s32 *)&mp_cd_normal_lock);
    return readiness;
}
/* localdecomp:end cd_check_read_ready */

/* localdecomp:start sce_cd_sync */
extern volatile int mp_cd_busy;
extern s32 mp_cd_debug;
extern DiscClient_12AEA8 mp_cd_normal_client;
extern u8 mp_cd_wait_message[];
extern s32 sce_sif_check_stat_rpc(void *);
extern s32 func_00127108(s32);
/* sce_cd_sync: Wait for both the disc busy flag and RPC to clear in mode zero. Other modes
 * poll. Return one if busy or zero when idle. */
s32 sce_cd_sync(s32 mode) {
    if (mode == 0) {
        if (mp_cd_debug > 0) {
            func_00128BF0(mp_cd_wait_message);
        }
        while (mp_cd_busy != 0 || sce_sif_check_stat_rpc(&mp_cd_normal_client) != 0) {
            func_00127108(0xFA0);
        }
        return 0;
    }
    if (mp_cd_busy != 0 || sce_sif_check_stat_rpc(&mp_cd_normal_client) != 0) {
        return 1;
    }
    return 0;
}
/* localdecomp:end sce_cd_sync */

/* localdecomp:start cd_sync_special */
extern s32 mp_cd_debug_00138580[];
extern u8 mp_cd_special_client_00138580[];
extern char mp_cd_wait_special_message[];
extern s32 sce_sif_check_stat_rpc(void *);
extern s32 func_00127108(s32);
extern void func_00128BF0_00138580(const char *, ...);

/* cd_sync_special: Poll the special command client if poll is nonzero, returning its busy
 * status. Otherwise wait in four millisecond steps and return zero. */
s32 cd_sync_special(s32 poll) {
    if (poll == 0) {
        if (mp_cd_debug_00138580[0] > 0) {
            func_00128BF0_00138580(mp_cd_wait_special_message);
        }
        while (sce_sif_check_stat_rpc(mp_cd_special_client_00138580) != 0) {
            func_00127108(0xFA0);
        }
        return 0;
    }
    return sce_sif_check_stat_rpc(mp_cd_special_client_00138580);
}
/* localdecomp:end cd_sync_special */

/* localdecomp:start cd_acquire_special */
typedef struct {
    u8 pad[0x24];
    s32 server;
} CdSpecialRpcClient;

extern volatile s32 mp_cd_special_lock;
extern s32 mp_cd_debug;
extern s32 mp_cd_special_command;
extern s32 mp_cd_special_binding;
extern CdSpecialRpcClient mp_cd_special_client_001385F0;
extern char mp_cd_special_busy_format[];
extern char mp_cd_special_bind_error[];
extern void cd_init_semaphores_001385F0(void);
extern s32 func_001262B0(s32);
extern s32 func_00126280(s32);
extern void func_00128BF0_001385F0(const char *, ...);
extern s32 cd_sync_special(s32);
extern void sce_sif_init_rpc(s32);
extern s32 sce_sif_bind_rpc_001385F0(CdSpecialRpcClient *, u32, s32);

/* cd_acquire_special: Reserve the special channel for command and bind service 0x80000593 if
 * necessary. Return one with the lock held or zero if busy. */
s32 cd_acquire_special(s32 command) {
    s32 delay;

    cd_init_semaphores_001385F0();
    if (mp_cd_special_lock != func_001262B0(mp_cd_special_lock)) {
        if (mp_cd_debug > 0) {
            func_00128BF0_001385F0(mp_cd_special_busy_format, command, mp_cd_special_command);
        }
        return 0;
    }
    mp_cd_special_command = command;
    if (cd_sync_special(1) != 0) {
        func_00126280(mp_cd_special_lock);
        return 0;
    }
    sce_sif_init_rpc(0);
    if (mp_cd_special_binding >= 0) {
        return 1;
    }
    while (1) {
        if (sce_sif_bind_rpc_001385F0(&mp_cd_special_client_001385F0, 0x80000593, 0) < 0) {
            if (mp_cd_debug > 0) {
                func_00128BF0_001385F0(mp_cd_special_bind_error);
            }
            delay = 0x100000;
            do {
                delay--;
            } while (delay != -1);
            continue;
        }
        if (mp_cd_special_client_001385F0.server != 0) {
            break;
        }
        delay = 0x100000;
        do {
            delay--;
        } while (delay != -1);
    }
    mp_cd_special_binding = 0;
    return 1;
}
/* localdecomp:end cd_acquire_special */

typedef struct {
    u8 pad[0x24];
    s32 server;
} CdInitRpcClient;

extern s32 mp_cd_debug;
extern volatile s32 mp_cd_callback_sema;
extern volatile s32 mp_cd_power_inhibit;
extern volatile s32 mp_cd_normal_lock;
extern volatile s32 mp_cd_special_lock;
extern s32 mp_cd_read_flags;
extern s32 mp_cd_normal_binding;
extern s32 mp_cd_initialized;
extern s32 mp_cd_power_registered;
extern s32 D_0019FC4C;
extern s32 mp_cd_ready_binding;
extern s32 mp_cd_special_binding;
extern s32 mp_cd_init_binding;
extern s32 mp_cd_init_attempts;
extern s32 mp_cd_special_reply[];
extern CdInitRpcClient mp_cd_init_client;
extern s32 mp_cd_init_request[];
extern char mp_cd_init_bind_error[];
extern char mp_cd_exit_message[];
extern s32 cd_sync_special(s32);
extern void sce_sif_init_rpc(s32);
extern s32 sce_sif_bind_rpc(void *, s32, s32);
extern void func_00128BF0(const char *, ...);
extern void func_001293E0(void *, s32);
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern void cd_shutdown_semaphores(void);
extern void cd_init_semaphores(void);
extern s32 cd_install_power_handler(void);

typedef struct { u8 pad[0x24]; s32 server; } CdDiskReadyRpcClient;
extern s32 mp_cd_legacy_ready;
extern CdDiskReadyRpcClient mp_cd_ready_client;
extern s32 mp_cd_ready_mode;
extern char mp_cd_ready_start_message[];
extern char mp_cd_ready_bind_error[];
extern char mp_cd_ready_end_message[];
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern s32 func_001262B0(s32);
extern s32 func_00126280(s32);

/* localdecomp:start mp_sce_cd_init */
/* mp_sce_cd_init: Initialize the disc RPC clients for mode or tear down their synchronization
 * objects for mode 5. Return zero on failure, one normally or two for an older version pair. */
s32 mp_sce_cd_init(s32 mode) {
    s32 status;
    s32 result;
    s32 delay;
    s32 serverStatus;
    s32 versionA;
    s32 versionB;
    s32 *reply;

    if (cd_sync_special(1) != 0) {
        return 0;
    }
    sce_sif_init_rpc(0);
    mp_cd_power_inhibit = 1;
    D_0019FC4C = -1;
    mp_cd_normal_binding = -1;
    mp_cd_special_binding = -1;
    mp_cd_ready_binding = -1;
    mp_cd_init_binding = -1;
    mp_cd_power_registered = -1;
    /* FAKEMATCH: volatile access orders this store for sched1, as in its boot_elf twin func_0012B300 */
    *(volatile s32 *)&mp_cd_read_flags = 0;
    mp_cd_init_attempts++;
    while (1) {
        status = sce_sif_bind_rpc(&mp_cd_init_client, 0x80000592, 0);
        if (status < 0) {
            if (mp_cd_debug > 0) {
                func_00128BF0(mp_cd_init_bind_error, status, mp_cd_init_attempts);
            }
            delay = 0x100000;
            do {
                delay--;
            } while (delay != -1);
            continue;
        }
        if (mp_cd_init_client.server != 0) {
            mp_cd_init_binding = 0;
            mp_cd_init_request[0] = mode;
            func_001293E0(mp_cd_init_request, 4);
            reply = mp_cd_special_reply;
            if (sce_sif_call_rpc(&mp_cd_init_client, 0, 0, mp_cd_init_request, 4, reply, 0x10, 0, 0) < 0) {
                mp_cd_power_inhibit = 0;
                return 0;
            }
            break;
        }
        delay = 0x100000;
        do {
            delay--;
        } while (delay != -1);
    }
    versionA = *(s32 *)((u32)&reply[1] | 0x20000000);
    versionB = *(s32 *)((u32)&reply[2] | 0x20000000);
    serverStatus = *(s32 *)((u32)&reply[3] | 0x20000000);
    result = 1;
    /* 0xFE enables diagnostics. Other ordinary replies carry two version words. */
    if (serverStatus != 0xFF) {
        if (serverStatus == 0xFE) {
            mp_cd_debug = 1;
        } else if (versionA / 256 < 2 || versionB / 256 < 2) {
            result = 2;
        }
    }
    mp_cd_power_inhibit = 0;
    switch (mode) {
    case 5:
        if (mp_cd_debug > 0) {
            func_00128BF0(mp_cd_exit_message);
        }
        cd_shutdown_semaphores();
        mp_cd_normal_lock = -1;
        mp_cd_special_lock = -1;
        mp_cd_callback_sema = -1;
        mp_cd_initialized = 0;
        break;
    case 0:
    case 1:
    default:
        cd_init_semaphores();
        cd_install_power_handler();
        mp_cd_initialized = 1;
        break;
    }
    return result;
}
/* localdecomp:end mp_sce_cd_init */
/* localdecomp:start mp_sce_cd_disk_ready */
/* mp_sce_cd_disk_ready: Ask service 0x8000059A for readiness in mode under the special
 * command lock. Return the drive reply, six when unavailable or -1 for some mode 8 failures. */
s32 mp_sce_cd_disk_ready(s32 mode) {
    s32 restoreInterrupts;
    s32 result;

    if (mp_cd_debug > 0) {
        func_00128BF0(mp_cd_ready_start_message);
    }
    restoreInterrupts = func_0012CD60();
    mp_cd_legacy_ready = 1;
    if (restoreInterrupts) {
        func_0012CDB0();
    }
    cd_init_semaphores();
    if (mp_cd_special_lock != func_001262B0(mp_cd_special_lock)) {
        return 6;
    }
    if (cd_sync_special(1) != 0) {
        func_00126280(mp_cd_special_lock);
        return mode != 8 ? 6 : -1;
    }
    sce_sif_init_rpc(0);
    if (mp_cd_ready_binding < 0) {
        while (1) {
            s32 delay;
            if (sce_sif_bind_rpc(&mp_cd_ready_client, 0x8000059A, 0) < 0) {
                if (mp_cd_debug > 0) {
                    func_00128BF0(mp_cd_ready_bind_error);
                }
                delay = 0x100000;
                while (--delay != -1) {
                }
            } else if (mp_cd_ready_client.server != 0) {
                mp_cd_ready_binding = 0;
                break;
            } else {
                delay = 0x100000;
                while (--delay != -1) {
                }
            }
        }
    }
    mp_cd_ready_mode = mode;
    func_001293E0(&mp_cd_ready_mode, 4);
    if (sce_sif_call_rpc(&mp_cd_ready_client, 0, 0, &mp_cd_ready_mode, 4, mp_cd_special_reply, 4, 0, 0) < 0) {
        func_00126280(mp_cd_special_lock);
        return mode != 8 ? 6 : -1;
    }
    if (mp_cd_debug > 0) {
        func_00128BF0(mp_cd_ready_end_message);
    }
    result = *(s32 *)((u32)mp_cd_special_reply | 0x20000000);
    func_00126280(mp_cd_special_lock);
    return result;
}
/* localdecomp:end mp_sce_cd_disk_ready */

/* localdecomp:start cd_disk_ready_extended */
typedef struct {
    u8 pad0[0x24];
    int server;
    u8 pad28[0x40 - 0x28];
} CdReadyRpcClient;
extern int mp_cd_debug;
extern volatile int mp_cd_ready_lock;
extern int mp_cd_legacy_ready;
extern int mp_cd_ready_binding;
extern char mp_cd_ready_bind_error[];
extern char mp_cd_ready_end_message[];
extern char mp_cd_extended_ready_message[];
extern CdReadyRpcClient mp_cd_ready_client_00138C48;
extern int mp_cd_ready_mode;
extern int mp_cd_extended_ready_reply[];
extern void func_00128BF0(const char *, ...);
extern int func_00126280();
extern int func_001262B0();
extern int sce_sif_init_rpc_00138C48();
extern void func_001293E0();
extern void cd_init_semaphores(void);
extern int mp_sce_cd_disk_ready();
extern int func_0012CD60();
extern int func_0012CDB0_00138C48();
extern s32 sce_sif_bind_rpc(void *, s32, s32);
extern s32 sce_sif_call_rpc();

/* cd_disk_ready_extended: Query service 0x8000059C for mode and fall back to the older ready
 * service after repeated empty binds. Return the drive status, six if unavailable or -1 for
 * mode 8 failure. */
int cd_disk_ready_extended(int mode)
{
    int attempts;
    int delay;
    int result;
    int nextAttempt;

    if (mp_cd_debug > 0) {
        func_00128BF0(mp_cd_extended_ready_message);
    }
    cd_init_semaphores();
    if (mp_cd_ready_lock != func_001262B0(mp_cd_ready_lock)) {
        return mode != 8 ? 6 : -1;
    }
    sce_sif_init_rpc_00138C48(0);
    attempts = 0;
    if (mp_cd_ready_binding < 0) {
        for (;;) {
    bind:
        if (sce_sif_bind_rpc(&mp_cd_ready_client_00138C48, 0x8000059C, 0) < 0) {
            if (mp_cd_debug > 0) {
                func_00128BF0(mp_cd_ready_bind_error);
            }
            delay = 0x100000;
            while (delay--) {
            }
            goto bind;
        }
        if (mp_cd_ready_client_00138C48.server != 0) {
            mp_cd_ready_binding = 0;
            break;
        }
        if (attempts > 16) {
            func_00126280(mp_cd_ready_lock);
            return mp_sce_cd_disk_ready(mode);
        }
        nextAttempt = attempts + 1;
        delay = 0x100000;
        while (delay--) {
        }
        attempts = nextAttempt;
        }
    }
    result = func_0012CD60();
    mp_cd_legacy_ready = 0;
    if (result) {
        func_0012CDB0_00138C48();
    }
    mp_cd_ready_mode = mode;
    func_001293E0(&mp_cd_ready_mode, 4);
    if (sce_sif_call_rpc(&mp_cd_ready_client_00138C48, 0, 0, &mp_cd_ready_mode, 4, mp_cd_extended_ready_reply, 4, 0, 0) < 0) {
        func_00126280(mp_cd_ready_lock);
        return mode != 8 ? 6 : -1;
    }
    if (mp_cd_debug > 0) {
        func_00128BF0(mp_cd_ready_end_message);
    }
    result = *(int *)((u32)mp_cd_extended_ready_reply | 0x20000000);
    func_00126280(mp_cd_ready_lock);
    return result;
}
/* localdecomp:end cd_disk_ready_extended */
