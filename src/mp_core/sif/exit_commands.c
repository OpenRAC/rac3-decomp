#include "common.h"
#include "cpu.h"
#include "structs/globals_gameplay.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start sif_exit_commands */
extern s32 func_00126DD0(s32);
extern s32 func_00125F90(s32, s32);
extern s32 mp_sif_dma_handler_id[];
extern s32 mp_sif_commands_ready[];
/* Mask DMA channel 5, remove the receive handler and allow command initialization to run again. */
void sif_exit_commands(void) {
    func_00126DD0(5);
    func_00125F90(5, mp_sif_dma_handler_id[0]);
    mp_sif_commands_ready[0] = 0;
}
/* localdecomp:end sif_exit_commands */

/* localdecomp:start sif_register_handler */
extern struct MpSifCommandState mp_sif_command_state;
typedef struct {
    /* 0x00 */ s32 callback;
    /* 0x04 */ s32 argument;
    /* 0x08 */ void *globalPointer;
} SifCommandHandler;
/*
 * Install callback and argument for command with the current global pointer. The high bit selects
 * the system table.
 */
void sif_register_handler(s32 command, s32 callback, s32 argument) {
    if (command < 0) {
        u32 index = command & 0x7FFFFFFF;
        SifCommandHandler *handlers = mp_sif_command_state.system_handlers;
        handlers[index].callback = callback;
        handlers[index].argument = argument;
        ((SifCommandHandler *)mp_sif_command_state.system_handlers)[index].globalPointer = CpuGetGp();
    } else {
        SifCommandHandler *handlers = (SifCommandHandler *)mp_sif_command_state.user_handlers;
        handlers[command].callback = callback;
        handlers[command].argument = argument;
        ((SifCommandHandler *)mp_sif_command_state.user_handlers)[command].globalPointer = CpuGetGp();
    }
}
/* localdecomp:end sif_register_handler */

/* localdecomp:start sif_remove_handler */
typedef struct {
    /* 0x00 */ s32 callback;
    /* 0x04 */ s32 argument;
    /* 0x08 */ s32 globalPointer;
} HandlerEntry;
extern HandlerEntry *mp_sif_system_table[];
extern HandlerEntry *mp_sif_user_table[];
/* Clear the callback for command in the system or user table, leaving the saved context intact. */
void sif_remove_handler(s32 command) {
    if (command < 0) {
        mp_sif_system_table[0][command & 0x7FFFFFFF].callback = 0;
    } else {
        mp_sif_user_table[0][command].callback = 0;
    }
}
/* localdecomp:end sif_remove_handler */
