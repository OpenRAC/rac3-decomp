#include "common.h"

/* localdecomp:start func_L39_00695198 */
/*
 * mp_clan_message_screen_leave: Closes the CLAN MESSAGE screen (screen 7, vtable
 * D_L39_0047CB68) (vtable +0xF0): pops the menu slot and closes the menu.
 */
extern void func_L39_0068ADC8(void *);
extern void func_L39_00695198(void *);

extern void func_L39_0067F168();
void func_L39_00695198(void *menu) {
    func_L39_0067F168(menu);
    func_L39_0068ADC8(menu);
}
/* localdecomp:end func_L39_00695198 */

/* localdecomp:start func_L39_006951C8 */
/*
 * mp_clan_message_screen_input: Handles one menu event for the CLAN MESSAGE screen (screen 7,
 * vtable D_L39_0047CB68) and returns 1 when used. Cross (7) opens the keyboard
 * (mp_menu_text_input) to edit the clan message and sends it with the clan calls
 * (func_L39_006CF3E8, func_L39_006CF5A8, func_L39_006CF770); the other events go to the menu's
 * default handling (mp_menu_input) and the clan checks func_L39_00695328 and func_L39_00695368.
 */
typedef struct V_006951C8 V_006951C8;
typedef struct { u8 pad[0x60]; V_006951C8 *vt; } O_006951C8;
struct V_006951C8 {
    u8 pad[0xC4];
    s32 (*text)(O_006951C8 *);
};
typedef struct { u8 pad[0x34]; u8 is_leader; } Q_006951C8;
typedef struct { u8 pad[0x38]; Q_006951C8 *f38; } G_006951C8;
typedef struct {
    u8 pad0[0x114];
    O_006951C8 *f114;
    u8 pad1[0x2AC - 0x118];
    u8 refresh_pending;
    u8 pad2[0x2B4 - 0x2AD];
    s32 message_id;
} S_006951C8;
__asm__(".extern D_L39_0024D760, 16");
extern G_006951C8 *D_L39_0024D760;
__asm__(".extern D_L39_00247914, 16");
extern void *D_L39_00247914;
extern u8 D_L39_00247F60[];
extern s32 func_L39_00695328(S_006951C8 *);
extern void func_L39_00695368(u8 *);
extern s32 func_L39_0068AEF8(S_006951C8 *, s32);
extern void func_L39_00688340(s32, s32, s32);
extern void func_00120D28(s32, s32, s32);
extern void func_L39_00687450(void *, u8 *, u8 *, s32, s32, s32, s32);
extern void func_L39_006CF770(Q_006951C8 *);
extern void func_L39_006CF5A8(Q_006951C8 *, s32, u8 *);
extern void func_L39_006CF3E8(Q_006951C8 *, u8 *);

s32 func_L39_006951C8(S_006951C8 *menu, s32 event)
{
    u8 message[200];
    s32 message_id;
    s32 x;
    Q_006951C8 *clan = D_L39_0024D760->f38;

    if (func_L39_00695328(menu) != 0) {
        return 1;
    }
    func_L39_00695368((u8 *)menu);
    if (func_L39_0068AEF8(menu, event) != 0) {
        return 1;
    }
    if (clan->is_leader == 0 || menu->refresh_pending != 0 || event != 6) {
        return 0;
    }
    func_L39_00688340(4, 0, 0);
    func_00120D28((s32)message, menu->f114->vt->text(menu->f114), 200);
    message[199] = 0;
    x = menu->message_id;
    if (x == 0) {
        message[0] = 0;
    }
    func_L39_00687450(D_L39_00247914, D_L39_00247F60, message, 0, 200, 0, 0);
    message_id = menu->message_id;
    x = message[0];
    if (x == 0) {
        /* An emptied text deletes the message; otherwise edit the existing one or post a new
           one. */
        func_L39_006CF770(clan);
    } else if (message_id > 0) {
        func_L39_006CF5A8(clan, message_id, message);
    } else {
        func_L39_006CF3E8(clan, message);
    }
    x = 1;
    menu->refresh_pending = x;
    return 1;
}
/* localdecomp:end func_L39_006951C8 */
