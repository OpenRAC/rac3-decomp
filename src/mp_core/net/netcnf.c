#include "common.h"
#include "structs/mp_net_netcnf.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

typedef struct {
    u8 pad00[0x24];
    s32 server;
    u8 pad28[0x04];
} ConfigClient_136D58;

extern const char mp_net_config_module_name[], mp_net_config_log_format[], mp_net_config_init_label[], mp_net_config_lookup_error[], mp_net_config_bind_error[];
extern ConfigClient_136D58 mp_net_config_client;
extern s32 mp_net_config_module_id;
extern s32 mp_net_config_ready;
extern s32 sce_sif_search_module(const char *);
extern void func_00128BF0(const char *, ...);
extern s32 sce_sif_bind_rpc(void *, s32, s32);
extern s32 func_00127108(s32);
extern s32 module_stop(s32, s32, const char *, s32 *);
extern s32 module_unload(s32);

/* localdecomp:start net_config_init */
/* net_config_init: Find the network configuration module and bind its RPC service. Retry the
 * bind every ten milliseconds until available. Return zero or a negative lookup error. */
s32 net_config_init(void) {
    s32 moduleId;

    mp_net_config_module_id = moduleId = sce_sif_search_module(mp_net_config_module_name);
    if (moduleId < 0) {
        func_00128BF0(mp_net_config_log_format, mp_net_config_init_label);
        func_00128BF0(mp_net_config_lookup_error, mp_net_config_module_name);
        mp_net_config_ready = 0;
    } else {
        while (1) {
            if (sce_sif_bind_rpc(&mp_net_config_client, 0x75499128, 0) < 0) {
                func_00128BF0(mp_net_config_log_format, mp_net_config_init_label);
                func_00128BF0(mp_net_config_bind_error);
            }
            if (mp_net_config_client.server != 0)
                break;
            func_00127108(10000);
        }
        mp_net_config_ready = 1;
    }
    return moduleId > 0 ? 0 : moduleId;
}
/* localdecomp:end net_config_init */
/* localdecomp:start net_config_shutdown */
/* net_config_shutdown: Stop and unload the configuration module. Return zero on success or
 * the module status on failure. The inactive path returns an uninitialized local. */
s32 net_config_shutdown(void) {
    s32 status;

    if (mp_net_config_ready) {
        if (module_stop(mp_net_config_module_id, 0, 0, &status) < 0)
            return status;
        status = module_unload(mp_net_config_module_id);
        if (status >= 0) {
            mp_net_config_ready = 0;
            status = 0;
        }
        return status;
    }
    return status;
}
/* localdecomp:end net_config_shutdown */
LINKER_REMNANT("asm/mp_core/remnants", func_00136EC8);

/* localdecomp:start ez_net_cnf_get_combination_list */
/* The request sent with RPC function 1: the buffer, its size and the name. */
typedef struct {
    u8 *buffer;
    s32 type;
    u8 pad08[8];
    char name[256];
    char options[112];
} ConfigListRequest_136ED0;
extern ConfigListRequest_136ED0 mp_net_config_request;
extern const char mp_net_config_inactive_error[], mp_net_config_result_format[], mp_net_config_list_label[], mp_net_config_alignment_error[];
extern void func_00126C58(void *, void *);
extern char *func_00120D28(char *, const char *, u32);
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);

/* ez_net_cnf_get_combination_list: Request configurations for name and type into a 64 byte
 * aligned buffer. Return the count or a negative error. The lobby passes type 6 and scans the
 * resulting slots. */
s32 ez_net_cnf_get_combination_list(const char *name, s32 type, u8 *buffer) {
    ConfigListRequest_136ED0 *request = &mp_net_config_request;
    if (!mp_net_config_ready) {
        func_00128BF0(mp_net_config_log_format, mp_net_config_list_label);
        func_00128BF0(mp_net_config_inactive_error);
        return -1;
    }
    if ((u32)buffer & 0x3F) {
        func_00128BF0(mp_net_config_log_format, mp_net_config_list_label);
        func_00128BF0(mp_net_config_alignment_error, buffer, 64);
        return -22;
    }
    /* Invalidate the 2048 byte list area before the IOP fills it. */
    func_00126C58(buffer, buffer + 0x7FF);
    request->buffer = buffer;
    request->type = type;
    func_00120D28(request->name, name, 255);
    sce_sif_call_rpc(&mp_net_config_client, 1, 0, request, sizeof(*request), request, 4, 0, 0);
    func_00128BF0(mp_net_config_log_format, mp_net_config_list_label);
    func_00128BF0(mp_net_config_result_format, request->buffer);
    return (s32)request->buffer;
}
/* localdecomp:end ez_net_cnf_get_combination_list */

typedef struct {
    u8 record[0xC8];
} ConfigEntry;
typedef struct {
    s32 count;
    u8 pad[0x2C];
} ConfigList;
extern const char mp_net_config_log_format[];
extern const char mp_net_config_entry_label[];
extern const char mp_net_config_empty_error[];
extern const char mp_net_config_index_error[];
extern void func_00128BF0(const char *, ...);
typedef struct {
    u8 *buffer;
    u8 pad04[12];
    char name[256];
    char options[112];
} ConfigRequest;
extern ConfigRequest mp_net_config_request_00137008;
extern u8 mp_net_config_client_00137008[];
extern s32 mp_net_config_ready;
extern const char mp_net_config_inactive_error[], mp_net_config_result_format[], mp_net_config_alignment_error[], mp_net_config_properties_label[];

extern void func_00126C58(void *, void *);
extern char *func_00120D28(char *, const char *, u32);
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);

/* localdecomp:start ez_net_cnf_get_combination */
/* ez_net_cnf_get_combination: Return the one based entry at index in table. Log and return
 * null for an empty list or an invalid index. */
ConfigEntry *ez_net_cnf_get_combination(ConfigList *table, s32 index) {
    if (table == 0 || table->count == 0) {
        func_00128BF0(mp_net_config_log_format, mp_net_config_entry_label);
        func_00128BF0(mp_net_config_empty_error);
        return 0;
    }
    if (index <= 0 || index > table->count) {
        func_00128BF0(mp_net_config_log_format, mp_net_config_entry_label);
        func_00128BF0(mp_net_config_index_error, index);
        return 0;
    }
    /* The 0x30 byte list header precedes 0xC8 byte entries. */
    return &((ConfigEntry *)(table + 1))[index - 1];
}
/* localdecomp:end ez_net_cnf_get_combination */

/* localdecomp:start ez_net_cnf_get_properties */
/* ez_net_cnf_get_properties: Load properties for name and the selected combination options
 * into a 64 byte aligned buffer. Return the service result or a negative setup error. */
s32 ez_net_cnf_get_properties(const char *name, const char *options, u8 *buffer) {
    ConfigRequest *request = &mp_net_config_request_00137008;
    if (!mp_net_config_ready) {
        func_00128BF0(mp_net_config_log_format, mp_net_config_properties_label);
        func_00128BF0(mp_net_config_inactive_error);
        return -1;
    }
    if ((u32)buffer & 0x3F) {
        func_00128BF0(mp_net_config_log_format, mp_net_config_properties_label);
        func_00128BF0(mp_net_config_alignment_error, buffer, 64);
        return -22;
    }
    func_00126C58(buffer, buffer + 0x133F);
    request->buffer = buffer;
    func_00120D28(request->name, name, 255);
    func_00120D28(request->options, options, 111);
    sce_sif_call_rpc(mp_net_config_client_00137008, 2, 0, request, sizeof(*request), request, 4, 0, 0);
    func_00128BF0(mp_net_config_log_format, mp_net_config_properties_label);
    func_00128BF0(mp_net_config_result_format, request->buffer);
    return (s32)request->buffer;
}
/* localdecomp:end ez_net_cnf_get_properties */

typedef struct {
    u8 pad00[0x24];
    s32 server;
    u8 pad28[0x04];
} RpcClient_1371F8;

extern const char mp_net_control_module_name[], mp_net_control_log_format[], mp_net_control_init_label[], mp_net_control_lookup_error[], mp_net_control_bind_error[];
extern RpcClient_1371F8 mp_net_control_client;
extern s32 mp_net_control_module_id;
extern s32 mp_net_control_ready;
extern s32 sce_sif_search_module(const char *);
extern void func_00128BF0(const char *, ...);
extern s32 sce_sif_bind_rpc(void *, s32, s32);
extern s32 func_00127108(s32);
extern s32 module_stop(s32, s32, const char *, s32 *);
extern s32 module_unload(s32);

/* localdecomp:start net_control_init */
/* net_control_init: Locate the network control module and retry binding service 0x75488909
 * until it supplies a server. Return zero or a negative lookup error. */
s32 net_control_init(void) {
    s32 moduleId;

    mp_net_control_module_id = moduleId = sce_sif_search_module(mp_net_control_module_name);
    if (moduleId < 0) {
        func_00128BF0(mp_net_control_log_format, mp_net_control_init_label);
        func_00128BF0(mp_net_control_lookup_error, mp_net_control_module_name);
        mp_net_control_ready = 0;
    } else {
        while (1) {
            if (sce_sif_bind_rpc(&mp_net_control_client, 0x75488909, 0) < 0) {
                func_00128BF0(mp_net_control_log_format, mp_net_control_init_label);
                func_00128BF0(mp_net_control_bind_error);
            }
            if (mp_net_control_client.server != 0)
                break;
            func_00127108(10000);
        }
        mp_net_control_ready = 1;
    }
    return moduleId > 0 ? 0 : moduleId;
}
/* localdecomp:end net_control_init */
/* localdecomp:start net_control_shutdown */
/* net_control_shutdown: Stop and unload the network control module unless mode bit 1 keeps it
 * resident. Return zero if skipped or successful and the module status on failure. */
s32 net_control_shutdown(s32 mode) {
    s32 status = 0;

    if (!(mode & 2) && mp_net_control_ready) {
        if (module_stop(mp_net_control_module_id, 0, 0, &status) < 0)
            goto out;
        status = module_unload(mp_net_control_module_id);
        if (status >= 0) {
            mp_net_control_ready = 0;
            status = 0;
        }
        return status;
    }
    return 0;
out:
    return status;
}
/* localdecomp:end net_control_shutdown */

extern s32 mp_net_control_ready;
extern u8 mp_net_control_client_00137370[];
extern NetControlPacket mp_net_control_packet;
extern const char mp_net_control_log_format[], mp_net_control_properties_label[], mp_net_control_inactive_error[], mp_net_control_alignment_error[], mp_net_control_result_format[];
extern void func_00128BF0(const char *, ...);
extern void func_00126B28(void *, void *);
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 ez_net_ctl_wait_event_to(s32);

/* localdecomp:start func_00137370 */
/* ez_net_ctl_set_properties: Submit the properties in buffer to the control service. Wait for
 * pending events to clear and return the final wait result or a negative setup error. */
s32 func_00137370(u8 *buffer) {
    NetControlPacket *packet = &mp_net_control_packet;
    s32 result;
    if (!mp_net_control_ready) {
        func_00128BF0(mp_net_control_log_format, mp_net_control_properties_label);
        func_00128BF0(mp_net_control_inactive_error);
        return -1;
    }
    if ((u32)buffer & 0x3F) {
        func_00128BF0(mp_net_control_log_format, mp_net_control_properties_label);
        func_00128BF0(mp_net_control_alignment_error, buffer, 64);
        return -22;
    }
    /* Synchronize the 0x1340 byte property block before passing its address to the IOP. */
    func_00126B28(buffer, buffer + 0x133F);
    packet->buffer = buffer;
    sce_sif_call_rpc(mp_net_control_client_00137370, 1, 0, packet, 4, packet, 4, 0, 0);
    result = packet->result;
    func_00128BF0(mp_net_control_log_format, mp_net_control_properties_label);
    func_00128BF0(mp_net_control_result_format, result);
    /* Wait in 2000 unit intervals while the event result is at least two. */
    do {
        result = ez_net_ctl_wait_event_to(2000);
    } while (result >= 2);
    return result;
}
/* localdecomp:end func_00137370 */

LINKER_REMNANT("asm/mp_core/remnants", func_00137488);

/* localdecomp:start ez_net_ctl_up_interface */
extern s32 mp_net_control_ready;
extern u8 mp_net_control_client_00137370[];
extern NetControlPacket mp_net_control_packet;
extern const char mp_net_control_log_format[], mp_net_control_up_label[], mp_net_control_inactive_error[];
extern void func_00128BF0(const char *, ...);
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);

/* ez_net_ctl_up_interface: Ask the IOP to bring up the interface with operation 5. Return the
 * service result or -1 if unbound. The lobby then polls for state 3. */
s32 ez_net_ctl_up_interface(void) {
    NetControlPacket *reply = &mp_net_control_packet;
    if (!mp_net_control_ready) {
        func_00128BF0(mp_net_control_log_format, mp_net_control_up_label);
        func_00128BF0(mp_net_control_inactive_error);
        return -1;
    }
    sce_sif_call_rpc(mp_net_control_client_00137370, 5, 0, 0, 0, reply, 4, 0, 0);
    return reply->result;
}
/* localdecomp:end ez_net_ctl_up_interface */

extern s32 mp_net_control_ready;
extern NetControlPacket mp_net_control_packet;
extern u8 mp_net_control_client_00137370[];
extern const char mp_net_control_log_format[];
extern const char mp_net_control_down_label[];
extern const char mp_net_control_inactive_error[];
extern void func_00128BF0(const char *, ...);
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern u8 mp_net_control_details[];
extern const char mp_net_control_status_label[];
extern void net_status_decode(void *, NetStatusRecord *, void *);
extern void net_status_format(void *, void *, NetStatusRecord *, void *);
extern const char mp_net_control_wait_label[];
extern const char mp_net_control_result_format[];

/* localdecomp:start ez_net_ctl_down_interface */
/* ez_net_ctl_down_interface: Request interface shutdown with operation 6. Return the service
 * result or -1 if unbound. The disconnect screen waits for state 5. */
s32 ez_net_ctl_down_interface(void) {
    s32 *reply = &mp_net_control_packet.result;

    if (!mp_net_control_ready) {
        func_00128BF0(mp_net_control_log_format, mp_net_control_down_label);
        func_00128BF0(mp_net_control_inactive_error);
        return -1;
    }

    sce_sif_call_rpc(mp_net_control_client_00137370, 6, 0, 0, 0, reply, 4, 0, 0);
    return *reply;
}
/* localdecomp:end ez_net_ctl_down_interface */

/* localdecomp:start ez_net_ctl_get_status */
/* ez_net_ctl_get_status: Read the interface status and decode its detail payload. Fill the
 * optional message up to capacity and return the service result or -1 if unbound. */
s32 ez_net_ctl_get_status(NetStatusRecord *status, void *message, void *capacity) {
    NetControlReply *reply = &mp_net_control_packet.reply;
    u8 *details;

    if (!mp_net_control_ready) {
        func_00128BF0(mp_net_control_log_format, mp_net_control_status_label);
        func_00128BF0(mp_net_control_inactive_error);
        return -1;
    }

    sce_sif_call_rpc(mp_net_control_client_00137370, 3, 0, 0, 0, reply, 0x180, 0, 0);
    details = mp_net_control_details;
    /* The reply holds a 256 byte text payload followed by the 56 byte status record. */
    *status = reply->status;
    net_status_decode(reply->payload, status, details);
    net_status_format(message, capacity, status, details);
    return reply->result;
}
/* localdecomp:end ez_net_ctl_get_status */

/* localdecomp:start ez_net_ctl_wait_event_to */
/* ez_net_ctl_wait_event_to: Wait for a network control event up to timeout. The request word
 * is overwritten by the result. Return that result or -1 if unbound. */
s32 ez_net_ctl_wait_event_to(s32 timeout) {
    s32 *reply = &mp_net_control_packet.result;

    if (!mp_net_control_ready) {
        func_00128BF0(mp_net_control_log_format, mp_net_control_wait_label);
        func_00128BF0(mp_net_control_inactive_error);
        return -1;
    }

    *reply = timeout;
    sce_sif_call_rpc(mp_net_control_client_00137370, 4, 0, reply, 4, reply, 4, 0, 0);
    if (*reply != -1) {
        func_00128BF0(mp_net_control_log_format, mp_net_control_wait_label);
        func_00128BF0(mp_net_control_result_format, *reply);
    }
    return *reply;
}
/* localdecomp:end ez_net_ctl_wait_event_to */
TEXT_FILL(1);
