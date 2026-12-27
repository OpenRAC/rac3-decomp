#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"


/* localdecomp:start func_L39_0067A788 */
/*
 * Converts the 0-terminated byte string arg0 in place: widens it to big-endian 16-bit characters
 * in a local buffer (high byte 0, up to 0x200 bytes) and converts those back to the game's code
 * page with ucs2_to_charset (`ucs2_to_charset`) into arg0.
 */
extern void ucs2_to_charset(u8 *, u8 *);

/* Converts ASCII text to the game's character set, in place. */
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
typedef struct HostEntry {
    u8 pad[0x10];
    s32 ***unk_10;
} HostEntry;

extern u8 mp_dnas_host_name[];
s32 camera_swing_cond(s32);
HostEntry *text_width_font1_forward(u8 *);
s32 hud_message_count(s32);
void moby_ground_probe_thunk(s32);
s32 mp_strcpy(void *, s32);
void mp_exit_thread(void);

/* Thread that looks up the addresses of the DNAS servers. The purpose is not confirmed. */
void mp_dnas_resolve_hosts_thread(void) {
    HostEntry *entry;
    u8 *name_base;

    camera_swing_cond(0);
    name_base = mp_dnas_host_name;
    entry = text_width_font1_forward(name_base);
    if (entry != 0) {
        mp_strcpy(name_base - 0x20, hud_message_count(**entry->unk_10));
        mp_strcpy(name_base + 0x100, (s32)(name_base - 0x20));
    }
    entry = text_width_font1_forward(name_base + 0xC0);
    if (entry != 0) {
        mp_strcpy(name_base + 0xA0, hud_message_count(**entry->unk_10));
    }
    moby_ground_probe_thunk(0);
    mp_exit_thread();
}
/* localdecomp:end func_L39_0067A7E0 */
