/* PAL mp_core near miss for src/mp_core/172B58.c, flags `@ee296 @newas -O2 -G0` (the file's).
 * 22 differing words (tools/check.py), register allocation only: retail keeps host * 4
 * in $s0 across both arms of the info test (ours $v0), the high half of D_001A1B70 in
 * $s6 (ours $s4) and the loop constants 5 and 3 in $s5/$s4 (ours $s6/$s5). Prototypes
 * follow their definitions; func_00171D18 takes a u32 like 1725C0.c declares it. */
#include "structs/mp_dme_item.h"

extern SessionApi *D_001A1B70;
extern DmeClient *func_0014F8E8(DmeConnection *connection, s32 client);
extern ClientInfo *func_0014A490(DmeConnection *connection, s32 index);
extern void func_0014BDB0(DmeConnection *connection, s32 target);
extern s32 func_00171D18(DmeConnection *connection, u32 client);
extern void func_00172020(DmeConnection *connection, s32 client);
extern s32 func_0014EAD0(DmeConnection *connection, s32 value);
extern void func_00173FC0(DmeConnection *connection, u32 client, s32 objectCount, s32 streamCount);
void func_00172B58(DmeConnection *connection) {
    SessionEvent event;
    DmeClient *peer;
    DmeClient *self;
    ClientInfo *info;
    s32 joining = 0;
    u32 host = 0x100;
    u32 i;

    if (connection == 0) {
        return;
    }
    if (connection->pending != 0) {
        return;
    }
    if ((u32)(D_001A1B70->leaving - 1) >= 2) {
        return;
    }
    for (i = 0; i < 0x100; i++) {
        peer = func_0014F8E8(connection, i);
        if (peer == 0 || peer->connected == 0) {
            continue;
        }
        if (peer->state == 0) {
            return;
        }
        if (peer->state == 5) {
            return;
        }
        if (peer->state == 3 && host == 0x100) {
            host = i;
        }
        if (peer->state == 4) {
            joining++;
        }
    }
    if (joining != 0) {
        return;
    }
    if (host != connection->index) {
        return;
    }
    info = func_0014A490(connection, host);
    if (info == 0) {
        self = connection->clients[host];
        self->state = 2;
        func_0014BDB0(connection, -1);
        if (D_001A1B70->onLeave != 0) {
            event.status = 0x16;
            event.user = D_001A1B70->leaveUser;
            D_001A1B70->onLeave(&event);
            D_001A1B70->onLeave = 0;
            D_001A1B70->leaveUser = 0;
        }
        return;
    }
    self = connection->clients[host];
    self->state = 5;
    self->joinOrder = 1;
    func_00171D18(connection, host);
    func_0014BDB0(connection, -1);
    info->objectBase = 0;
    info->streamBase = 0;
    D_001A1B70->running = 1;
    func_00172020(connection, host);
    func_0014EAD0(connection, 1);
    if (D_001A1B70->onLeave != 0) {
        event.status = 0;
        event.user = D_001A1B70->leaveUser;
        D_001A1B70->onLeave(&event);
        D_001A1B70->onLeave = 0;
        D_001A1B70->leaveUser = 0;
    }
    for (i = 0; i < 0x100; i++) {
        peer = func_0014F8E8(connection, i);
        if (peer == 0 || peer->connected == 0) {
            continue;
        }
        if (peer->state != 3) {
            continue;
        }
        if (host != i) {
            func_00173FC0(connection, i, peer->field0c, peer->field10);
        }
    }
}
