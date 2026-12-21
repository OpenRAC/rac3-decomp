#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start sif_set_register_command */
typedef struct { u8 pad[0x10]; s32 index; s32 value; } RegisterCommand_121860;
typedef struct { u8 pad[0x1C]; s32 *registers; } RegisterState_121860;
/* sif_set_register_command: Apply the register index and value from a system command packet
 * to the software register table in state. */
void sif_set_register_command(RegisterCommand_121860 *packet, RegisterState_121860 *state) {
    state->registers[packet->index] = packet->value;
}
/* localdecomp:end sif_set_register_command */

/* localdecomp:start sif_set_destination_command */
typedef struct { u8 pad[0x10]; s32 address; } AddressCommand_121880;
typedef struct { u8 pad[0x8]; s32 destination; } CommandState_121880;
/* sif_set_destination_command: Save the replacement IOP command destination from packet in
 * the SIF state. */
void sif_set_destination_command(AddressCommand_121880 *packet, CommandState_121880 *state) {
    state->destination = packet->address;
}
/* localdecomp:end sif_set_destination_command */

/* localdecomp:start sif_read_soft_register */
extern s32 mp_sif_soft_registers[];
/* sif_read_soft_register: Return the local SIF software register at index. RPC initialization
 * waits on register zero. */
s32 sif_read_soft_register(s32 index) {
    return mp_sif_soft_registers[index];
}
/* localdecomp:end sif_read_soft_register */

extern s32 mp_sif_soft_registers[];

/* localdecomp:start sif_write_soft_register */
/* sif_write_soft_register: Store value in software register index and return the stored
 * value. */
s32 sif_write_soft_register(s32 index, s32 value) {
    mp_sif_soft_registers[index] = value;
    return value;
}
/* localdecomp:end sif_write_soft_register */

LINKER_REMNANT("asm/mp_core/remnants", func_00128D58);

/* localdecomp:start sif_init_commands */
typedef struct {
    void *receiveBuffer;
    void *workBuffer;
    s32 destination;
    void *systemHandlers;
    s32 systemCount;
    s32 userHandlers;
    s32 userCount;
    s32 *registers;
} SifCommandState_1218B8;
typedef struct {
    void (*callback)(void *, void *);
    void *argument;
    s32 pad;
} CommandHandler_1218B8;
typedef struct {
    u8 pad0[0xC];
    s32 options;
    void *address;
} AddressPacket_1218B8;
extern s32 mp_sif_commands_ready[];
extern s32 mp_sif_soft_registers[];
extern s32 mp_sif_dma_handler_id[];
extern u8 mp_sif_command_buffer[];
extern u8 mp_sif_command_scratch[];
extern SifCommandState_1218B8 mp_sif_command_state;
extern CommandHandler_1218B8 mp_sif_system_handlers[];
extern AddressPacket_1218B8 mp_sif_address_packet;
extern s32 func_0012CD60(void);
extern s32 func_0012CDB0(void);
extern void func_001264E0(s32);
extern void func_00126640(void);
extern s32 func_00125F70(s32, void *, s32);
extern s32 func_00126E38(s32);
extern u32 func_00126670();
extern s32 func_00126660(s32, s32);
extern s32 sif_send_command(s32, s32, s32, s32, s32, s32);
extern void sif_set_destination_command();
extern void sif_set_register_command();
extern void func_00129298();

/* sif_init_commands: Initialize SIF command reception once. Install system handlers, arm DMA
 * channel 5 and exchange receive buffer addresses with the IOP. */
void sif_init_commands(void)
{
    s32 index;
    s32 destination;

    func_0012CD60();
    if (mp_sif_commands_ready[0] != 0) {
        func_0012CDB0();
        return;
    }
    mp_sif_commands_ready[0] = 1;
    mp_sif_command_state.receiveBuffer = (void *)((u32)mp_sif_command_buffer | 0x20000000);
    mp_sif_command_state.workBuffer = (void *)((u32)mp_sif_command_scratch | 0x20000000);
    mp_sif_command_state.destination = 0;
    mp_sif_command_state.systemHandlers = mp_sif_system_handlers;
    mp_sif_command_state.systemCount = 0x20;
    mp_sif_command_state.userHandlers = 0;
    mp_sif_command_state.userCount = 0;
    mp_sif_command_state.registers = mp_sif_soft_registers;
    for (index = 0; index < 0x20; index++) {
        mp_sif_system_handlers[index].callback = 0;
        mp_sif_system_handlers[index].argument = 0;
    }
    for (index = 0; index < 0x20; index++) {
        mp_sif_soft_registers[index] = 0;
    }
    mp_sif_system_handlers[0].callback = sif_set_destination_command;
    mp_sif_system_handlers[1].callback = sif_set_register_command;
    mp_sif_system_handlers[0].argument = &mp_sif_command_state;
    mp_sif_system_handlers[1].argument = &mp_sif_command_state;
    func_0012CDB0();
    func_001264E0(0);
    if (*(volatile u32 *)0x1000E010 & 0x20) {
        *(volatile u32 *)0x1000E010 = 0x20;
    }
    if (!(*(volatile u32 *)0x1000C000 & 0x100)) {
        func_00126640();
    }
    mp_sif_dma_handler_id[0] = func_00125F70(5, func_00129298, 0);
    func_00126E38(5);
    destination = func_00126670(0x80000000);
    mp_sif_command_state.destination = destination;
    if (destination != 0) {
        mp_sif_address_packet.address = mp_sif_command_buffer;
        sif_send_command(0x80000000, (s32)&mp_sif_address_packet, 0x14, 0, 0, 0);
        return;
    }
    /* Wait for the IOP to publish its receive address before sending the first handshake. */
    while (!(func_00126670(4) & 0x20000)) {
    }
    destination = func_00126670(2);
    mp_sif_command_state.destination = destination;
    func_00126660(0x80000000, destination);
    func_00126660(0x80000001, (s32)&mp_sif_command_state);
    mp_sif_address_packet.address = mp_sif_command_buffer;
    mp_sif_address_packet.options = 0;
    sif_send_command(0x80000002, (s32)&mp_sif_address_packet, 0x14, 0, 0, 0);
}
/* localdecomp:end sif_init_commands */
