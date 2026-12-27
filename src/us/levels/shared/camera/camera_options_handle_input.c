#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_005E87E0 */
typedef struct CameraPadRecord {
    u8 pad[0x5C0];
} CameraPadRecord;

typedef struct CameraSettingsSave {
    u8 pad0[0x14];
    s32 unk_14[3][4];
    s32 unk_44[3][4];
    s32 unk_74[3][4];
    u8 padA4[0xAE - 0xA4];
    u8 unk_AE[16];
} CameraSettingsSave;
extern s32 D_001D856C_sda;
extern CameraSettingsSave mp_player_settings_us;
extern s32 camera_options_mode_us[] __attribute__((section(".sdata")));
extern CameraPadRecord D_L39_00225900[];
extern s32 gui_context_index(void);
typedef struct {
    /* 0x0000 */ u8 pad[0x2534];
    /* 0x2534 */ CameraPadRecord *m;
} CameraOptionsHeroPad;
extern CameraOptionsHeroPad *hero_local_get_us(s32);
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
} E_005EAD50;
extern E_005EAD50 D_L39_0049A558_005E87E0[][4];

/* Copies the current player's stats (from `mp_player_settings_us` tables, indexed by player and a table value)
 * into a six-row table at `camera_option_values_us`, mapping one value to a 0, 1 or 2 rating by thresholds
 * 0x32 and 0x58. */
void camera_options_load_values_us(void) {
    s32 n;
    s32 i;
    CameraOptionsHeroPad *q;

    D_001D856C_sda = 0;
    n = gui_context_index();
    q = hero_local_get_us(n);
    i = camera_options_mode_us[n];
    D_001D856C_sda = q->m - D_L39_00225900;
    D_L39_0049A558_005E87E0[1][n].unk_00 = mp_player_settings_us.unk_14[i][n];
    D_L39_0049A558_005E87E0[2][n].unk_00 = mp_player_settings_us.unk_44[i][n];
    if (mp_player_settings_us.unk_74[i][n] < 0x32) {
        D_L39_0049A558_005E87E0[3][n].unk_00 = 0;
    } else if (mp_player_settings_us.unk_74[i][n] < 0x58) {
        D_L39_0049A558_005E87E0[3][n].unk_00 = 1;
    } else {
        D_L39_0049A558_005E87E0[3][n].unk_00 = 2;
    }
    D_L39_0049A558_005E87E0[4][n].unk_00 = mp_player_settings_us.unk_AE[D_001D856C_sda];
    D_L39_0049A558_005E87E0[5][n].unk_00 = mp_player_settings_us.unk_AE[8];
}
/* localdecomp:end func_L39_005E87E0 */
