#include "common.h"

/* localdecomp:start func_L39_006B41E8 */
extern u8 D_L39_0047E438[];
extern void func_L39_00688400(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
/* mp_player_details_destroy: (screen, flags) Restore the Player Details method table and call
 * the base destructor with the supplied flags. */
void func_L39_006B41E8(void *screen, s32 flags)
{
    *(void **)((u8 *)screen + 96) = D_L39_0047E438;
    func_L39_00688400(screen, flags);
}
/* localdecomp:end func_L39_006B41E8 */

/* localdecomp:start func_L39_006B4210 */
typedef struct PlayerDetailsWidget PlayerDetailsWidget;
typedef struct PlayerDetailsWidgetMethods {
    u8 pad0[0x1C];
    s32 (*setState)(PlayerDetailsWidget *, s32, s32);
    u8 pad20[0x40 - 0x20];
    s32 (*setFont)(PlayerDetailsWidget *, s32);
    s32 (*setTextOffset)(PlayerDetailsWidget *, s32, f32, f32);
    u8 pad48[0x4C - 0x48];
    s32 (*setFlags)(PlayerDetailsWidget *, s32, s32);
    u8 pad50[0x54 - 0x50];
    void (*fn54)(PlayerDetailsWidget *, s32);
    u8 pad58[0x5C - 0x58];
    void (*fn5C)(PlayerDetailsWidget *, f32);
    u8 pad60[0xB4 - 0x60];
    void (*fnB4)(PlayerDetailsWidget *);
} PlayerDetailsWidgetMethods;
struct PlayerDetailsWidget {
    u8 pad0[0x60];
    PlayerDetailsWidgetMethods *methods;
};
typedef struct PlayerDetailsScreen {
    u8 pad0[0x110];
    PlayerDetailsWidget *items[26];
    u8 pad178[0x2B5 - 0x178];
    u8 requestStats;
    u8 requestAccount;
    u8 pad2B7[0x2D8 - 0x2B7];
    u8 clanPending;
    u8 requestBuddies;
    u8 pad2DA[0x2E0 - 0x2DA];
    u8 requestIgnore;
    u8 pad2E1[0x2E8 - 0x2E1];
    u8 requestClan;
    u8 clanFlag;
    u8 isMember;
    u8 invited;
} PlayerDetailsScreen;
typedef struct PlayerDetailsClanData {
    u8 pad0[0x38];
    void *clan;
} PlayerDetailsClanData;

__asm__(".extern D_0024D760, 16");
extern s32 *D_0024D760;
extern f32 D_001DD854_sda;
extern f32 D_001DD858_sda;
extern f32 D_001DD85C_sda;
extern f32 D_001DD860_sda;
extern f32 D_001DD864_sda;
extern f32 D_001DD868_sda;
extern f32 D_001DD86C_sda;
extern f32 D_001DD870_sda;
extern f32 D_001DD874_sda;
extern f32 D_001DD878_sda;
extern f32 D_001DD87C_sda;
extern f32 D_001DD880_sda;
extern f32 D_001DD884_sda;
extern f32 D_001DD888_sda;
extern f32 D_001DD88C_sda;
extern f32 D_001DD890_sda;
extern f32 D_001DD894_sda;
extern f32 D_001DD898_sda;
extern f32 D_001DD89C_sda;
extern f32 D_001DD8A0_sda;
extern f32 D_001DD8A4_sda;
extern f32 D_001DD8A8_sda;
extern f32 D_001DD8AC_sda;
extern f32 D_001DD8B0_sda;
extern f32 D_001DD8B4_sda;
extern s32 func_00381FF0(s32);
extern s32 func_L39_0067F100(s32);
extern void func_L39_0068A9B8(s32);
extern void func_L39_00689BD8(void *, s32);
extern void func_L39_00689D28(void *, s32);
extern void func_L39_00689DB8(void *, s32);
extern void func_L39_00689E58(void *, s32, u32, f32, f32);
extern void func_L39_0068A6D0(void *, s32, u32, f32, f32, f32, f32);
extern void func_L39_00689F00(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);
extern void func_L39_0068A4A8(void *, s32, s32, u32, f32, f32, f32, f32);
extern void func_L39_0068AAB8(void *);
extern s32 func_L39_006CEA18(void *, s32);

/* mp_player_details_open: (screen) Screen 27 (Player Details). Set up the profile panels and
 * request account, buddy, ignore and clan data. */
void func_L39_006B4210(PlayerDetailsScreen *screen)
{
    PlayerDetailsWidget *widget;
    s32 i;

    func_L39_0067F100(0x3B0000);
    func_L39_0068A9B8(0);
    func_L39_00689BD8(screen, func_00381FF0(0xF88));
    func_L39_00689D28(screen, func_00381FF0(0x124));
    func_L39_00689E58(screen, func_00381FF0(0x160E), 0x706EC8FF, 1.0f, 1.0f);
    func_L39_00689DB8(screen, func_00381FF0(0xCD5));
    func_L39_0068A6D0(screen, 0, 0x332299DE, D_001DD854_sda, D_001DD858_sda, D_001DD85C_sda, D_001DD860_sda);
    func_L39_0068A6D0(screen, 1, 0x332299DE, D_001DD864_sda, D_001DD868_sda, D_001DD86C_sda, D_001DD870_sda);
    func_L39_0068A6D0(screen, 2, 0x332299DE, D_001DD874_sda, D_001DD878_sda, D_001DD87C_sda, D_001DD880_sda);
    func_L39_0068A6D0(screen, 3, 0x332299DE, D_001DD884_sda, D_001DD888_sda, D_001DD88C_sda, D_001DD890_sda);
    func_L39_0068A6D0(screen, 4, 0x332299DE, D_001DD894_sda, D_001DD898_sda, D_001DD89C_sda, D_001DD8A0_sda);
    func_L39_00689F00(screen, 0, 3, 3, 1.5f, 1.5f, D_001DD89C_sda - D_001DD8A4_sda, D_001DD8AC_sda, D_001DD8B0_sda, D_001DD8B4_sda);

    func_L39_0068A4A8(screen, 0, 2, 0x332299DE, D_001DD874_sda,
                      (D_001DD878_sda + ((D_001DD880_sda - D_001DD8A4_sda) * -0.5f) / 3.0f) + D_001DD8A8_sda,
                      (D_001DD878_sda + ((D_001DD880_sda - D_001DD8A4_sda) * 0.5f) / 3.0f) - (D_001DD878_sda + ((D_001DD880_sda - D_001DD8A4_sda) * -0.5f) / 3.0f),
                      D_001DD87C_sda - D_001DD8A4_sda);
    func_L39_0068A4A8(screen, 1, 7, 0x332299DE, D_001DD884_sda,
                      (D_001DD888_sda + ((D_001DD890_sda - D_001DD8A4_sda) * -3.0f) / 8.0f) + D_001DD8A8_sda,
                      (D_001DD888_sda + ((D_001DD890_sda - D_001DD8A4_sda) * -2.0f) / 8.0f) - (D_001DD888_sda + ((D_001DD890_sda - D_001DD8A4_sda) * -3.0f) / 8.0f),
                      D_001DD88C_sda - D_001DD8A4_sda);
    func_L39_0068A4A8(screen, 2, 4, 0x332299DE, D_001DD894_sda,
                      (D_001DD898_sda + ((D_001DD8A0_sda - D_001DD8A4_sda) * -1.5f) / 5.0f) + D_001DD8A8_sda,
                      (D_001DD898_sda + ((D_001DD8A0_sda - D_001DD8A4_sda) * -0.5f) / 5.0f) - (D_001DD898_sda + ((D_001DD8A0_sda - D_001DD8A4_sda) * -1.5f) / 5.0f),
                      D_001DD89C_sda - D_001DD8A4_sda);
    func_L39_0068AAB8(screen);

    widget = screen->items[1];
    widget->methods->setState(widget, 1, 0);
    widget = screen->items[1];
    widget->methods->fnB4(widget);
    widget = screen->items[1];
    widget->methods->fn54(widget, 0);
    for (i = 0; i < 9; i++) {
        screen->items[i + 2]->methods->setFlags(screen->items[i + 2], 0x40, 1);
        screen->items[i + 2]->methods->setTextOffset(screen->items[i + 2], 1, D_001DD89C_sda - D_001DD8A4_sda, 0.0f);
    }
    widget = screen->items[13];
    widget->methods->fnB4(widget);
    widget = screen->items[14];
    widget->methods->fnB4(widget);
    widget = screen->items[15];
    widget->methods->fnB4(widget);
    widget = screen->items[16];
    widget->methods->fnB4(widget);
    widget = screen->items[17];
    widget->methods->fnB4(widget);
    widget = screen->items[18];
    widget->methods->fnB4(widget);
    widget = screen->items[19];
    widget->methods->fnB4(widget);
    widget = screen->items[20];
    widget->methods->fnB4(widget);
    widget = screen->items[21];
    widget->methods->fnB4(widget);
    widget = screen->items[2];
    widget->methods->setState(widget, 2, 0);
    widget = screen->items[3];
    widget->methods->setState(widget, 2, 0);
    widget = screen->items[4];
    widget->methods->setState(widget, 2, 0);
    widget = screen->items[5];
    widget->methods->setState(widget, 0, 0);
    widget = screen->items[6];
    widget->methods->setState(widget, 2, 0);
    widget = screen->items[7];
    widget->methods->setState(widget, 0, 0);
    widget = screen->items[8];
    widget->methods->setState(widget, 2, 0);
    widget = screen->items[9];
    widget->methods->setState(widget, 0, 0);
    widget = screen->items[10];
    widget->methods->setState(widget, 0, 0);
    widget = screen->items[20];
    widget->methods->setTextOffset(widget, 1, 1.0f, 0.0f);
    for (i = 0; i < 10; i++) {
        PlayerDetailsWidget *item = screen->items[i + 11];
        item->methods->setFont(item, 1);
        item->methods->fn5C(item, 0.375f);
        item->methods->fn54(item, 1);
        item->methods->setState(item, 1, 0);
        item->methods->fnB4(item);
    }
    {
        PlayerDetailsWidget *item = screen->items[21];
        item->methods->setFont(item, 1);
        item->methods->setState(item, 1, 0);
    }
    widget = screen->items[22];
    widget->methods->setState(widget, 0, 0);
    widget = screen->items[23];
    widget->methods->setState(widget, 0, 0);
    widget = screen->items[24];
    widget->methods->setState(widget, 0, 0);
    widget = screen->items[25];
    widget->methods->setState(widget, 0, 0);
    screen->clanFlag = 1;
    screen->clanPending = 1;
    screen->isMember = 0;
    screen->invited = 0;
    func_L39_006CEA18((void *)D_0024D760[0x38 / 4], 0);
    screen->requestBuddies = 1;
    screen->requestIgnore = 1;
    screen->requestClan = 1;
    screen->requestAccount = 1;
    screen->requestStats = 1;
}
/* localdecomp:end func_L39_006B4210 */

/* localdecomp:start func_L39_006B4898 */
extern void func_L39_0068ADC8(void *);
extern void func_L39_006B4898(void *);

extern s32 func_L39_0067F168();
/* mp_player_details_close: (screen) Pop the GUI slot and close the Player Details widgets. */
void func_L39_006B4898(void *screen) {
    func_L39_0067F168(screen);
    func_L39_0068ADC8(screen);
}
/* localdecomp:end func_L39_006B4898 */
