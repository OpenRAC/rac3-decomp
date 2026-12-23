#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0069BA50 (src/levels/39_multiplayer_menu/L39_0069B960.c) */
typedef struct CreateWidgetMethods CreateWidgetMethods;
typedef struct CreateWidget CreateWidget;
typedef struct CreateScreen CreateScreen;
struct CreateWidgetMethods {
    u8 pad0[0x78];
    s32 (*f78)(void *);
    u8 pad1[0x10];
    s32 (*f8C)(void *);
};
struct CreateWidget {
    u8 pad0[0x60];
    CreateWidgetMethods *f60;
};
struct CreateScreen {
    u8 pad0[0x118];
    CreateWidget *f118;
    u8 pad1[0x2A8 - 0x11C];
    s32 f2A8;
    s32 f2AC;
    u8 pad2[0x2B8 - 0x2B0];
    s32 f2B8;
    u8 pad3[0x2C4 - 0x2BC];
    s32 f2C4;
    u8 pad4[0x2E8 - 0x2C8];
    u8 f2E8;
};

/* localdecomp:start func_L39_00699240 */
__asm__(".extern D_L39_002417C8, 16");
__asm__(".extern D_L39_002417D4, 16");
__asm__(".extern D_L39_002417D6, 16");
__asm__(".extern D_L39_002417D7, 16");
__asm__(".extern D_L39_002417D8, 16");
__asm__(".extern D_L39_002417D9, 16");
__asm__(".extern D_L39_002417DA, 16");
__asm__(".extern D_L39_002417DB, 16");
__asm__(".extern D_L39_002417DC, 16");
__asm__(".extern D_L39_002417DD, 16");
extern void func_0019AFD0(s32);
extern s32 mp_game_settings_get(s32 *, s32);
extern void mp_create_update_mode_us(CreateScreen *);
extern void mp_create_update_map(void *);
extern s32 func_00120884(char *);
extern void func_00120048(char *, char *);
extern u8 mp_network_state_us[];
typedef struct {
    u8 pad0[0xC];
    s32 fC;
    u8 pad10[0xEE];
    u8 fFE[1];
    u8 pad_FF[0x140 - 0xFF];
    s32 f140;
    s32 f144;
} CreateNetwork;
extern char mp_create_empty_text_us[];
extern s8 mp_match_option_bytes_us;
extern s8 net_game_option_12_us;
extern s8 D_L39_002417D6;
extern s8 net_game_option_kill_limit_us;
extern s8 net_game_option_capture_limit_us;
extern s8 net_game_option_weapon_mask_us;
extern s8 D_L39_002417DA;
extern s8 D_L39_002417DB;
extern s8 D_L39_002417DC;
extern s8 net_game_option_team_play_us;

typedef struct CreateWidgetMethods6 {
    u8 pad0[0x1C];
    void (*f1C)(void *, s32, s32);
    u8 pad1[0x24 - 0x20];
    void (*f24)(void *, char *);
    u8 pad2[0x60 - 0x28];
    void (*f60)(void *, s32);
    u8 pad3[0x88 - 0x64];
    void (*f88)(void *, s32);
    u8 pad4[0xA8 - 0x8C];
    void (*fA8)(void *, s32);
    u8 pad5[0xB8 - 0xAC];
    void (*fB8)(void *, char *);
} CreateWidgetMethods6;
typedef struct CreateWidget7 {
    u8 pad0[0x60];
    CreateWidgetMethods6 *f60;
} CreateWidget7;
typedef struct CreateScreen8 {
    u8 pad0[0x110];
    CreateWidget7 *f110;
    CreateWidget7 *f114;
    CreateWidget7 *f118;
    CreateWidget7 *f11C;
    CreateWidget7 *f120;
    CreateWidget7 *f124;
    CreateWidget7 *f128;
    CreateWidget7 *f12C;
    CreateWidget7 *f130;
    CreateWidget7 *f134;
    u8 pad1[0x2A8 - 0x138];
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
    s32 f2D0;
    u8 f2D4[8];
    s32 f2DC;
    s32 f2E0;
    s32 f2E4;
    u8 pad2[0x304 - 0x2E8];
    char f304[0x40];
    char f344[0x40];
    s32 f384[1];
} CreateScreen8;

/* Sets up an options menu page by its mode: modes 0 to 3 set widget states, and mode 4 copies
 * stored option values from globals into the menu and its widgets, then fills a text buffer. */
void mp_create_restore_us(void *arg0)
{
    CreateScreen8 *self = (CreateScreen8 *)arg0;
    u32 mode;
    s32 i;
    s32 len;
    s32 t;
    u8 *p;
    u8 *e;

    mode = self->f2A8;
    if (mode < 2) {
        self->f130->f60->f1C(self->f130, 3, 0);
        self->f134->f60->f1C(self->f134, 0, 0);
        self->f120->f60->f1C(self->f120, 3, 0);
        self->f124->f60->f1C(self->f124, 3, 0);
        func_0019AFD0(self->f2AC);
    } else {
        if (mode == 2) {
            self->f130->f60->f1C(self->f130, 2, 0);
            self->f134->f60->f1C(self->f134, 0, 0);
            self->f120->f60->f1C(self->f120, 2, 0);
            self->f124->f60->f1C(self->f124, 2, 0);
            self->f120->f60->fA8(self->f120, 0);
            self->f124->f60->fA8(self->f124, 0);
            func_0019AFD0(self->f2AC);
        } else if (mode == 3) {
            self->f130->f60->f1C(self->f130, 2, 0);
            self->f134->f60->f1C(self->f134, 0, 0);
            self->f120->f60->f1C(self->f120, 2, 0);
            self->f124->f60->f1C(self->f124, 2, 0);
            self->f120->f60->fA8(self->f120, 0);
            self->f124->f60->fA8(self->f124, 0);
            func_0019AFD0(self->f2AC);
        } else if (mode == 4) {
            self->f2B4 = mp_match_option_bytes_us == 0;
            self->f2C0 = D_L39_002417D6 != 0;
            self->f2E0 = net_game_option_kill_limit_us;
            self->f2E4 = net_game_option_capture_limit_us;
            self->f2C4 = net_game_option_12_us != 0;
            self->f2D0 = D_L39_002417DA != 0;
            self->f2C8 = D_L39_002417DB != 0;
            self->f2CC = D_L39_002417DC != 0;
            self->f2B8 = net_game_option_team_play_us != 0;
            for (i = 0; i < 8; i++) {
                self->f2D4[i] = (net_game_option_weapon_mask_us & (1 << i)) > 0;
        }
            self->f2AC = mp_game_settings_get(self->f384, 0x11);
            self->f118->f60->f88(self->f118, self->f2AC);
            mp_create_update_mode_us((CreateScreen *)self);
            self->f2BC = mp_game_settings_get(self->f384, 0x16);
            t = mp_game_settings_get(self->f384, 1);
            self->f11C->f60->fA8(self->f11C, t);
            self->f2DC = mp_game_settings_get(self->f384, 0xF) * 5;
            self->f12C->f60->fA8(self->f12C, self->f2DC);
            t = mp_game_settings_get(self->f384, 0x10) - 1;
            self->f114->f60->f88(self->f114, t);
            mp_create_update_map(self);
            len = func_00120884(self->f344);
            e = (u8 *)&self->f344[len];
            for (p = e - 1; (u8 *)self->f344 < p && *p == ' '; p--) {
                *p = 0;
        }
            self->f110->f60->fB8(self->f110, self->f344);
            func_00120048(self->f304, self->f344);
            if (mp_game_settings_get(self->f384, 0xC) == 0) {
                self->f120->f60->fA8(self->f120, ((CreateNetwork *)mp_network_state_us)->f140);
                self->f124->f60->fA8(self->f124, ((CreateNetwork *)mp_network_state_us)->f144);
        } else {
                self->f120->f60->fA8(self->f120, 0);
                self->f124->f60->fA8(self->f124, 0);
        }
            if (((CreateNetwork *)mp_network_state_us)->fFE[0] != 0) {
                self->f130->f60->f60(self->f130, 1);
                self->f134->f60->f24(self->f134, (char *)((CreateNetwork *)mp_network_state_us)->fFE);
        } else {
                self->f130->f60->f60(self->f130, 0);
                self->f134->f60->f24(self->f134, mp_create_empty_text_us);
        }
            self->f128->f60->fA8(self->f128, ((CreateNetwork *)mp_network_state_us)->fC);
            self->f130->f60->f1C(self->f130, 2, 0);
            self->f134->f60->f1C(self->f134, 2, 0);
        }
    }
}
/* localdecomp:end func_L39_00699240 */
