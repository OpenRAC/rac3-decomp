#include "common.h"
#include "cpu.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start sif_exit_commands */
extern s32 func_00126DD0(s32);
extern s32 func_00125F90(s32, s32);
extern s32 mp_sif_dma_handler_id[];
extern s32 mp_sif_commands_ready[];
/* sif_exit_commands: Mask DMA channel 5, remove the receive handler and allow command
 * initialization to run again. */
void sif_exit_commands(void) {
    func_00126DD0(5);
    func_00125F90(5, mp_sif_dma_handler_id[0]);
    mp_sif_commands_ready[0] = 0;
}
/* localdecomp:end sif_exit_commands */

/* localdecomp:start sif_register_handler */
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
extern SifCommandState_1218B8 mp_sif_command_state;
typedef struct { s32 callback; s32 argument; void *globalPointer; } HandlerEntry_00121B70;
/* sif_register_handler: Install callback and argument for command with the current global
 * pointer. The high bit selects the system table. */
void sif_register_handler(s32 command, s32 callback, s32 argument) {
    if (command < 0) {
        u32 index = command & 0x7FFFFFFF;
        HandlerEntry_00121B70 *handlers = mp_sif_command_state.systemHandlers;
        handlers[index].callback = callback;
        handlers[index].argument = argument;
        ((HandlerEntry_00121B70 *)mp_sif_command_state.systemHandlers)[index].globalPointer = CpuGetGp();
    } else {
        HandlerEntry_00121B70 *handlers = (HandlerEntry_00121B70 *)mp_sif_command_state.userHandlers;
        handlers[command].callback = callback;
        handlers[command].argument = argument;
        ((HandlerEntry_00121B70 *)mp_sif_command_state.userHandlers)[command].globalPointer = CpuGetGp();
    }
}
/* localdecomp:end sif_register_handler */

/* localdecomp:start sif_remove_handler */
typedef struct { s32 callback; s32 argument; s32 globalPointer; } HandlerEntry_121BE8;
extern HandlerEntry_121BE8 *mp_sif_system_table[];
extern HandlerEntry_121BE8 *mp_sif_user_table[];
/* sif_remove_handler: Clear the callback for command in the system or user table, leaving the
 * saved context intact. */
void sif_remove_handler(s32 command) {
    if (command < 0) {
        mp_sif_system_table[0][command & 0x7FFFFFFF].callback = 0;
    } else {
        mp_sif_user_table[0][command].callback = 0;
    }
}
/* localdecomp:end sif_remove_handler */
