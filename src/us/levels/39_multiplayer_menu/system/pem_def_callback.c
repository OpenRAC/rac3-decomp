#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00505270 (src/levels/39_multiplayer_menu/L39_005051E0.c) */
extern void func_0011D534(void *, s32, s32);

/* localdecomp:start func_L39_00505070 */
typedef struct {
    u8 pad0[0xC];
    void *fC;
} LibcContext;
extern LibcContext *mp_libc_context_us __attribute__((section(".data")));
extern u8 pem_default_prompt_us[];
extern u8 pem_short_phrase_format_us[];
extern void *default_prompt_or_null(void);
extern s32 read_pass_string(void *, s32, void *, s32);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern void func_0011D534(void *, s32, s32);
extern s32 func_00120884(void *);
extern void func_0011AF90(void *, void *, s32);

/* Loops calling `read_pass_string` on a connection until it succeeds: on failure shows a dialog and
 * returns -1, otherwise returns the result of func_00120884 once it is 4 or more, waiting between
 * tries. */
s32 PEM_def_callback_us(void *arg0, s32 arg1, s32 arg2) {
    void *p;
    s32 r;

    p = default_prompt_or_null();
    if (p == 0) {
        p = pem_default_prompt_us;
    }
    while (1) {
        if (read_pass_string(arg0, arg1, p, arg2) != 0) {
            ERR_put_error(9, 0x77, 0x6D, 0, 0);
            func_0011D534(arg0, 0, arg1);
            return -1;
        }
        r = func_00120884(arg0);
        if (r >= 4) {
            return r;
        }
        func_0011AF90(mp_libc_context_us->fC, pem_short_phrase_format_us, 4);
    }
}
/* localdecomp:end func_L39_00505070 */
