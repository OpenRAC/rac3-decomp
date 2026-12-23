#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006AC860 (src/levels/39_multiplayer_menu/L39_006AC860.c) */
/* localdecomp:start func_L39_006A9F10 */
typedef struct S_006AC860_Vtbl {
    u8 pad[0x8C];
    s32 (*f8C)(void *);
    u8 pad90[0x1C];
    s32 (*fAC)(void *);
} S_006AC860_Vtbl;
typedef struct S_006AC860_Obj {
    u8 pad[0x60];
    S_006AC860_Vtbl *vtbl;
} S_006AC860_Obj;
typedef struct S_006AC860_This {
    u8 pad[0x110];
    S_006AC860_Obj *f110;
    S_006AC860_Obj *f114;
    S_006AC860_Obj *f118;
    u8 pad11C[0x18C];
    s32 f2A8;
    s32 f2AC;
    s32 f2B0;
    s32 f2B4;
    s32 f2B8;
    s32 f2BC;
    s32 f2C0;
    s32 f2C4;
    s32 f2C8;
    s32 f2CC;
    u8 f2D0[8];
    s32 f2D8;
    s32 f2DC;
    s32 f2E0;
    u8 f2E4;
} S_006AC860_This;
typedef struct S_006AC860_Game {
    u8 pad[0x14];
    s32 f14;
    u8 pad18[0x114];
    s32 f12C;
    u8 pad130[0x18];
    s32 f148;
    u8 pad14C[0x24];
    s32 f170;
    s32 f174;
    u8 pad178[0x535];
    u8 f6AD;
} S_006AC860_Game;
extern S_006AC860_Game mp_network_state_us;
__asm__(".extern D_L39_002412A0, 16");
extern s32 *mp_local_player_count_us;
typedef struct S_006AC860_Cfg {
    u8 b[0x16];
} S_006AC860_Cfg;
typedef struct S_006AC860_Net {
    s32 w[4];
} S_006AC860_Net;
extern S_006AC860_Cfg mp_match_option_bytes_us __attribute__((section(".sdata")));
extern S_006AC860_Net mp_match_rules_us __attribute__((section(".sdata")));
extern u8 D_001D5F38_sda_006A9F10;
extern void *mp_game_settings_create(void *);
extern void mp_game_settings_set(s32 *, s32, s32);
extern void mp_game_settings_dispose(void *, s32);
extern s32 func_00195620(s32);
extern s32 func_00195900(void);

s32 mp_local_create_apply_us(S_006AC860_This *this) {
    s32 buf[120];
    s32 n;
    s32 i;
    u8 mask;
    s32 on = 1;
    S_006AC860_Game *g;

    n = this->f110->vtbl->f8C(this->f110) + 1;
    mp_game_settings_create(buf);
    mp_game_settings_set(buf, 1, 4);
    mp_game_settings_set(buf, 16, n);
    mp_game_settings_set(buf, 15, this->f2D8 / 5);
    mp_game_settings_set(buf, 17, this->f2A8);
    mp_game_settings_set(buf, 20, this->f2B4);
    mp_game_settings_set(buf, 21, this->f2DC / 5);
    mp_game_settings_set(buf, 22, this->f2B8);
    mp_game_settings_set(buf, 24, this->f2BC);
    mp_game_settings_set(buf, 23, this->f2E0);
    mp_game_settings_set(buf, 25, this->f2C0);
    mp_game_settings_set(buf, 26, this->f2CC);
    mp_game_settings_set(buf, 27, this->f2C8);
    mp_game_settings_set(buf, 28, this->f2C4);
    mp_game_settings_set(buf, 19, this->f2B0);
    mp_game_settings_set(buf, 4, this->f2D0[0] ? 0 : on);
    mp_game_settings_set(buf, 5, this->f2D0[1] ? 0 : on);
    mp_game_settings_set(buf, 6, this->f2D0[2] ? 0 : on);
    mp_game_settings_set(buf, 7, this->f2D0[3] ? 0 : on);
    mp_game_settings_set(buf, 8, this->f2D0[4] ? 0 : on);
    mp_game_settings_set(buf, 9, this->f2D0[5] ? 0 : on);
    mp_game_settings_set(buf, 10, this->f2D0[6] ? 0 : on);
    mp_game_settings_set(buf, 11, this->f2D0[7] ? 0 : on);
    if (n >= 7) {
        mp_match_option_bytes_us.b[8] = 0;
    }
    mp_match_option_bytes_us.b[7] = this->f2E4;
    if (this->f2B0 == 0) {
        mp_match_option_bytes_us.b[0] = on;
        mp_match_option_bytes_us.b[1] = on;
        mp_match_option_bytes_us.b[2] = on;
        mp_match_option_bytes_us.b[3] = on;
    } else {
        D_001D5F38_sda_006A9F10 = 0;
        mp_match_option_bytes_us.b[1] = 0;
        mp_match_option_bytes_us.b[2] = 0;
        mp_match_option_bytes_us.b[3] = 0;
    }
    mp_match_option_bytes_us.b[14] = 0;
    if (this->f2BC == 1) {
        mp_match_option_bytes_us.b[14] = 1;
    }
    mp_match_option_bytes_us.b[15] = this->f2DC;
    mp_match_option_bytes_us.b[16] = this->f2E0;
    if (this->f2A8 == 2) {
        mp_match_option_bytes_us.b[12] = 0;
    } else {
        mp_match_option_bytes_us.b[12] = this->f2C0;
    }
    mp_match_option_bytes_us.b[18] = this->f2CC;
    mp_match_option_bytes_us.b[19] = this->f2C4;
    mp_match_option_bytes_us.b[20] = this->f2C8;
    mp_match_option_bytes_us.b[21] = this->f2B4;
    mp_match_rules_us.w[0] = this->f2A8;
    mp_match_rules_us.w[1] = 0;
    mp_match_rules_us.w[3] = 0;
    mask = 0;
    for (i = 0; i < 8; i++) {
        if (this->f2D0[i]) {
            mask |= 1 << i;
        }
    }
    mp_match_option_bytes_us.b[17] = mask;
    *mp_local_player_count_us = 4;
    g = &mp_network_state_us;
    g->f14 = this->f110->vtbl->f8C(this->f110) + 40;
    mp_match_rules_us.w[2] = this->f118->vtbl->fAC(this->f118);
    mp_match_rules_us.w[3] = this->f2B8 == 1;
    g->f170 = 1;
    g->f174 = 1;
    g->f148 = 0;
    g->f6AD = 0;
    g->f12C = 1;
    func_00195620(0);
    func_00195900();
    mp_game_settings_dispose(buf, 2);
    return 1;
}
/* localdecomp:end func_L39_006A9F10 */
