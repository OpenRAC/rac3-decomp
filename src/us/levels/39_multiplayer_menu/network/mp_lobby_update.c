#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006D8B88 (src/levels/39_multiplayer_menu/L39_006D5208.c) */
extern u8 mp_network_state_us[];
s32 func_001962E8(void);
extern u8 mp_network_state_us[];
s32 func_001962E8(void);
s32 func_001962E8(void);
s32 func_001962E8(void);
extern u8 mp_network_state_us[];
s32 func_001962E8(void);
extern u8 mp_network_state_us[];
s32 func_001962E8(void);
extern u8 mp_network_state_us[];
s32 func_001962E8(void);
extern s32 func_001962E8(void);

/* localdecomp:start func_L39_006D6030 */
typedef struct UpdateNetwork {
    u8 pad0[0x2D8];
    s32 f2D8;
    s32 f2DC;
    u8 pad2E0[4];
    u8 f2E4;
} UpdateNetwork;
extern u8 mp_network_state_us[];
s32 func_001962E8(void);
s32 func_0019B8E8(void);
s32 func_0019B708(void);
s32 mp_news_retry(void *);
s32 mp_buddies_retry(void *);
s32 mp_clan_retry_lists(void *);
s32 mp_ignore_retry(u8 *);
s32 mp_ladder_retry(void *);
s32 mp_cities_retry(u8 *);
s32 mp_game_list_poll(void *);
s32 mp_game_poll(void *);
s32 mp_channel_poll(void *);

typedef struct UpdateLobby {
    u8 pad0[0x10];
    s32 f10;
    s32 f14;
    u8 pad18[0x34 - 0x18];
    void *f34;
    void *f38;
    void *f3C;
    void *f40;
    void *f44;
    u8 pad48[0x4C - 0x48];
    void *f4C;
    u8 pad50[0x54 - 0x50];
    void *f54;
    u8 pad58[0x70 - 0x58];
    void *f70;
    u8 f74;
    u8 pad75[0x78 - 0x75];
    void *f78;
    u8 pad7C[0x80 - 0x7C];
    s32 f80;
    s32 f84;
} UpdateLobby;

/* Updates a menu object: returns 0 if a global flag is clear; if an error or a 0x3C-frame hold
 * occurs sets its status to 8 and returns 0; updates its child widgets and returns the result of
 * the last child check. */
s32 mp_lobby_update_us(UpdateLobby *arg0)
{
    s32 r;
    r = 1;
    if (((UpdateNetwork *)mp_network_state_us)->f2E4 == 0) {
        return 0;
    }
    if (func_001962E8() != 0) {
        arg0->f10 = 8;
        if (arg0->f14 == 0) {
            arg0->f14 = 8;
        }
        r = 0;
    }
    if (((UpdateNetwork *)mp_network_state_us)->f2DC != 0) {
        arg0->f80++;
    } else {
        arg0->f80 = 0;
    }
    if (arg0->f80 > 0x3C) {
        arg0->f10 = 8;
        if (arg0->f14 == 0) {
            arg0->f14 = 8;
        }
        r = 0;
    }
    if (func_0019B8E8() != 0) {
        if (((UpdateNetwork *)mp_network_state_us)->f2D8 != 0) {
            arg0->f84++;
        } else {
            arg0->f84 = 0;
        }
        if (arg0->f84 > 0x3C) {
            arg0->f10 = 8;
            if (arg0->f14 == 0) {
                arg0->f14 = 8;
            }
            r = 0;
        }
    }
    if (arg0->f54 != 0) {
        mp_news_retry(arg0->f54);
    }
    if (arg0->f34 != 0) {
        mp_buddies_retry(arg0->f34);
    }
    if (arg0->f38 != 0) {
        mp_clan_retry_lists(arg0->f38);
    }
    if (arg0->f40 != 0) {
        mp_ignore_retry(arg0->f40);
    }
    if (arg0->f44 != 0) {
        mp_ladder_retry(arg0->f44);
    }
    if (arg0->f78 != 0) {
        mp_cities_retry(arg0->f78);
    }
    if (r != 0) {
        if (arg0->f74) {
            r = mp_game_list_poll(arg0->f70);
        }
        if (r != 0) {
            if (arg0->f3C != 0 && ~func_0019B708() != 0) {
                r = mp_game_poll(arg0->f3C);
            }
            if (r != 0 && arg0->f4C != 0) {
                r = mp_channel_poll(arg0->f4C);
            }
        }
    }
    return r;
}
/* localdecomp:end func_L39_006D6030 */
