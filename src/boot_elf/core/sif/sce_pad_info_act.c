#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/sif/sce_pad_info_act.h"
#include "structs/kernel_semaphore_params.h"
#include "structs/globals_system.h"
#include "structs/mc_types.h"
#include "structs/sif_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 12A948.c's earlier functions (tools/port_from_us.py) */
GsGParam *sce_gs_get_gparam(void);
u64 gs_put_imr_syscall(u64 imr);
void mask_interrupt_boot(int n);
void remove_intc_handler_syscall(int n, int id);
void set_crt_mode_syscall(int inter, int omode, int ffmode);
short sceGszbufaddr(short psm, short w, short h);
extern void mask_interrupt_boot(int n);
extern void remove_intc_handler_syscall(int n, int id);

/* localdecomp:start func_0012F608 */
typedef struct {
    u8 pad[0x30];
    u8 actuator_info[8][4];
    u8 pad50[0x14];
    u8 model;
    u8 pad65[5];
    u8 actuator_count;
    u8 pad6B[7];
    u8 info_ready;
    u8 pad73[0xD];
} PadActuatorData;


extern struct PadPortSlots pad_port_slots[][4];
extern void *sce_pad_get_dma_data(s32, s32, void *);

/* Queries the actuators (vibration motors) of an open pad. With actuator -1 returns how many
   there are; otherwise returns field 1 to 4 of that actuator's 4-byte entry. Returns 0 when the
   information is not available. */
s32 sce_pad_info_act(s32 port, s32 slot, s32 actuator, s32 field) {
    PadActuatorData data;

    if (pad_port_slots[port][slot].open == 0) {
        return 0;
    }
    sce_pad_get_dma_data(port, slot, &data);
    if (data.info_ready != 1) {
        return 0;
    }
    if (data.model < 2) {
        return 0;
    }
    if (actuator >= data.actuator_count) {
        return 0;
    }
    if (actuator == -1) {
        return data.actuator_count;
    }
    switch (field) {
    case 1:
        return data.actuator_info[actuator][0];
    case 2:
        return data.actuator_info[actuator][1];
    case 3:
        return data.actuator_info[actuator][2];
    case 4:
        return data.actuator_info[actuator][3];
    }
    return 0;
}
/* localdecomp:end func_0012F608 */
