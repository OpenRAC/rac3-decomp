#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/sif/sce_pad_info_mode.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/globals_system.h"
#include "structs/mc_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 12A948.c's earlier functions (tools/port_from_us.py) */
extern s32 sif_call_rpc();
extern s32 sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
GsGParam *sce_gs_get_gparam(void);
u64 gs_put_imr_syscall(u64 imr);
void mask_interrupt_boot(int n);
void remove_intc_handler_syscall(int n, int id);
void set_crt_mode_syscall(int inter, int omode, int ffmode);
short sceGszbufaddr(short psm, short w, short h);
extern void mask_interrupt_boot(int n);
extern void remove_intc_handler_syscall(int n, int id);
typedef struct {
    u8 data[0x58];
    s32 frame;
    u8 pad5C[0x80 - 0x5C];
} Pd_12F2A0;
extern Pd_12F2A0 *sce_pad_get_dma_data(s32, s32, Pd_12F2A0 *);
extern struct PadPortSlots pad_port_slots_0012F608[][4];
extern void sce_pad_get_dma_data_0012F608(s32, s32, void *);

/* localdecomp:start func_0012F728 */

typedef struct {
    u8 pad[0x50];
    u16 mode_table[0xA];
    u8 model;
    u8 current_id;
    u8 pad66[2];
    u8 mode_count;
    u8 current_mode_offset;
    u8 pad6A[7];
    u8 request_state;
    u8 info_ready;
    u8 pad73[0xD];
} ScePadInfoModePadData;

/* Queries the controller modes of an open pad. Query 1 returns the current ID type, 2 the
   current extended ID, 3 the current mode's table offset, and 4 the number of modes (index -1)
   or the mode table entry at index. Returns 0 when not available. */
s32 sce_pad_info_mode(s32 port, s32 slot, s32 query, s32 index) {
    ScePadInfoModePadData data;
    u8 current_id;

    if (pad_port_slots_0012F608[port][slot].open == 0) {
        return 0;
    }
    sce_pad_get_dma_data_0012F608(port, slot, &data);
    if (data.info_ready != 1) {
        return 0;
    }
    if (data.request_state == 2) {
        return 0;
    }
    switch (query) {
    case 1:
        current_id = data.current_id;
        /* ID 0xF3 is probably the pad's configuration mode, which is not reported as a
           controller type. */
        if (current_id == 0xF3) {
            return 0;
        }
        return current_id >> 4;
    case 2:
        if (data.model == 1) {
            return 0;
        }
        return data.mode_table[data.current_mode_offset];
    case 3:
        if (data.model == 1) {
            return 0;
        }
        return data.current_mode_offset;
    case 4:
        if (data.model == 1) {
            return 0;
        }
        if (index == -1) {
            return data.mode_count;
        }
        if (index < data.mode_count) {
            return data.mode_table[index];
        }
        return 0;
    }
    return 0;
}
/* localdecomp:end func_0012F728 */

/* localdecomp:start func_0012F860 */
extern struct PadRpcBuffer pad_rpc_buffer;
extern u8 pad_rpc_clients[];
extern void sce_pad_set_req_state_0012F860(int port, int slot, int n);

/* Sends pad RPC command 6, which sets the main mode (mode offset and lock setting) of a port and
   slot. When the reply is 1 the request state is set to 2 (busy). Returns the reply, or 0 if the
   call fails. */
int sce_pad_set_main_mode(int port, int slot, int mode, int lock)
{
    struct PadRpcBuffer *packet;
    int result;

    packet = &pad_rpc_buffer;
    packet->data = mode;
    packet->result = lock;
    pad_rpc_buffer.command = 6;
    packet->port = port;
    packet->slot = slot;
    if (sif_call_rpc(pad_rpc_clients, 1, 0, packet, 0x80, packet, 0x80, 0, 0) < 0) {
        return 0;
    }
    result = packet->result_14;
    if (result == 1) {
        sce_pad_set_req_state_0012F860(port, slot, 2);
        result = packet->result_14;
    }
    return result;
}
/* localdecomp:end func_0012F860 */

/* localdecomp:start func_0012F918 */
/* libpad: set the actuator alignment (scePadSetActAlign-style); 2.9-ee-991111 */
typedef struct {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 length;
    /* 0x0C */ u8 act[6];
} ScePadInfoModePadSendBuffer;

extern void sce_pad_get_dma_data_0012F918(s32, s32, u8 *);
extern s32 pad_send_request(s32, s32);
extern struct PadPortSlots pad_port_slots_0012F918[][4];

/* Sets the values of a pad's actuators (vibration motors): copies 6 bytes from data into the
   slot's send buffer and DMAs it to the IOP. Returns 1 on success, 0 if the pad data is not
   ready or the transfer fails. */
s32 sce_pad_set_actuators(s32 port, s32 slot, u8 *values) {
    u8 data_block[0x80];
    ScePadInfoModePadSendBuffer *send_buffer;
    s32 i;

    sce_pad_get_dma_data_0012F918(port, slot, data_block);
    if (data_block[0x72] != 1) {
        return 0;
    }
    send_buffer = pad_port_slots_0012F918[port][slot].send_buffer;
    for (i = 0; i < 6; i++) {
        send_buffer->act[i] = values[i];
    }
    send_buffer->unk_04 = 1;
    send_buffer->length = 6;
    if (pad_send_request(port, slot) != 1) {
        return 0;
    }
    return 1;
}
/* localdecomp:end func_0012F918 */

/* localdecomp:start func_0012F9E0 */
typedef struct {
    s32 command;
    s32 port;
    s32 slot;
    u8 data[8];
    s32 result;
    u8 pad18[0x80 - 0x18];
} PadActAlignRequest;

extern PadActAlignRequest pad_rpc_buffer_0012F9E0;
extern s32 sce_pad_set_req_state_0012F9E0(s32, s32, s32);

/* Sends pad RPC command 8 with 6 bytes that map the send values to the actuators. When the reply
   is 1 the request state is set to 2 (busy). Returns the reply, or 0 if the call fails. */
s32 sce_pad_set_actuator_align(s32 port, s32 slot, u8 *align)
{
    s32 i;
    PadActAlignRequest *packet = &pad_rpc_buffer_0012F9E0;

    packet->command = 8;
    packet->port = port;
    packet->slot = slot;
    for (i = 0; i < 6; i++) {
        packet->data[i] = align[i];
    }
    if (sif_call_rpc(pad_rpc_clients, 1, 0, packet, 0x80, packet, 0x80, 0, 0) < 0) {
        return 0;
    }
    if (packet->result == 1) {
        sce_pad_set_req_state_0012F9E0(port, slot, 2);
    }
    return packet->result;
}
/* localdecomp:end func_0012F9E0 */

/* localdecomp:start func_0012FAB8 */

extern struct PadPortSlots pad_port_slots_12FAB8[2][4];

/* Returns the 32-bit button mask stored at bytes 0x79 to 0x7C of the newest pad block, probably
   the buttons that support pressure sensing. Returns 0 if the port is closed or the pad does not
   report it. */
s32 sce_pad_get_button_mask(s32 port, s32 slot)
{
    u8 data[0x80];

    if (pad_port_slots_12FAB8[port][slot].open == 0) {
        return 0;
    }
    sce_pad_get_dma_data(port, slot, (Pd_12F2A0 *)data);
    if (data[0x72] != 1) {
        return 0;
    }
    if (data[0x64] < 2) {
        return 0;
    }
    if (data[0x66] < 2) {
        return 0;
    }
    return data[0x79] + ((u64)data[0x7A] << 8) + (data[0x7B] << 16) + ((u64)data[0x7C] << 24);
}
/* localdecomp:end func_0012FAB8 */

/* localdecomp:start func_0012FB68 */
/* libpad: pad RPC command 10 for a port/slot, then follow-up when it answers 1; 2.9-ee-991111 */

extern void sce_pad_set_req_state_0012FB68(s32, s32, s32);
extern struct PadRpcBuffer pad_rpc_buffer_0012FB68;

/* Sends pad RPC command 10 with a button mask for a port and slot, probably choosing which
   buttons report pressure. When the reply is 1 the request state is set to 2 (busy). Returns the
   reply, or 0 if the call fails. */
s32 sce_pad_set_button_mask(s32 port, s32 slot, s32 button_mask) {
    pad_rpc_buffer_0012FB68.command = 10;
    pad_rpc_buffer_0012FB68.port = port;
    pad_rpc_buffer_0012FB68.slot = slot;
    pad_rpc_buffer_0012FB68.data = button_mask;
    if (sif_call_rpc(pad_rpc_clients, 1, 0, &pad_rpc_buffer_0012FB68, 0x80, &pad_rpc_buffer_0012FB68, 0x80, 0, 0) < 0) {
        return 0;
    }
    if (pad_rpc_buffer_0012FB68.result == 1) {
        sce_pad_set_req_state_0012FB68(port, slot, 2);
    }
    return pad_rpc_buffer_0012FB68.result;
}
/* localdecomp:end func_0012FB68 */

/* localdecomp:start func_0012FC18 */
/* libpad: nonzero when the slot is open and `sce_pad_get_button_mask` reports 0x3FFFF; 2.9-ee-991111 */
s32 sce_pad_has_full_button_mask(s32 port, s32 slot)
{
    if (pad_port_slots_12FAB8[port][slot].open == 0) {
        return 0;
    }
    return sce_pad_get_button_mask(port, slot) == 0x3FFFF;
}
/* localdecomp:end func_0012FC18 */
