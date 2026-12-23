#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/gameplay/ascii_to_charset_inplace_b.h"

typedef struct { int a, b, c; } T;

/* declared by functions of L39_0067A788.c, which this file was cut from */
extern void ucs2_to_charset(u8 *, u8 *);

/* localdecomp:start func_L39_0067CE08 */
/*
 * Passes the address of the frame function D_L39_0067CAC0 (`mp_menu_frame`) to `net_set_wait_begin`
 * and `net_set_wait_update`, which register it with the frame loop.
 */
void net_set_wait_begin(void *);
void net_set_wait_update(void *);
extern u8 D_L39_0067CAC0[];

void mp_menu_frame_install(void) {
    net_set_wait_begin(D_L39_0067CAC0);
    net_set_wait_update(D_L39_0067CAC0);
}
/* localdecomp:end func_L39_0067CE08 */

/* localdecomp:start func_L39_0067CE40 */
/* Returns the byte at +0x9D of the object obj. Called by `mp_menu_start`. */
u8 mp_player_record_is_valid(void *obj) {
    return (*(u8 *)((u8 *)obj + 0x9D));
}
/* localdecomp:end func_L39_0067CE40 */

/* localdecomp:start func_L39_0067CE48 */
/*
 * ascii_to_charset_inplace_b: A second copy of ascii_to_charset_inplace (`ascii_to_charset_inplace`):
 * widens the byte string arg0 to 16-bit characters (0x200-byte buffer) and converts it back in
 * place with ucs2_to_charset (`ucs2_to_charset`).
 */
extern void ucs2_to_charset(u8 *, u8 *);

void ascii_to_charset_inplace_b(u8 *str) {
    u8 buf[0x200];
    u8 *dst = buf;
    u8 *src = str;
    while (*src != 0) {
        *dst++ = 0;
        *dst++ = *src++;
    }
    *dst++ = 0;
    *dst = 0;
    ucs2_to_charset(buf, str);
}
/* localdecomp:end func_L39_0067CE48 */

/* localdecomp:start func_L39_0067CEA0 */
/*
 * Returns func_00130760(`timer_ticks`(), 0x24000): the value the idle check of mp_menu_frame
 * subtracts the menu's start time from. Same code as rac4-decomp's func_L00_0077E000.
 */
extern long timer_ticks(void);
extern long func_00130760(long arg0, long arg1);

/* from rac4-decomp's func_L00_0077E000 */
s32 mp_milliseconds(void) {
    return func_00130760(timer_ticks(), 0x24000);
}
/* localdecomp:end func_L39_0067CEA0 */

/* localdecomp:start func_L39_0067CED8 */
/*
 * mp_entry_alt: A second program entry like mp_entry (`mp_entry`): the first time it
 * fills a three-pointer block (`mp_entry_alt_argv_first`, a local buffer, `mp_entry_alt_argv_third`) as the argument
 * block `mp_entry_alt_argv`, then copies `mp_entry_alt_argv_second_template` into the buffer, calls `mp_encode_launch_settings` on the part
 * after it and runs mp_startup (`mp_startup`) with `mp_entry_alt_program_name` as the name and argc 3.
 */
typedef struct S_0067CED8_Blk { char *a; char *b; char *c; } S_0067CED8_Blk;
typedef struct S_0067CED8_Src { s32 w; s16 h; } S_0067CED8_Src;
typedef struct S_0067CED8_Buf { s32 w; s16 h; u8 pad[26]; } S_0067CED8_Buf;
__asm__(".extern D_001E19F0_sda, 4");
extern S_0067CED8_Blk mp_entry_alt_argv[] __attribute__((section(".sdata")));
extern s32 D_001E19FC_sda;
extern char mp_entry_alt_argv_first[];
extern char mp_entry_alt_argv_third[];
extern S_0067CED8_Src mp_entry_alt_argv_second_template[];
extern char mp_entry_alt_program_name[];
extern void mp_encode_launch_settings(char *);
extern void mp_startup(char *, s32, S_0067CED8_Blk *);

void mp_entry_alt(void) {
    S_0067CED8_Buf arg_buf;
    S_0067CED8_Blk args;

    if (D_001E19FC_sda == 0) {
        args.a = mp_entry_alt_argv_first;
        args.c = mp_entry_alt_argv_third;
        args.b = (char *)&arg_buf;
        D_001E19FC_sda = 1;
        mp_entry_alt_argv[0] = args;
    }
    arg_buf.w = mp_entry_alt_argv_second_template[0].w;
    arg_buf.h = mp_entry_alt_argv_second_template[0].h;
    mp_encode_launch_settings((char *)&arg_buf + 5);
    mp_startup(mp_entry_alt_program_name, 3, mp_entry_alt_argv);
}
/* localdecomp:end func_L39_0067CED8 */
