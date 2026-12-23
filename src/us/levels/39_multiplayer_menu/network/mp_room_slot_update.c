#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006D4ED8 (src/levels/39_multiplayer_menu/L39_006D4ED8.c) */
/* localdecomp:start func_L39_006D2750 */
typedef struct RoomSlotUpdateSettings {
    char names[8][16];
    char tags[8][8];
    s16 sC0[8];
    s16 sD0[8];
    s16 ids[8];
    s16 sF0[8];
} RoomSlotUpdateSettings;

typedef struct RoomSlotUpdateNetwork {
    u8 pad0[4];
    s32 w4;
    s32 w8;
    u8 padC[0x16C - 0xC];
    s32 w16C;
} RoomSlotUpdateNetwork;

typedef struct RoomSlotUpdateMessage {
    s32 f0;
    u8 b4;
    u8 b5;
    u8 b6;
    char name[16];
    char tag[5];
} RoomSlotUpdateMessage;

typedef struct RoomSlotUpdateLobby {
    u8 pad0[0x10];
    s32 f10;
    s32 f14;
} RoomSlotUpdateLobby;

extern u8 mp_network_state_us[];
__asm__(".extern D_L39_0024D860, 16");
extern void *mp_lobby_context_us;
__asm__(".extern D_L39_002417C0, 16");
extern RoomSlotUpdateSettings *mp_match_settings_ptr_us;
__asm__(".extern D_L39_002407C0, 16");
extern s32 mp_slot_update_channel_us;
s32 func_0019B8C8(void);
void *func_00120D28(void *, void *, s32);
void func_0014AD08(s32, s32, s32, s32, s32, void *);

/* Finds the n-th player slot in a table of eight that matches the session id and stores its name,
 * tag and three fields; if a flag says it is remote, sends them in a 0x20-byte message instead.
 * Returns 0 with error 0x30 when no slot is found. */
s32 mp_room_slot_update_us(void *arg0, s32 n, char *name, s32 a3, s32 a4, s32 a5, char *tag)
{
    RoomSlotUpdateMessage m;
    RoomSlotUpdateLobby *e;
    s32 idx;
    s32 k;
    s32 i;

    idx = -1;
    k = 0;
    e = (RoomSlotUpdateLobby *)mp_lobby_context_us;
    for (i = 0; i < 8; i++) {
        if (mp_match_settings_ptr_us->ids[i] == ((RoomSlotUpdateNetwork *)mp_network_state_us)->w8) {
            if (k++ == n) {
                idx = i;
                break;
            }
        }
    }
    if (idx < 0) {
        e->f10 = 0x30;
        if (e->f14 == 0) {
            e->f14 = 0x30;
        }
        return 0;
    }
    if (func_0019B8C8() != 0) {
        func_00120D28(mp_match_settings_ptr_us->names[idx], name, 0x10);
        mp_match_settings_ptr_us->names[idx][15] = 0;
        mp_match_settings_ptr_us->tags[idx][0] = 0;
        if (tag != 0) {
            func_00120D28(mp_match_settings_ptr_us->tags[idx], tag, 4);
            mp_match_settings_ptr_us->tags[idx][4] = 0;
        }
        mp_match_settings_ptr_us->sD0[idx] = a4;
        mp_match_settings_ptr_us->sC0[idx] = a3;
        mp_match_settings_ptr_us->sF0[idx] = a5;
    } else {
        m.b6 = a5;
        m.f0 = n;
        m.b5 = a3;
        m.b4 = a4;
        func_00120D28(m.name, name, 0x10);
        m.name[15] = 0;
        func_00120D28(m.tag, tag, 4);
        m.tag[4] = 0;
        func_0014AD08(0x50, ((RoomSlotUpdateNetwork *)mp_network_state_us)->w4, ((RoomSlotUpdateNetwork *)mp_network_state_us)->w16C, mp_slot_update_channel_us, 0x20, &m);
    }
    return 1;
}
/* localdecomp:end func_L39_006D2750 */
