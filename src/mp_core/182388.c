#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* The lobby dispatcher gives each reply to the registered callback
 * with its context. The return value advances to the next record. */
typedef void (*LobbyCallback)(void *reply, void *context);
extern LobbyCallback D_001EB570[124];
extern void *D_001EB380[124];

/* localdecomp:start func_00182388 */
s32 func_00182388(void *connection, s32 index, s32 client, void *reply) {
    return 0x15;
}
/* localdecomp:end func_00182388 */

/* localdecomp:start func_00182390 */
s32 func_00182390(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[116]) {
        D_001EB570[116](reply, D_001EB380[116]);
    }
    return 0x18;
}
/* localdecomp:end func_00182390 */

/* localdecomp:start func_001823C8 */
s32 func_001823C8(void *connection, s32 index, s32 client, void *reply) {
    return 0x98;
}
/* localdecomp:end func_001823C8 */

/* localdecomp:start func_001823D0 */
s32 func_001823D0(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[117]) {
        D_001EB570[117](reply, D_001EB380[117]);
    }
    return 0x20;
}
/* localdecomp:end func_001823D0 */

/* localdecomp:start func_00182408 */
s32 func_00182408(void *connection, s32 index, s32 client, void *reply) {
    return 0x1C8;
}
/* localdecomp:end func_00182408 */

/* localdecomp:start func_00182410 */
s32 func_00182410(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[118]) {
        D_001EB570[118](reply, D_001EB380[118]);
    }
    return 0x20;
}
/* localdecomp:end func_00182410 */

/* localdecomp:start func_00182448 */
s32 func_00182448(void *connection, s32 index, s32 client, void *reply) {
    return 0x20;
}
/* localdecomp:end func_00182448 */

/* localdecomp:start func_00182450 */
s32 func_00182450(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[119]) {
        D_001EB570[119](reply, D_001EB380[119]);
    }
    return 0x1C;
}
/* localdecomp:end func_00182450 */

/* localdecomp:start func_00182488 */
s32 func_00182488(void *connection, s32 index, s32 client, void *reply) {
    return 0x20;
}
/* localdecomp:end func_00182488 */

/* localdecomp:start func_00182490 */
s32 func_00182490(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[120]) {
        D_001EB570[120](reply, D_001EB380[120]);
    }
    return 0x1C;
}
/* localdecomp:end func_00182490 */

/* localdecomp:start func_001824C8 */
s32 func_001824C8(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[121]) {
        D_001EB570[121](reply, D_001EB380[121]);
    }
    return 0x10;
}
/* localdecomp:end func_001824C8 */

/* localdecomp:start func_00182500 */
s32 func_00182500(void *connection, s32 index, s32 client, void *reply) {
    return 0x15;
}
/* localdecomp:end func_00182500 */

/* localdecomp:start func_00182508 */
s32 func_00182508(void *connection, s32 index, s32 client, void *reply) {
    if (D_001EB570[71]) {
        D_001EB570[71](reply, D_001EB380[71]);
    }
    return 0x48;
}
/* localdecomp:end func_00182508 */

/* localdecomp:start func_00182540 */
s32 func_00182540(void *connection, s32 index, s32 client, void *reply) {
    return 0x30;
}
/* localdecomp:end func_00182540 */

/* localdecomp:start func_00182548 */
typedef struct {
    u8 pad00[0x10];
    s32 field10;
    s32 field14;
    s32 pending;
} LobbyState;
extern LobbyState D_00240000;
extern s16 D_001A30E0;

s32 func_00182548(void *connection, s32 index, s32 client, void *data) {
    u8 *reply = data;
    if (*(s32 *)(reply + 0x18) == 0 && D_00240000.field10) {
        D_001A30E0 = 1;
    }
    if (D_00240000.pending == 1) {
        D_00240000.pending = 0;
    } else if (D_001EB570[72]) {
        D_001EB570[72](reply, D_001EB380[72]);
    }
    return 0x34;
}
/* localdecomp:end func_00182548 */

/* localdecomp:start func_001825C0 */
s32 func_001825C0(void *connection, s32 index, s32 client, void *reply) {
    return 0xDD;
}
/* localdecomp:end func_001825C0 */

/* localdecomp:start func_001825C8 */
extern s32 D_001A30FC;

s32 func_001825C8(void *connection, s32 index, s32 client, void *data) {
    u8 *reply = data;
    if (*(s32 *)(reply + 0x18) == -950) {
        D_001A30FC = 0;
    }
    if (D_001EB570[122]) {
        D_001EB570[122](reply, D_001EB380[122]);
    }
    return 0x1C;
}
/* localdecomp:end func_001825C8 */
