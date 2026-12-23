#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

typedef struct { int a, b, c; } T;

/* localdecomp:start func_L39_0067A788 */
/*
 * ascii_to_charset_inplace: Converts the 0-terminated byte string arg0 in place: widens it to
 * big-endian 16-bit characters in a local buffer (high byte 0, up to 0x200 bytes) and converts
 * those back to the game's code page with ucs2_to_charset (`ucs2_to_charset`) into arg0.
 */
extern void ucs2_to_charset(u8 *, u8 *);

void ascii_to_charset_inplace(u8 *str) {
    u8 buf[0x200];
    u8 *dst = buf;
    u8 *src = str;
    while (*src != 0) {
        *dst++ = 0;
        *dst++ = *src++;
    }
    *dst++ = 0;
    *dst++ = 0;
    ucs2_to_charset(buf, str);
}
/* localdecomp:end func_L39_0067A788 */

/* localdecomp:start func_L39_0067A7E0 */
/*
 * Copies two strings that function func_L01_00451FB8 gives for the entries found by
 * func_L01_004127C0 at `mp_dnas_host_name` and at `mp_dnas_host_name` + 0xC0 into buffers just before and after
 * that address (`mp_strcpy` is the string copy), with `camera_swing_cond`(0) before and
 * `moby_ground_probe_thunk`(0) and `mp_exit_thread` after. The purpose is not confirmed.
 */
typedef struct HostEntry {
    u8 pad[0x10];
    s32 ***f10;
} HostEntry;

extern u8 mp_dnas_host_name[];
s32 camera_swing_cond(s32);
HostEntry *func_L01_004127C0(u8 *);
s32 func_L01_00451FB8(s32);
void moby_ground_probe_thunk(s32);
s32 mp_strcpy(void *, s32);
void mp_exit_thread(void);

void mp_dnas_resolve_hosts_thread(void) {
    HostEntry *entry;
    u8 *name_base;

    camera_swing_cond(0);
    name_base = mp_dnas_host_name;
    entry = func_L01_004127C0(name_base);
    if (entry != 0) {
        mp_strcpy(name_base - 0x20, func_L01_00451FB8(**entry->f10));
        mp_strcpy(name_base + 0x100, (s32)(name_base - 0x20));
    }
    entry = func_L01_004127C0(name_base + 0xC0);
    if (entry != 0) {
        mp_strcpy(name_base + 0xA0, func_L01_00451FB8(**entry->f10));
    }
    moby_ground_probe_thunk(0);
    mp_exit_thread();
}
/* localdecomp:end func_L39_0067A7E0 */
