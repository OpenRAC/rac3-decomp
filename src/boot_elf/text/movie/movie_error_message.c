#include "common.h"
#include "names/boot_elf.h"
#include "structs/globals_movie.h"
#include "structs/pad.h"
#include "structs/movie_types.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3AF4B8.c's earlier functions (tools/port_from_us.py) */
typedef s32 (*FN_A9EF0)();
typedef struct {
    /* 0x00 */ FN_A9EF0 a;
    /* 0x04 */ s32 b;
} HudGuiUpdateHook;
typedef struct {
    /* 0x0000 */ u8 pad[0x24DD0];
    /* 0x24DD0 */ void (*cb24DD0)();
    /* 0x24DD4 */ u8 padA[0x14];
    /* 0x24DE8 */ FN_A9EF0 cb24DE8;
    /* 0x24DEC */ u8 padB[4];
    /* 0x24DF0 */ HudGuiUpdateHook e1[4];
    /* 0x24E10 */ HudGuiUpdateHook e2[3];
} HudGuiUpdateView;
typedef s32 (*FN_AA0B8)();
typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ FN_AA0B8 f;
} HudGuiDrawHook;
typedef struct {
    /* 0x0000 */ u8 pad[0x24DCC];
    /* 0x24DCC */ void (*cb24DCC)();
    /* 0x24DD0 */ u8 pad2[0x1C];
    /* 0x24DEC */ FN_AA0B8 cb24DEC;
    /* 0x24DF0 */ HudGuiDrawHook e1[4];
    /* 0x24E10 */ HudGuiDrawHook e2[3];
} HudGuiDrawView;

/* localdecomp:start func_003B03F8 */
/* Empty here: called with an error message string when a movie player step fails, so probably a
   stripped error report. */
s32 movie_error_message_front(void) {
}
/* localdecomp:end func_003B03F8 */
