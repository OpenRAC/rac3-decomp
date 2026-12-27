#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/mpeg/sce_ipu_init.h"
#include "vu0.h"
#include "structs/globals_movie.h"
#include "structs/kernel_types.h"
#include "structs/mpeg_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void sce_ipu_init(void);
/* --- end of declarations from other files --- */

/* declarations of 133BB8.c's earlier functions (tools/port_from_us.py) */
extern s32 DIntr(void);
void mpeg_byte_align_boot(void *s);
void mpeg_skip_start_code_boot(void *s);
int mpeg_peek_bits_boot(void *s, int n);
int mpeg_get_bits_00133C58(void *s, int n);
void mpeg_skip_header_bits_boot(void *s, int n);
int mpeg_read_mb_address_increment(void *s);
void mpeg_error_format(void *s, char *fmt, int x);
int mpeg_get_bits_001345A8(void *s, int n);
int DIntr(void);
int EIntr(void);
int ksnprintf(char *buf, int n, const char *fmt, ...);
void mpeg_convert_picture_boot();
void _cpr8();
void mpeg_output_field_pair(MpegFieldState *s, MpegField *a1, MpegField *a2, int n);
extern s32 EIntr(void);

/* localdecomp:start func_0013A520 */
/* Writes chcr to the control register of DMA channel 4 (IPU input) while the DMA controller is
   suspended and interrupts are disabled. */
void ipu_init_set_to_dma_chcr(s32 chcr) {
    s32 interrupts_were_enabled = DIntr();
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 | 0x10000;
    *(volatile s32 *)0x1000B400 = chcr;
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 & 0xFFFEFFFF;
    if (interrupts_were_enabled != 0) {
        EIntr();
    }
}
/* localdecomp:end func_0013A520 */

/* localdecomp:start func_0013A598 */
extern volatile vu0_q ipu_init_quant_matrices[];
extern vu0_q ipu_init_vq_clut[];
void ipu_init_set_to_dma_chcr(int x);

#define IPU_CMD_13A598 (*(volatile u32 *)0x10002000)
#define IPU_CTRL_13A598 (*(volatile s32 *)0x10002010)
#define IPU_IN_13A598 (*(volatile vu0_q *)0x10007010)

/* Initializes the IPU: stops its input DMA, resets it, loads the intra and non-intra
   quantization matrices, the color lookup table and zero thresholds, then resets it again. */
void sce_ipu_init(void)
{
    ipu_init_set_to_dma_chcr(1);
    IPU_CTRL_13A598 = 0x40000000;
    while (IPU_CTRL_13A598 < 0) {
    }
    IPU_CMD_13A598 = 0;
    while (IPU_CTRL_13A598 < 0) {
    }
    IPU_IN_13A598 = ipu_init_quant_matrices[0];
    IPU_IN_13A598 = ipu_init_quant_matrices[1];
    IPU_IN_13A598 = ipu_init_quant_matrices[2];
    IPU_IN_13A598 = ipu_init_quant_matrices[3];
    IPU_IN_13A598 = ipu_init_quant_matrices[4];
    IPU_IN_13A598 = ipu_init_quant_matrices[4];
    IPU_IN_13A598 = ipu_init_quant_matrices[4];
    IPU_IN_13A598 = ipu_init_quant_matrices[4];
    /* Commands: load the intra matrix (0x50), then the non-intra one (0x58). */
    IPU_CMD_13A598 = 0x50000000;
    while (IPU_CTRL_13A598 < 0) {
    }
    IPU_CMD_13A598 = 0x58000000;
    while (IPU_CTRL_13A598 < 0) {
    }
    IPU_IN_13A598 = ipu_init_vq_clut[0];
    IPU_IN_13A598 = ipu_init_vq_clut[1];
    /* Load the color table just sent (0x60), then set both thresholds to zero (0x90). */
    IPU_CMD_13A598 = 0x60000000;
    while (IPU_CTRL_13A598 < 0) {
    }
    IPU_CMD_13A598 = 0x90000000;
    while (IPU_CTRL_13A598 < 0) {
    }
    IPU_CTRL_13A598 = 0x40000000;
    while (IPU_CTRL_13A598 < 0) {
    }
    IPU_CMD_13A598 = 0;
    while (IPU_CTRL_13A598 < 0) {
    }
}
/* localdecomp:end func_0013A598 */

/* localdecomp:start func_0013A7D0 */
extern s8 rom_version_string_0013A7D0[];
extern char D_00152270_0013A7D0[];
extern s32 sceOpen();
extern void sceRead();
extern s32 sceClose();

/* Returns the console's ROM version string, reading the first 14 bytes of rom0:ROMVER into a
   buffer on the first call. */
s8 *get_rom_version(void) {
    s32 fd;
    if (rom_version_string_0013A7D0[0] == 0) {
        fd = sceOpen(D_00152270_0013A7D0, 1);
        if (fd >= 0) {
            sceRead(fd, rom_version_string_0013A7D0, 0xE);
            sceClose(fd);
        }
    }
    return rom_version_string_0013A7D0;
}
/* localdecomp:end func_0013A7D0 */

/* localdecomp:start func_0013A840 */
extern u8 rom_version_string[];
extern s8 *get_rom_version_0013A840(void);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ s8 unk_04;
} SceIpuInitRomVersion;

/* Returns true on a T10000 development console, which is told by a 'T' as the fifth character of
   the ROM version. */
s32 scf_is_t10k(void) {
    s8 *rom_version = rom_version_string;
    if (*rom_version == 0) {
        get_rom_version_0013A840();
    }
    return ((SceIpuInitRomVersion *)rom_version)->unk_04 == 0x54;
}
/* localdecomp:end func_0013A840 */
