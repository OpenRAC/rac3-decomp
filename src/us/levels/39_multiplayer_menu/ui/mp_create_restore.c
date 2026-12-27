#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_network.h"

typedef struct CreateWidgetMethods CreateWidgetMethods;
typedef struct CreateWidget CreateWidget;
typedef struct CreateScreen CreateScreen;
struct CreateWidgetMethods {
    u8 pad0[0x78];
    s32 (*unk_78)(void *);
    u8 pad1[0x10];
    s32 (*unk_8C)(void *);
};
struct CreateWidget {
    u8 pad0[0x60];
    CreateWidgetMethods *unk_60;
};
struct CreateScreen {
    u8 pad0[0x118];
    CreateWidget *unk_118;
    u8 pad1[0x2A8 - 0x11C];
    s32 unk_2A8;
    s32 unk_2AC;
    u8 pad2[0x2B8 - 0x2B0];
    s32 unk_2B8;
    u8 pad3[0x2C4 - 0x2BC];
    s32 unk_2C4;
    u8 pad4[0x2E8 - 0x2C8];
    u8 unk_2E8;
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
extern void net_set_mode_defaults_us(s32);
extern s32 mp_game_settings_get(s32 *, s32);
extern void mp_create_update_mode_us(CreateScreen *);
extern void mp_create_update_map(void *);
extern s32 mp_strlen_us(char *);
extern void mp_sprintf_us(char *, char *);
extern u8 mp_network_state_us[];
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
    void (*unk_1C)(void *, s32, s32);
    u8 pad1[0x24 - 0x20];
    void (*unk_24)(void *, char *);
    u8 pad2[0x60 - 0x28];
    void (*unk_60)(void *, s32);
    u8 pad3[0x88 - 0x64];
    void (*unk_88)(void *, s32);
    u8 pad4[0xA8 - 0x8C];
    void (*unk_A8)(void *, s32);
    u8 pad5[0xB8 - 0xAC];
    void (*unk_B8)(void *, char *);
} CreateWidgetMethods6;
typedef struct CreateWidget7 {
    u8 pad0[0x60];
    CreateWidgetMethods6 *unk_60;
} CreateWidget7;
typedef struct CreateScreen8 {
    u8 pad0[0x110];
    CreateWidget7 *first_item;
    CreateWidget7 *unk_114;
    CreateWidget7 *unk_118;
    CreateWidget7 *unk_11C;
    CreateWidget7 *unk_120;
    CreateWidget7 *unk_124;
    CreateWidget7 *unk_128;
    CreateWidget7 *unk_12C;
    CreateWidget7 *unk_130;
    CreateWidget7 *unk_134;
    u8 pad1[0x2A8 - 0x138];
    s32 mode;
    s32 unk_2AC;
    s32 unk_2B0;
    s32 no_vehicles;
    s32 teams;
    s32 player_names;
    s32 style;
    s32 base_defenses;
    s32 unlimited_ammo;
    s32 spawn_with_weapons;
    s32 charge_boots;
    u8 weapons[8];
    s32 time_limit;
    s32 kill_limit;
    s32 capture_limit;
    u8 pad2[0x304 - 0x2E8];
    char game_name[0x40];
    char previous_name[0x40];
    s32 settings[1];
} CreateScreen8;

/* Sets up an options menu page by its mode: modes 0 to 3 set widget states, and mode 4 copies
 * stored option values from globals into the menu and its widgets, then fills a text buffer. */
void mp_create_restore_us(void *screen)
{
    CreateScreen8 *self = screen;
    u32 mode;
    s32 i;
    s32 len;
    s32 t;
    u8 *p;
    u8 *e;

    mode = self->mode;
    if (mode < 2) {
        self->unk_130->unk_60->unk_1C(self->unk_130, 3, 0);
        self->unk_134->unk_60->unk_1C(self->unk_134, 0, 0);
        self->unk_120->unk_60->unk_1C(self->unk_120, 3, 0);
        self->unk_124->unk_60->unk_1C(self->unk_124, 3, 0);
        net_set_mode_defaults_us(self->unk_2AC);
    } else {
        if (mode == 2) {
            self->unk_130->unk_60->unk_1C(self->unk_130, 2, 0);
            self->unk_134->unk_60->unk_1C(self->unk_134, 0, 0);
            self->unk_120->unk_60->unk_1C(self->unk_120, 2, 0);
            self->unk_124->unk_60->unk_1C(self->unk_124, 2, 0);
            self->unk_120->unk_60->unk_A8(self->unk_120, 0);
            self->unk_124->unk_60->unk_A8(self->unk_124, 0);
            net_set_mode_defaults_us(self->unk_2AC);
        } else if (mode == 3) {
            self->unk_130->unk_60->unk_1C(self->unk_130, 2, 0);
            self->unk_134->unk_60->unk_1C(self->unk_134, 0, 0);
            self->unk_120->unk_60->unk_1C(self->unk_120, 2, 0);
            self->unk_124->unk_60->unk_1C(self->unk_124, 2, 0);
            self->unk_120->unk_60->unk_A8(self->unk_120, 0);
            self->unk_124->unk_60->unk_A8(self->unk_124, 0);
            net_set_mode_defaults_us(self->unk_2AC);
        } else if (mode == 4) {
            self->no_vehicles = mp_match_option_bytes_us == 0;
            self->style = D_L39_002417D6 != 0;
            self->kill_limit = net_game_option_kill_limit_us;
            self->capture_limit = net_game_option_capture_limit_us;
            self->base_defenses = net_game_option_12_us != 0;
            self->charge_boots = D_L39_002417DA != 0;
            self->unlimited_ammo = D_L39_002417DB != 0;
            self->spawn_with_weapons = D_L39_002417DC != 0;
            self->teams = net_game_option_team_play_us != 0;
            for (i = 0; i < 8; i++) {
                self->weapons[i] = (net_game_option_weapon_mask_us & (1 << i)) > 0;
        }
            self->unk_2AC = mp_game_settings_get(self->settings, 0x11);
            self->unk_118->unk_60->unk_88(self->unk_118, self->unk_2AC);
            mp_create_update_mode_us((CreateScreen *)self);
            self->player_names = mp_game_settings_get(self->settings, 0x16);
            t = mp_game_settings_get(self->settings, 1);
            self->unk_11C->unk_60->unk_A8(self->unk_11C, t);
            self->time_limit = mp_game_settings_get(self->settings, 0xF) * 5;
            self->unk_12C->unk_60->unk_A8(self->unk_12C, self->time_limit);
            t = mp_game_settings_get(self->settings, 0x10) - 1;
            self->unk_114->unk_60->unk_88(self->unk_114, t);
            mp_create_update_map(self);
            len = mp_strlen_us(self->previous_name);
            e = &self->previous_name[len];
            for (p = e - 1; (u8 *)self->previous_name < p && *p == ' '; p--) {
                *p = 0;
        }
            self->first_item->unk_60->unk_B8(self->first_item, self->previous_name);
            mp_sprintf_us(self->game_name, self->previous_name);
            if (mp_game_settings_get(self->settings, 0xC) == 0) {
                self->unk_120->unk_60->unk_A8(self->unk_120, ((struct MpNetworkState *)mp_network_state_us)->initial_a);
                self->unk_124->unk_60->unk_A8(self->unk_124, ((struct MpNetworkState *)mp_network_state_us)->initial_b);
        } else {
                self->unk_120->unk_60->unk_A8(self->unk_120, 0);
                self->unk_124->unk_60->unk_A8(self->unk_124, 0);
        }
            if (((struct MpNetworkState *)mp_network_state_us)->password[0] != 0) {
                self->unk_130->unk_60->unk_60(self->unk_130, 1);
                self->unk_134->unk_60->unk_24(self->unk_134, ((struct MpNetworkState *)mp_network_state_us)->password);
        } else {
                self->unk_130->unk_60->unk_60(self->unk_130, 0);
                self->unk_134->unk_60->unk_24(self->unk_134, mp_create_empty_text_us);
        }
            self->unk_128->unk_60->unk_A8(self->unk_128, ((struct MpNetworkState *)mp_network_state_us)->local_count);
            self->unk_130->unk_60->unk_1C(self->unk_130, 2, 0);
            self->unk_134->unk_60->unk_1C(self->unk_134, 2, 0);
        }
    }
}
/* localdecomp:end func_L39_00699240 */
