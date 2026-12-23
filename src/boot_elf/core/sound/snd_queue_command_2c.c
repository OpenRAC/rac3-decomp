#include "common.h"
#include "names/boot_elf.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void libc_printf();
extern s32 snd_queue_command(s32, s32, void *, s32, long);
/* --- end of declarations from other files --- */

/* localdecomp:start func_0013CB20 */
extern char snd_command_2c_null_message[];

/* Queues sound server command 0x2C with eight words, packing c with e and d with f as 16-bit
   pairs; k and l are the reply callback and argument. Logs a message if a is zero. */
void snd_queue_command_2c(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 i, s32 j, s32 done_callback, long done_arg) {
    s32 data[8];
    if (a == 0) {
        libc_printf(snd_command_2c_null_message);
    }
    data[0] = a;
    data[1] = b;
    data[2] = (e << 16) | (c & 0xFFFF);
    data[3] = (f << 16) | (d & 0xFFFF);
    data[4] = g;
    data[5] = h;
    data[6] = i;
    data[7] = j;
    snd_queue_command(0x2C, 0x20, data, done_callback, done_arg);
}
/* localdecomp:end func_0013CB20 */

LINKER_REMNANT("asm/boot_elf/remnants", func_0013CC00);

LINKER_REMNANT("asm/boot_elf/remnants", func_0013CC08);
