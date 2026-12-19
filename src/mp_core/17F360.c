#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void *D_001A30DC;
extern s32 func_0017DFA8(s32, s32, s32, void *);
typedef void (*LobbyCallback)(void *, void *);
extern void *D_001EB380[124];
extern LobbyCallback D_001EB570[124];
extern s16 D_001A30D8_0017E480;
typedef void (*LobbyCallback_0017DE30)(void *, void *);
extern LobbyCallback_0017DE30 D_001EB570[124];
/* --- end of declarations from other files --- */

/* localdecomp:start func_0017F360 */
s32 func_0017F360(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[42] = callback;
    D_001EB380[42] = context;
    return func_0017DFA8(1, 0x1B, 0x26, request) ? -5 : 0;
}
/* localdecomp:end func_0017F360 */

/* localdecomp:start func_0017F3E0 */
s32 func_0017F3E0(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[43] = callback;
    D_001EB380[43] = context;
    return func_0017DFA8(1, 0x88, 0x30, request) ? -5 : 0;
}
/* localdecomp:end func_0017F3E0 */
LINKER_REMNANT("asm/mp_core/remnants", func_0017F460);

/* localdecomp:start func_0017F468 */
s32 func_0017F468(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[3] = callback;
    D_001EB380[3] = context;
    return func_0017DFA8(1, 0x17, 0x46, request) ? -5 : 0;
}
/* localdecomp:end func_0017F468 */


/* localdecomp:start func_0017F4E8 */
s32 func_0017F4E8(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[45] = callback;
    D_001EB380[45] = context;
    return func_0017DFA8(1, 0x8C, 0x26, request) ? -5 : 0;
}
/* localdecomp:end func_0017F4E8 */
LINKER_REMNANT("asm/mp_core/remnants", func_0017F568);

/* localdecomp:start func_0017F590 */
s32 func_0017F590(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[50] = callback;
    D_001EB380[50] = context;
    return func_0017DFA8(1, 0x96, 0x2C, request) ? -5 : 0;
}
/* localdecomp:end func_0017F590 */

LINKER_REMNANT("asm/mp_core/remnants", func_0017F610);
/* localdecomp:start func_0017F620 */
typedef struct {
    u8 head[0xCC];
    u8 details[0x54];
    u8 tail[0x10];
} LobbyInfo_0017F620;

typedef struct {
    s32 state;
    s32 active;
    char name[0x10];
    s32 value;
    s32 field1C;
    u8 field20;
    u8 pad21[0xF];
    s32 field30;
    s32 id;
    u8 block[0x40];
    char title[0x11];
    u8 titleEnd;
    u8 pad8A[0x12];
    u8 details[0x54];
    s32 capacity;
    s32 fieldF4;
    s32 fieldF8;
    s32 fieldFC;
} LobbyEntry_0017F620;

extern void *func_0011D534(void *, s32, u32);
extern void *func_0011D380(void *, const void *, u32);
extern void func_0014DD58(LobbyInfo_0017F620 *);
extern s32 func_00120884();
extern char *func_00120D28(char *, const char *, u32);

void func_0017F620(LobbyEntry_0017F620 *entry, const char *title, const char *name, s32 value, s32 id) {
    LobbyInfo_0017F620 info; /* filled by func_0014DD58; only its details are kept */

    func_0011D534(entry, 0, sizeof(*entry));
    func_0014DD58(&info);
    func_0011D380(entry->details, info.details, sizeof(entry->details));
    entry->state = 1;
    entry->id = id;
    if (title != 0) {
        func_00120D28(entry->title, title, func_00120884(title) + 1);
    } else {
        entry->title[0] = 0;
    }
    entry->capacity = 0x100;
    func_0011D534(entry->block, 0, sizeof(entry->block));
    entry->titleEnd = 0;
    entry->active = 1;
    func_00120D28(entry->name, name, func_00120884(name) + 1);
    entry->value = value;
    entry->field1C = 0;
    entry->field20 = 0;
    entry->field30 = 0;
    entry->fieldF4 = 0;
    entry->fieldF8 = 0;
    entry->fieldFC = 0;
}
/* localdecomp:end func_0017F620 */
LINKER_REMNANT("asm/mp_core/remnants", func_0017F728);

/* localdecomp:start func_0017F748 */
s32 func_0017F748(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    request[0x25] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[57] = callback;
    D_001EB380[57] = context;
    return func_0017DFA8(1, 0xA3, 0x30, request) ? -5 : 0;
}
/* localdecomp:end func_0017F748 */

LINKER_REMNANT("asm/mp_core/remnants", func_0017F7C8);

/* localdecomp:start func_0017F7D8 */
s32 func_0017F7D8(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[61] = callback;
    D_001EB380[61] = context;
    return func_0017DFA8(1, 0xD6, 0x15, request) ? -5 : 0;
}
/* localdecomp:end func_0017F7D8 */

LINKER_REMNANT("asm/mp_core/remnants", func_0017F850);

/* localdecomp:start func_0017F858 */
s32 func_0017F858(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[63] = callback;
    D_001EB380[63] = context;
    return func_0017DFA8(1, 0xDC, 0x1C, request) ? -5 : 0;
}
/* localdecomp:end func_0017F858 */


/* localdecomp:start func_0017F8D0 */
s32 func_0017F8D0(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[64] = callback;
    D_001EB380[64] = context;
    return func_0017DFA8(1, 0xEA, 0x1A, request) ? -5 : 0;
}
/* localdecomp:end func_0017F8D0 */

/* localdecomp:start func_0017F948 */
s32 func_0017F948(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[65] = callback;
    D_001EB380[65] = context;
    return func_0017DFA8(4, 0x15, 0x1A, request) ? -5 : 0;
}
/* localdecomp:end func_0017F948 */

/* localdecomp:start func_0017F9C0 */
s32 func_0017F9C0(u8 *request, LobbyCallback callback, void *context) {
    request[0x14] = 0;
    if (D_001A30D8_0017E480 != 1) {
        return -15;
    }
    if (!D_001A30DC) {
        return -16;
    }
    D_001EB570[66] = callback;
    D_001EB380[66] = context;
    if (*(u32 *)(request + 0x18) >= 100) {
        *(u32 *)(request + 0x18) = 0;
    }
    return func_0017DFA8(4, 0xF, 0x28, request) ? -5 : 0;
}
/* localdecomp:end func_0017F9C0 */
