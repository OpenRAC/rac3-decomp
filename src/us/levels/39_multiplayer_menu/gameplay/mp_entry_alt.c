#include "common.h"
#include "names/us/levels/level_39.h"

/* NTSC-U counterpart of func_L39_0067CED8 (src/levels/39_multiplayer_menu/L39_0067CE08.c) */
/* localdecomp:start func_L39_0067A3C8 */
typedef struct S_0067CED8_Blk { char *a; char *b; char *c; } S_0067CED8_Blk;
typedef struct S_0067CED8_Src { s32 w; s16 h; } S_0067CED8_Src;
typedef struct S_0067CED8_Buf { s32 w; s16 h; u8 pad[26]; } S_0067CED8_Buf;
__asm__(".extern D_001E1970_sda, 4");
extern S_0067CED8_Blk D_001E1970_sda[] __attribute__((section(".sdata")));
extern s32 D_001E197C_sda;
extern char mp_entry_alt_argv_first_us[];
extern char mp_entry_alt_argv_third_us[];
extern S_0067CED8_Src mp_entry_alt_argv_second_template_us[];
extern char mp_entry_alt_program_name_us[];
extern void func_00193128(char *);
extern void mp_startup(char *, s32, S_0067CED8_Blk *);

/* On first use fills a three-string block, then copies a small record and a string (func_00193128)
 * into a buffer and passes it with a name to `mp_startup` with mode 3. */
void mp_entry_alt(void) {
    S_0067CED8_Buf buf;
    S_0067CED8_Blk blk;

    if (D_001E197C_sda == 0) {
        blk.a = mp_entry_alt_argv_first_us;
        blk.c = mp_entry_alt_argv_third_us;
        blk.b = (char *)&buf;
        D_001E197C_sda = 1;
        D_001E1970_sda[0] = blk;
    }
    buf.w = mp_entry_alt_argv_second_template_us[0].w;
    buf.h = mp_entry_alt_argv_second_template_us[0].h;
    func_00193128((char *)&buf + 5);
    mp_startup(mp_entry_alt_program_name_us, 3, D_001E1970_sda);
}
/* localdecomp:end func_L39_0067A3C8 */
