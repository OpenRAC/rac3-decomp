#include "common.h"
#include "cpu.h"
#include "structs/mp_input_pad.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 func_0012CD60(void);
extern s32 func_0012CD60();
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 sce_sif_call_rpc();
int func_0012CD60(void);
extern void func_00126B28(void *, void *);
extern void sif_register_handler();
extern int func_0012CD60();
/* --- end of declarations from other files --- */

/* localdecomp:start pad_init */
extern s32 sce_sif_bind_rpc(void *, s32, s32);
typedef struct {
    u8 pad[0x24];
    s32 server;
} PadBindClient_12B1A8;
extern int func_00128BF0();
typedef struct {
    u8 pad[0x24];
    s32 server;
} PadClient_12EC90;

extern s32 mp_pad_active;
extern s32 mp_pad_diagnostics;
extern PadClient_12EC90 mp_pad_clients_0013C268[];
extern char mp_pad_version_message[];
extern char mp_pad_version_format[];
extern s32 pad_get_version(void);
extern s32 pad_init_slots(s32);

/* pad_init: Bind both controller RPC services and pass mode to slot setup. Return zero for a
 * server outside major version four or the setup result. */
s32 pad_init(s32 mode) {
    s32 delay;
    s32 version;

    mp_pad_active = 1;
    while (1) {
        sce_sif_bind_rpc((PadBindClient_12B1A8 *)&mp_pad_clients_0013C268[0], 0x80000100, 0);
        if (mp_pad_clients_0013C268[0].server != 0) {
            break;
        }
        delay = 0x10000;
        do {
            delay--;
        } while (delay != -1);
    }
    while (1) {
        sce_sif_bind_rpc((PadBindClient_12B1A8 *)&mp_pad_clients_0013C268[1], 0x80000101, 0);
        if (mp_pad_clients_0013C268[1].server != 0) {
            break;
        }
        delay = 0x10000;
        do {
            delay--;
        } while (delay != -1);
    }
    version = pad_get_version();
    if ((version >> 8) != 4) {
        if (mp_pad_diagnostics != 0) {
            func_00128BF0(mp_pad_version_message);
            func_00128BF0(mp_pad_version_format, 4, 0, version >> 8, version & 0xFF);
        }
        return 0;
    }
    return pad_init_slots(mode);
}
/* localdecomp:end pad_init */

/* localdecomp:start pad_dispatch_event */
typedef struct PadEvent_0012EDD0 {
    u8 pad0[0xC];
    s32 event;
} PadEvent_0012EDD0;
extern s32 mp_pad_callback;
extern void *mp_pad_callback_gp;

/* pad_dispatch_event: Call the registered controller callback with the event word from
 * packet. Restore its saved global pointer for the call and reenable interrupts on exit. */
void pad_dispatch_event(PadEvent_0012EDD0 *packet) {
    void (*callback)(s32) = (void (*)(s32))mp_pad_callback;

    if (callback != 0) {
        void *savedGp = CpuLoadGp(&mp_pad_callback_gp);
        callback(packet->event);
        CpuSetGp(savedGp);
    }
    CpuSync();
    CpuEnableInt();
}
/* localdecomp:end pad_dispatch_event */

/* localdecomp:start pad_init_slots */
typedef struct { u8 pad[0x10]; s32 open, slotState, slotFlags; } PadSlot_0013C3F0;
extern PadSlot_0013C3F0 mp_pad_slots_0013C3F0[2][4];
typedef struct { s32 command, port, slot, result; void *start; s32 mode; s32 pad[26]; } PadInitRequest_0013C3F0;
extern s32 mp_pad_request_0013C3F0[];
extern u8 mp_pad_clients_0013C3F0[];
extern s32 mp_pad_start_mode;
extern s32 mp_pad_callback;
/* pad_init_slots: Clear four slots on each port, start the controller server and install the
 * SIF event handler. The stored mode overrides the unused argument. Return the server result
 * or zero on RPC failure. */
s32 pad_init_slots(s32 unusedMode) {
    extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
    extern s32 func_0012CD60(void);
    extern void func_0012CDB0_0013C3F0(void);
    extern void sif_register_handler();
    extern void pad_dispatch_event();
    s32 slot, restoreInterrupts;
    for (slot = 0; slot < 4; slot++) {
        mp_pad_slots_0013C3F0[0][slot].open = 0;
        mp_pad_slots_0013C3F0[0][slot].slotFlags = 0;
        mp_pad_slots_0013C3F0[0][slot].slotState = 0;
        mp_pad_slots_0013C3F0[1][slot].open = 0;
        mp_pad_slots_0013C3F0[1][slot].slotFlags = 0;
        mp_pad_slots_0013C3F0[1][slot].slotState = 0;
    }
    ((PadInitRequest_0013C3F0 *)mp_pad_request_0013C3F0)->start = 0;
    ((PadInitRequest_0013C3F0 *)mp_pad_request_0013C3F0)->command = 16;
    ((PadInitRequest_0013C3F0 *)mp_pad_request_0013C3F0)->mode = mp_pad_start_mode;
    if (sce_sif_call_rpc(mp_pad_clients_0013C3F0, 1, 0, (void *)mp_pad_request_0013C3F0, 128, (void *)mp_pad_request_0013C3F0, 128, 0, 0) < 0) return 0;
    mp_pad_callback = 0;
    restoreInterrupts = func_0012CD60();
    sif_register_handler(0x80000019, pad_dispatch_event, 0);
    if (restoreInterrupts == 1) func_0012CDB0_0013C3F0();
    return ((PadInitRequest_0013C3F0 *)mp_pad_request_0013C3F0)->result;
}
/* localdecomp:end pad_init_slots */

/* localdecomp:start pad_end */
extern s32 sce_sif_call_rpc();
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 mp_pad_request_0013C4E8[];
extern u8 mp_pad_clients_0013C4E8[];
extern s32 mp_pad_active;
extern s32 pad_set_callback(s32);
extern void sif_remove_handler(u32);
/* pad_end: Disable callbacks, send the controller shutdown command and remove the SIF
 * handler. Return the server result or zero on RPC failure. */
s32 pad_end(void) {
    s32 result;
    pad_set_callback(0);
    mp_pad_request_0013C4E8[0] = 0xF;
    if (sce_sif_call_rpc(mp_pad_clients_0013C4E8, 1, 0, mp_pad_request_0013C4E8, 0x80, mp_pad_request_0013C4E8, 0x80, 0, 0) < 0) {
        return 0;
    }
    sif_remove_handler(0x80000019);
    result = mp_pad_request_0013C4E8[3];
    if (result == 1) {
        mp_pad_active = 0;
    }
    return result;
}
/* localdecomp:end pad_end */

/* localdecomp:start func_0013C578 */
typedef struct {
    u32 source;
    u32 destination;
    s32 size;
    s32 attributes;
} PadTransfer_121C38;
extern s32 func_00126620(PadTransfer_121C38 *, s32);
extern int func_00128BF0();
typedef struct { u32 area; s32 *output; u8 *iopBuffer; s32 transferId; u8 pad10[0xC]; } PadSlot_12EFA0;
typedef struct { PadSlot_12EFA0 slots[4]; } PadPort_12EFA0;
typedef struct { u32 source; u32 destination; s32 size; s32 attributes; } PadTransfer_12EFA0;
extern PadPort_12EFA0 mp_pad_slots_0013C578[];
extern s32 mp_pad_diagnostics;
extern char mp_pad_transfer_message[];

/* pad_send_actuators: Send the actuator packet for port and slot by DMA. Return one when
 * submitted or zero if the last send is busy or this one fails. */
s32 func_0013C578(s32 port, s32 slot) {
    extern s32 func_00126600(s32);
    extern void func_00126B28(void *, void *);
    extern s32 func_00126620();
    PadTransfer_12EFA0 transfers[16];
    s32 *output;
    s32 sequence;
    s32 transferId;
    u8 *destination;
    output = mp_pad_slots_0013C578[port].slots[slot].output;
    if (mp_pad_slots_0013C578[port].slots[slot].transferId != 0) {
        if (func_00126600(mp_pad_slots_0013C578[port].slots[slot].transferId) >= 0) {
            if (mp_pad_diagnostics != 0) {
                func_00128BF0(mp_pad_transfer_message);
            }
            return 0;
        }
    }
    sequence = *output + 1;
    destination = mp_pad_slots_0013C578[port].slots[slot].iopBuffer;
    *output = sequence;
    /* The sequence number alternates between two 32 byte packets on the IOP. */
    destination += (sequence & 1) << 5;
    func_00126B28(output, (u8 *)output + 0x1F);
    transfers[0].destination = (u32)destination;
    transfers[0].source = (u32)output;
    transfers[0].size = 0x20;
    transfers[0].attributes = 0;
    transferId = func_00126620(transfers, 1);
    if (transferId == 0) {
        if (mp_pad_diagnostics != 0) {
            func_00128BF0(mp_pad_transfer_message);
        }
        return 0;
    }
    mp_pad_slots_0013C578[port].slots[slot].transferId = transferId;
    return 1;
}
/* localdecomp:end func_0013C578 */

/* localdecomp:start pad_port_open */
extern s32 func_0011D534();
typedef struct {
    u8 pad0[0x58];
    s32 frame;
    u8 pad5C[4];
    s32 length;
    u8 pad64[3];
    u8 initialStatus;
    u8 pad68[8];
    u8 state;
    u8 requestState;
    u8 pad72[0xE];
} PadFrame_12F0B8;
typedef struct {
    PadFrame_12F0B8 *area;             /* 0x00 the pad area (64-byte aligned, two PadFrame_12F0B8) */
    void *output;                   /* 0x04 this slot's entry in D_001CC900 */
    void *iopBuffer;                   /* 0x08 the IOP's buffer, from the RPC reply */
    s32 transferId;
    s32 open;                    /* 0x10 open */
    u8 pad14[8];
} PadSlot_12F0B8;
typedef struct { PadSlot_12F0B8 slots[4]; } PadPort_12F0B8;
extern PadPort_12F0B8 mp_pad_slots[];
extern u8 mp_pad_clients[];
extern s32 mp_pad_output_packets[][4][8];
extern s32 mp_pad_request[];
extern s32 mp_pad_diagnostics;
extern char mp_pad_alignment_message[];
extern char mp_pad_already_open_message[];
/* libpad's port open, like ps2sdk's padPortOpen; the RPC reply's buffer is read as a pointer
   (*(void **)&request[5]), and the slot's fields are pointers: their alias sets order the tail's stores. */
/* pad_port_open: Open port and slot with a 64 byte aligned area for two input frames. Save
 * the IOP output address. Return the server result or zero for invalid setup or transport
 * failure. */
s32 pad_port_open(s32 port, s32 slot, PadFrame_12F0B8 *area) {
    s32 index;
    PadFrame_12F0B8 *frame;
    s32 *request;
    s32 *output;
    if ((u32)area & 0x3F) {
        if (mp_pad_diagnostics != 0) {
            func_00128BF0(mp_pad_alignment_message, area);
        }
        return 0;
    }
    if (mp_pad_slots[port].slots[slot].open == 1) {
        if (mp_pad_diagnostics != 0) {
            func_00128BF0(mp_pad_already_open_message, port, slot);
        }
        return 0;
    }
    frame = area;
    for (index = 0; index < 2; index++) {
        frame->frame = 0;
        /* Start in state five with a busy request until the first update arrives. */
        frame->state = 5;
        frame->requestState = 2;
        frame->initialStatus = 0;
        func_0011D534(frame, 0xFF, 0x20);
        frame->length = 0;
        frame++;
    }
    request = mp_pad_request;
    request[0] = 1;
    request[1] = port;
    request[2] = slot;
    request[4] = (s32)area;
    if (sce_sif_call_rpc(mp_pad_clients, 1, 0, request, 0x80, request, 0x80, 0, 0) < 0) {
        return 0;
    }
    output = mp_pad_output_packets[port][slot];
    mp_pad_slots[port].slots[slot].open = 1;
    mp_pad_slots[port].slots[slot].area = area;
    mp_pad_slots[port].slots[slot].iopBuffer = *(void **)&request[5];
    mp_pad_slots[port].slots[slot].output = output;
    *output = 0;
    mp_pad_slots[port].slots[slot].transferId = 0;
    return request[3];
}
/* localdecomp:end pad_port_open */

typedef struct {
    u8 pad0[0x10];
    s32 open;
    u8 pad14[0x1C - 0x14];
} PadSlot_13C878;

extern PadSlot_13C878 mp_pad_slots_0013C878[2][4];
extern s32 mp_pad_request[];
extern u8 mp_pad_clients[];
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);

/* localdecomp:start pad_port_close */
/* pad_port_close: Close port and slot with command 14 and clear the local open flag after the
 * reply. Return the server result or zero for a closed slot or failed RPC. */
s32 pad_port_close(s32 port, s32 slot) {


    if (mp_pad_slots_0013C878[port][slot].open == 0)
        return 0;
    mp_pad_request[0] = 0xE;
    mp_pad_request[1] = port;
    mp_pad_request[2] = slot;
    mp_pad_request[4] = 1;
    if (sce_sif_call_rpc(mp_pad_clients, 1, 0, mp_pad_request, 0x80, mp_pad_request, 0x80, 0, 0) < 0)
        return 0;
    mp_pad_slots_0013C878[port][slot].open = 0;
    return mp_pad_request[3];
}
/* localdecomp:end pad_port_close */

/* localdecomp:start pad_latest_frame */

typedef struct {
    PadFrame_12F2A0 *area;
    u8 pad4[0x1C - 4];
} PadSlot_12F2A0;

extern PadSlot_12F2A0 mp_pad_slots_0013C930[2][4];
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern void cache_range_align(void *, void *);

/* pad_latest_frame: Refresh both input frames for port and slot while interrupts are masked.
 * Return the frame with the larger counter and optionally copy it into snapshot. */
PadFrame_12F2A0 *pad_latest_frame(s32 port, s32 slot, PadFrame_12F2A0 *snapshot)
{
    s32 restoreInterrupts;
    PadFrame_12F2A0 *frames;
    s32 newest;

    restoreInterrupts = func_0012CD60();
    frames = mp_pad_slots_0013C930[port][slot].area;
    cache_range_align(frames, (u8 *)frames + 0xFF);
    newest = frames[0].frame < frames[1].frame;
    if (snapshot != 0) {
        *snapshot = frames[newest];
    }
    if (restoreInterrupts == 1) {
        func_0012CDB0();
    }
    return &frames[newest];
}
/* localdecomp:end pad_latest_frame */

/* localdecomp:start pad_read */
typedef struct {
    u8 pad0[0x10];
    s32 open;
    u8 pad14[0x1C - 0x14];
} PadSlot_12F3F8;
extern PadSlot_12F3F8 mp_pad_slots_0013CA88[2][4];
extern void func_0011D380(void *, void *, s32);
/* pad_read: Copy the latest controller report for port and slot into destination. Return the
 * byte count or zero if the slot is closed. */
s32 pad_read(s32 port, s32 slot, void *destination) {
    PadFrame_12F2A0 snapshot;
    if (mp_pad_slots_0013CA88[port][slot].open == 0) {
        return 0;
    }
    pad_latest_frame(port, slot, &snapshot);
    /* Word 0x18 is the length of the report at the start of the frame. */
    func_0011D380(destination, &snapshot, ((s32 *)&snapshot)[0x18]);
    return ((s32 *)&snapshot)[0x18];
}
/* localdecomp:end pad_read */

/* localdecomp:start pad_get_state */
extern PadSlot_12F470 mp_pad_slots_0013CB00[2][4];

/* pad_get_state: Return the controller state for port and slot or 0x63 if closed. Report a
 * stable pad as busy while a configuration request is pending. */
s32 pad_get_state(s32 port, s32 slot)
{
    PadFrame_12F2A0 snapshot;

    if (mp_pad_slots_0013CB00[port][slot].open == 0) {
        return 0x63;
    }
    pad_latest_frame(port, slot, &snapshot);
    /* Offsets 0x70 and 0x71 hold the controller state and request state respectively. */
    if (snapshot.status[0x14] == 6) {
        if (snapshot.status[0x15] == 2) {
            return 5;
        }
    }
    return snapshot.status[0x14];
}
/* localdecomp:end pad_get_state */

LINKER_REMNANT("asm/mp_core/remnants", func_0013CB78);

/* localdecomp:start pad_set_request_state */
typedef struct {
    u8 pad0[0x10];
    s32 open;
    u8 pad14[0x1C - 0x14];
} PadSlot_12F4F0;

extern PadSlot_12F4F0 mp_pad_slots_0013CB80[2][4];
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern PadFrame_12F2A0 *pad_latest_frame(s32, s32, PadFrame_12F2A0 *);
extern void func_00126B28(void *, void *);

/* pad_set_request_state: Set the request state in the latest frame for port and slot and
 * flush it with interrupts masked. Return one on success or zero for a closed slot. */
s32 pad_set_request_state(s32 port, s32 slot, s32 state)
{
    s32 restoreInterrupts;
    u8 *frame;

    if (mp_pad_slots_0013CB80[port][slot].open == 0) {
        return 0;
    }
    restoreInterrupts = func_0012CD60();
    frame = (u8 *)pad_latest_frame(port, slot, 0);
    frame[0x71] = state;
    func_00126B28(frame, frame + 0x7F);
    if (restoreInterrupts == 1) {
        func_0012CDB0();
    }
    return 1;
}
/* localdecomp:end pad_set_request_state */

/* localdecomp:start pad_get_request_state */
extern PadSlot_12F470 mp_pad_slots_0013CC38[2][4];
extern PadFrame_12F2A0 *pad_latest_frame(s32, s32, PadFrame_12F2A0 *);
/* pad_get_request_state: Return the request state at byte 0x71 of the latest frame for port
 * and slot. Two means busy. A closed slot returns zero. */
s32 pad_get_request_state(s32 port, s32 slot) {
    if (mp_pad_slots_0013CC38[port][slot].open == 0) {
        return 0;
    }
    return ((u8 *)pad_latest_frame(port, slot, 0))[0x71];
}
/* localdecomp:end pad_get_request_state */

/* The call at 0028ECAC targets 0013CC98, the counterpart of boot 0012F608. */
LINKER_REMNANT("asm/mp_core/remnants", func_0013CC90);

/* localdecomp:start pad_info_actuator */
typedef struct {
    u8 pad[0x30];
    u8 actuators[8][4];
    u8 pad50[0x14];
    u8 configStage;
    u8 pad65[5];
    u8 actuatorCount;
    u8 pad6B[7];
    u8 valid;
    u8 pad73[0xD];
} PadActuatorInfo_13CC98;

typedef struct {
    u8 pad[0x10];
    s32 open;
    u8 pad2[0x8];
} PadSlot_13CC98;

extern PadSlot_13CC98 mp_pad_slots_0013CC90[][4];
extern PadFrame_12F2A0 *pad_latest_frame(s32, s32, PadFrame_12F2A0 *);

/* pad_info_actuator: Read actuator information for port and slot. Index -1 returns the count.
 * Selectors one through four return a byte of the chosen record. Return zero if unavailable. */
s32 pad_info_actuator(s32 port, s32 slot, s32 actuator, s32 selector) {
    PadActuatorInfo_13CC98 snapshot;

    if (mp_pad_slots_0013CC90[port][slot].open == 0) {
        return 0;
    }
    pad_latest_frame(port, slot, &snapshot);
    if (snapshot.valid != 1) {
        return 0;
    }
    if (snapshot.configStage < 2) {
        return 0;
    }
    if (actuator >= snapshot.actuatorCount) {
        return 0;
    }
    if (actuator == -1) {
        return snapshot.actuatorCount;
    }
    switch (selector) {
    case 1:
        return snapshot.actuators[actuator][0];
    case 2:
        return snapshot.actuators[actuator][1];
    case 3:
        return snapshot.actuators[actuator][2];
    case 4:
        return snapshot.actuators[actuator][3];
    }
    return 0;
}
/* localdecomp:end pad_info_actuator */
/* The calls target 0013CDB8, the counterpart of boot 0012F728. */
LINKER_REMNANT("asm/mp_core/remnants", func_0013CDB0);

/* localdecomp:start pad_info_mode */
typedef struct {
    u8 pad[0x10];
    s32 open;
    u8 pad2[0x8];
} PadSlot_13CDB8;

typedef struct {
    u8 pad[0x50];
    u16 modes[0xA];
    u8 configStage;
    u8 modeId;
    u8 pad66[2];
    u8 modeCount;
    u8 modeIndex;
    u8 pad6A[7];
    u8 requestState;
    u8 valid;
    u8 pad73[0xD];
} PadModeInfo_13CDB8;

/* pad_info_mode: Query the current mode of port and slot. Selectors one to three return the
 * ID, extended ID or current index. Four returns a mode by index or the count for -1. Return
 * zero if unavailable. */
s32 pad_info_mode(s32 port, s32 slot, s32 selector, s32 index) {
    PadModeInfo_13CDB8 snapshot;
    u8 modeId;

    if (mp_pad_slots_0013CC90[port][slot].open == 0) {
        return 0;
    }
    pad_latest_frame(port, slot, &snapshot);
    if (snapshot.valid != 1) {
        return 0;
    }
    if (snapshot.requestState == 2) {
        return 0;
    }
    switch (selector) {
    case 1:
        modeId = snapshot.modeId;
        /* A configuration reply does not identify a playable mode. */
        if (modeId == 0xF3) {
            return 0;
        }
        return modeId >> 4;
    case 2:
        if (snapshot.configStage == 1) {
            return 0;
        }
        return snapshot.modes[snapshot.modeIndex];
    case 3:
        if (snapshot.configStage == 1) {
            return 0;
        }
        return snapshot.modeIndex;
    case 4:
        if (snapshot.configStage == 1) {
            return 0;
        }
        if (index == -1) {
            return snapshot.modeCount;
        }
        if (index < snapshot.modeCount) {
            return snapshot.modes[index];
        }
        return 0;
    }
    return 0;
}
/* localdecomp:end pad_info_mode */

/* localdecomp:start pad_set_main_mode */
extern s32 sce_sif_call_rpc();
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
typedef struct {
    int command;
    int port;
    int slot;
    int mode;
    int lock;
    int result;
    u8 pad18[0x80 - 0x18];
} PadModeRequest_12F860;
extern PadModeRequest_12F860 mp_pad_request_0013CEF0;
extern u8 mp_pad_clients[];
extern void pad_set_request_state_0013CEF0(int port, int slot, int n);

/* pad_set_main_mode: Send the mode and lock setting for port and slot. Return the server
 * status or zero on RPC failure. An accepted change marks the request busy. */
int pad_set_main_mode(int port, int slot, int mode, int lock)
{
    PadModeRequest_12F860 *request;
    int result;

    request = &mp_pad_request_0013CEF0;
    request->mode = mode;
    request->lock = lock;
    mp_pad_request_0013CEF0.command = 6;
    request->port = port;
    request->slot = slot;
    if (sce_sif_call_rpc(mp_pad_clients, 1, 0, request, 0x80, request, 0x80, 0, 0) < 0) {
        return 0;
    }
    result = request->result;
    if (result == 1) {
        pad_set_request_state_0013CEF0(port, slot, 2);
        result = request->result;
    }
    return result;
}
/* localdecomp:end pad_set_main_mode */

/* localdecomp:start pad_set_act_direct */
/* libpad: send direct actuator values (scePadSetActDirect-style); 2.9-ee-991111 */
typedef struct { u8 pad0[4]; s32 command; s32 length; u8 strengths[6]; } PadOutput_12F918;
typedef struct { u8 pad0[4]; PadOutput_12F918 *output; u8 pad8[0x1C - 8]; } PadSlot_12F918;

extern void pad_latest_frame_0013CFA8(s32, s32, u8 *);
extern s32 func_0013C578(s32, s32);
extern PadSlot_12F918 mp_pad_slots_0013CFA8[][4];

/* pad_set_act_direct: Copy six direct actuator values from strengths into the output packet
 * for port and slot. Return one if the frame was valid and DMA started, otherwise zero. */
s32 pad_set_act_direct(s32 port, s32 slot, u8 *strengths) {
    u8 frame[0x80];
    PadOutput_12F918 *output;
    s32 index;

    pad_latest_frame_0013CFA8(port, slot, frame);
    if (frame[0x72] != 1) {
        return 0;
    }
    output = mp_pad_slots_0013CFA8[port][slot].output;
    for (index = 0; index < 6; index++) {
        output->strengths[index] = strengths[index];
    }
    output->command = 1;
    output->length = 6;
    if (func_0013C578(port, slot) != 1) {
        return 0;
    }
    return 1;
}
/* localdecomp:end pad_set_act_direct */

/* localdecomp:start pad_set_act_align */
typedef struct {
    s32 command;
    s32 port;
    s32 slot;
    u8 alignment[8];
    s32 result;
    u8 pad18[0x80 - 0x18];
} PadAlignmentRequest_12F9E0;

extern PadAlignmentRequest_12F9E0 mp_pad_request_0013D070;
extern u8 mp_pad_clients[];
extern s32 sce_sif_call_rpc();
extern s32 pad_set_request_state_0013D070(s32, s32, s32);

/* pad_set_act_align: Set the six actuator assignments from alignment for port and slot. Mark
 * the request busy if accepted. Return the command result or zero on RPC failure. */
s32 pad_set_act_align(s32 port, s32 slot, u8 *alignment)
{
    s32 index;
    PadAlignmentRequest_12F9E0 *request = &mp_pad_request_0013D070;

    request->command = 8;
    request->port = port;
    request->slot = slot;
    for (index = 0; index < 6; index++) {
        request->alignment[index] = alignment[index];
    }
    if (sce_sif_call_rpc(mp_pad_clients, 1, 0, request, 0x80, request, 0x80, 0, 0) < 0) {
        return 0;
    }
    if (request->result == 1) {
        pad_set_request_state_0013D070(port, slot, 2);
    }
    return request->result;
}
/* localdecomp:end pad_set_act_align */

/* localdecomp:start pad_button_mask */

extern PadSlot_12FAB8 mp_pad_slots_0013D148[2][4];
extern PadFrame_12F2A0 *pad_latest_frame(s32, s32, PadFrame_12F2A0 *);

/* pad_button_mask: Read the little endian button capability mask for port and slot. Return
 * zero until an open controller supplies a valid configuration. */
s32 pad_button_mask(s32 port, s32 slot)
{
    u8 frame[0x80];

    if (mp_pad_slots_0013D148[port][slot].open == 0) {
        return 0;
    }
    pad_latest_frame(port, slot, (PadFrame_12F2A0 *)frame);
    if (frame[0x72] != 1) {
        return 0;
    }
    if (frame[0x64] < 2) {
        return 0;
    }
    if (frame[0x66] < 2) {
        return 0;
    }
    /* The mask starts at the unaligned byte offset 0x79. */
    return (u64)frame[0x79] + ((u64)frame[0x7A] << 8) + ((u64)frame[0x7B] << 16) + ((u64)frame[0x7C] << 24);
}
/* localdecomp:end pad_button_mask */

/* localdecomp:start pad_set_button_mask */
/* libpad: pad RPC command 10 for a port/slot, then follow-up when it answers 1; 2.9-ee-991111 */
typedef struct { s32 command; s32 port; s32 slot; s32 mask; s32 result; } PadMaskRequest_12FB68;

extern s32 sce_sif_call_rpc();
extern void pad_set_request_state_0013D1F8(s32, s32, s32);
extern PadMaskRequest_12FB68 mp_pad_request_0013D1F8;
extern u8 mp_pad_clients[];

/* pad_set_button_mask: Send command ten with the button mask for port and slot. Mark an
 * accepted request busy. Return the server result or zero on transport failure. */
s32 pad_set_button_mask(s32 port, s32 slot, s32 mask) {
    mp_pad_request_0013D1F8.command = 10;
    mp_pad_request_0013D1F8.port = port;
    mp_pad_request_0013D1F8.slot = slot;
    mp_pad_request_0013D1F8.mask = mask;
    if (sce_sif_call_rpc(mp_pad_clients, 1, 0, &mp_pad_request_0013D1F8, 0x80, &mp_pad_request_0013D1F8, 0x80, 0, 0) < 0) {
        return 0;
    }
    if (mp_pad_request_0013D1F8.result == 1) {
        pad_set_request_state_0013D1F8(port, slot, 2);
    }
    return mp_pad_request_0013D1F8.result;
}
/* localdecomp:end pad_set_button_mask */

/* localdecomp:start pad_info_press_mode */
extern PadSlot_12FAB8 mp_pad_slots_0013D2A8[2][4];
/* libpad: nonzero when the slot is open and func_0013D148 reports 0x3FFFF; 2.9-ee-991111 */
/* pad_info_press_mode: Return one if port and slot are open and the pad reports the full 18
 * bit capability mask for pressure mode. Otherwise return zero. */
s32 pad_info_press_mode(s32 port, s32 slot)
{
    if (mp_pad_slots_0013D2A8[port][slot].open == 0) {
        return 0;
    }
    return pad_button_mask(port, slot) == 0x3FFFF;
}
/* localdecomp:end pad_info_press_mode */

/* localdecomp:start pad_enter_press_mode */
extern PadSlot_12FAB8 mp_pad_slots_0013D308[2][4];
/* pad_enter_press_mode: Request pressure reporting for all twelve pressure buttons on port
 * and slot. Return zero for a closed slot or the button mask command result. */
s32 pad_enter_press_mode(s32 port, s32 slot) {
    if (mp_pad_slots_0013D308[port][slot].open == 0) {
        return 0;
    }
    return pad_set_button_mask(port, slot, 0xFFF);
}
/* localdecomp:end pad_enter_press_mode */

LINKER_REMNANT("asm/mp_core/remnants", func_0013D360);

/* localdecomp:start pad_get_version */
extern s32 sce_sif_call_rpc();
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 mp_pad_request_0013D378[];
extern u8 mp_pad_clients_0013D378[];
/* pad_get_version: Request the controller module version with command 0x12. Return the packed
 * version or zero on RPC failure. */
s32 pad_get_version(void) {
    s32 status;
    mp_pad_request_0013D378[0] = 0x12;
    status = sce_sif_call_rpc(mp_pad_clients_0013D378, 1, 0, mp_pad_request_0013D378, 0x80, mp_pad_request_0013D378, 0x80, 0, 0);
    if (status < 0) {
        return 0;
    }
    return mp_pad_request_0013D378[3];
}
/* localdecomp:end pad_get_version */

/* localdecomp:start pad_set_callback */
extern u8 mp_pad_clients[];
typedef struct {
    s32 command;
    s32 enabled;
} PadEventRequest_12FD50;

extern s32 mp_pad_callback;
extern PadEventRequest_12FD50 mp_pad_request_0013D3E0;
extern void *mp_pad_callback_gp;
extern s32 sce_sif_call_rpc(void *, s32, s32, void *, s32, void *, s32, void *, void *);
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);

/* pad_set_callback: Set the controller event callback and save its global pointer. Zero
 * disables events. Return the previous callback address. */
s32 pad_set_callback(s32 callback) {
    s32 previous;
    s32 restoreInterrupts;
    PadEventRequest_12FD50 *request;

    previous = mp_pad_callback;
    if (callback == 0) {
        request = &mp_pad_request_0013D3E0;
        request->command = 0x18;
        mp_pad_callback = 0;
        request->enabled = 0;
        while (sce_sif_call_rpc(mp_pad_clients, 1, 0, request, 0x80, request, 0x80, 0, 0) < 0) {
        }
        return previous;
    }
    /* Only the first registration needs to enable server notifications. */
    if (previous == 0) {
        request = &mp_pad_request_0013D3E0;
        request->command = 0x18;
        request->enabled = 1;
        while (sce_sif_call_rpc(mp_pad_clients, 1, 0, request, 0x80, request, 0x80, 0, 0) < 0) {
        }
    }
    restoreInterrupts = func_0012CD60();
    mp_pad_callback_gp = CpuGp();
    mp_pad_callback = callback;
    if (restoreInterrupts == 1) {
        func_0012CDB0();
    }
    return previous;
}
/* localdecomp:end pad_set_callback */
