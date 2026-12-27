#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_system.h"

extern void mp_memset_us(void *, s32, s32);

/* localdecomp:start func_L39_00505070 */
extern struct MpLibcContext *mp_libc_context_us __attribute__((section(".data")));
extern u8 pem_default_prompt_us[];
extern u8 pem_short_phrase_format_us[];
extern void *default_prompt_or_null(void);
extern s32 read_pass_string(void *, s32, void *, s32);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern s32 mp_strlen_us(void *);
extern void mp_fprintf_us(void *, void *, s32);

/* Loops calling `read_pass_string` on a connection until it succeeds: on failure shows a dialog and
 * returns -1, otherwise returns the result of `mp_strlen_us` once it is 4 or more, waiting between
 * tries. */
s32 PEM_def_callback_us(void *password, s32 size, s32 arg2) {
    void *p;
    s32 r;

    p = default_prompt_or_null();
    if (p == 0) {
        p = pem_default_prompt_us;
    }
    while (1) {
        if (read_pass_string(password, size, p, arg2) != 0) {
            ERR_put_error(9, 0x77, 0x6D, 0, 0);
            mp_memset_us(password, 0, size);
            return -1;
        }
        r = mp_strlen_us(password);
        if (r >= 4) {
            return r;
        }
        mp_fprintf_us(mp_libc_context_us->unk_0C, pem_short_phrase_format_us, 4);
    }
}
/* localdecomp:end func_L39_00505070 */
