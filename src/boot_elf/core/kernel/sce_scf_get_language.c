#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/core/kernel/sce_scf_get_language.h"
#include "vu0.h"
#include "structs/globals_movie.h"
#include "structs/kernel_types.h"
#include "structs/mpeg_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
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
void ipu_init_set_to_dma_chcr(int x);
#define IPU_CMD_13A598 (*(volatile u32 *)0x10002000)
#define IPU_CTRL_13A598 (*(volatile s32 *)0x10002010)
#define IPU_IN_13A598 (*(volatile vu0_q *)0x10007010)

/* localdecomp:start func_0013A880 */
extern s32 scf_is_t10k(void);
extern void get_osd_config_param_syscall(u32 *);
extern u8 scf_devkit_language[];
/* Returns the system language setting. Consoles with the old configuration format only give
   Japanese or English (0 or 1); a development console returns a stored value instead. */
s32 sce_scf_get_language(void) {
    u32 config[4];
    s32 language;
    get_osd_config_param_syscall(config);
    if (scf_is_t10k() != 0) {
        language = scf_devkit_language[0];
    } else {
        get_osd_config_param_syscall(config);
        if (((config[0] >> 13) & 7) == 0) {
            language = (config[0] >> 4) & 1;
        } else {
            language = (config[0] >> 16) & 0x1F;
        }
    }
    return language;
}
/* localdecomp:end func_0013A880 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0013A8E0);

/* localdecomp:start func_0013A8E8 */
extern u8 scf_devkit_screen_type[];
/* Returns the two-bit screen type (probably the TV aspect ratio) from the system configuration,
   or a stored value on a development console. */
s32 sce_scf_get_screen_type(void) {
    u32 config[4];
    if (scf_is_t10k() == 0) {
        get_osd_config_param_syscall(config);
        return (config[0] >> 1) & 3;
    }
    return scf_devkit_screen_type[0];
}
/* localdecomp:end func_0013A8E8 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0013A928);

/* localdecomp:start func_0013A930 */
extern s16 scf_devkit_time_zone[];
/* Returns the time zone as an offset from UTC in minutes. Consoles with the old configuration
   format report 540 (Japan); a development console returns a stored value. */
s32 sce_scf_get_time_zone(void) {
 u32 config[4];
s32 offset; if (scf_is_t10k() != 0) { offset = scf_devkit_time_zone[0]; } else { get_osd_config_param_syscall(config); offset = (s32)config[0] >> 21; if (((config[0] >> 13) & 7) == 0) { offset = 0x21C; } } return offset;
}
/* localdecomp:end func_0013A930 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0013A980);

/* localdecomp:start func_0013A988 */
extern s32 get_osd_config_param2_syscall(u8 *, s32, s32);
extern u8 scf_devkit_summer_time[];
/* Returns 1 when summer time (daylight saving) is on. It is always 0 with the old configuration
   format; a development console returns a stored value. */
s32 sce_scf_get_summer_time(void) {
    u32 config[4];
    s32 summer_time;
    if (scf_is_t10k() != 0) {
        summer_time = scf_devkit_summer_time[0];
    } else {
        get_osd_config_param_syscall(config);
        if (((config[0] >> 13) & 7) == 0) {
            summer_time = 0;
        } else {
            get_osd_config_param2_syscall((u8 *)config + 4, 1, 1);
            summer_time = (((u8 *)config)[4] >> 4) & 1;
        }
    }
    return summer_time;
}
/* localdecomp:end func_0013A988 */

/* localdecomp:start func_0013A9F0 */
/* from rac4-decomp's func_00155730 */
s32 scf_bin_to_bcd(u32 value) {
    u32 binary = value & 0xFF;
    return (binary / 10 * 6 + binary) & 0xFF;
}
/* localdecomp:end func_0013A9F0 */

/* localdecomp:start func_0013AA20 */
/* Converts a binary-coded decimal byte into its binary value. */
u8 scf_bcd_to_bin(u8 bcd) {
    u32 tens = bcd >> 4;
    u8 excess = (u8)(tens * 6);
    return bcd - excess;
}
/* localdecomp:end func_0013AA20 */
