#include "common.h"

/* localdecomp:start func_L39_006C93C8 */
typedef struct ClanInvitesWidget ClanInvitesWidget;
typedef struct {
    u8 pad0[0x20];
    void (*changeState)(ClanInvitesWidget *, s32, s32);
    u8 pad24[0x30 - 0x24];
    void (*getPosition)(ClanInvitesWidget *, f32 *, f32 *);
    u8 pad34[0x80 - 0x34];
    void (*setListFocus)(ClanInvitesWidget *, s32);
    void (*setListMode)(ClanInvitesWidget *, s32);
    void (*setSelection)(ClanInvitesWidget *, s32);
    s32 (*getSelection)(ClanInvitesWidget *);
    u8 pad90[0x98 - 0x90];
    s32 (*getSelectedText)(ClanInvitesWidget *);
    s32 (*getRowPosition)(ClanInvitesWidget *, f32 *, f32 *);
} ClanInvitesWidgetMethods;
struct ClanInvitesWidget {
    u8 pad0[0x60];
    ClanInvitesWidgetMethods *methods;
};
typedef struct {
    u8 pad0[0x110];
    ClanInvitesWidget *items[0x60];
    s32 focus;
    u8 pad294[0x2B0 - 0x294];
    s32 inviteCount;
    s32 inviteIds[0x42];
    s32 buddyCount;
    s32 buddyIds[1];
} ClanInvitesScreen;
typedef struct {
    u8 pad0[0x18];
    s32 id;
} ClanInvitesData;

extern void *D_0024D760;
extern s32 D_00247914;
extern u8 D_002498D0[];
extern void func_L39_006C9C48(void *);
extern void func_L39_006C9E50(void *);
extern void func_L39_0068A4A8(void *, s32, s32, f32, f32, f32, f32, u32);
extern s32 func_L39_006C9BF0(void *);
extern s32 func_L39_006C99F0(void *, s32);
extern s32 func_L39_0068AEF8(void *, s32);
extern void func_L39_00688340(s32, s32, s32);
extern u8 *func_00381FF0(s32);
extern void func_120048(u8 *, u8 *, ...);
extern s32 func_L39_006872E8(s32, u8 *, u8 *, s32, s32, f32);
extern s32 func_L39_00687450(s32, u8 *, u8 *, s32, s32, s32, s32);
extern ClanInvitesData *func_L39_006D9C90(s32, u8 *);
extern void func_L39_006CA268(void *, s32);
extern void func_L39_006CA060(void *, s32);
extern void func_L39_0068B2F8(void *, s32, s32);
extern void func_L39_00689F00(void *, s32, s32, s32, f32, f32, f32, f32, f32, f32);

/* valid_006C93C8: (entry) Return one for an entry with a nonnegative id, otherwise zero. */
static __inline__ s32 valid_006C93C8(ClanInvitesData *entry)
{
    s32 ok = 0;
    if (entry) ok = entry->id >= 0;
    return ok;
}

/* mp_clan_invites_input: (screen, event) Refresh outstanding invitations and buddies. Confirm
 * revocation, invite a buddy or look up a typed player name. Return 1 for a handled event, 0
 * otherwise. */
s32 func_L39_006C93C8(ClanInvitesScreen *screen, s32 event)
{
    u8 prompt[0x30];
    u8 message[0xD0];
    f32 invite_row_x, invite_row_y, buddy_row_x, buddy_row_y, widget_x, widget_y;
    s32 lookup_service = *(s32 *)((u8 *)D_0024D760 + 0x48);
    s32 selection;

    func_L39_006C9C48(screen);
    func_L39_006C9E50(screen);
    func_L39_0068A4A8(screen, 0, screen->inviteCount < 5 ? screen->inviteCount : 4, 0.29100001f, 0.24349999f, 0.049000002f, 0.36200001f, 0x331465B7);
    func_L39_0068A4A8(screen, 1, screen->buddyCount < 5 ? screen->buddyCount : 4, 0.29100001f, 0.56950003f, 0.049000002f, 0.36200001f, 0x331465B7);
    if (func_L39_006C9BF0(screen) || func_L39_006C99F0(screen, event) || func_L39_0068AEF8(screen, event)) return 1;
    if (event == 7) {
        func_L39_00688340(4, 0, 0);
        switch (screen->focus) {
        case 0: {
            ClanInvitesWidget *item = screen->items[0];
            s32 row = item->methods->getSelection(item);
            s32 accountId;
            u8 *format;
            if (row < 0) break;
            accountId = screen->inviteIds[row];
            if (accountId < 0) return 1;
            format = func_00381FF0(0x1B76);
            item = screen->items[0];
            func_120048(prompt, format, item->methods->getSelectedText(item));
            if (func_L39_006872E8(D_00247914, prompt, D_002498D0, 3, 0, 0.6f) == 1) {
                func_L39_006CA268(screen, accountId);
            }
            return 1;
        }
        case 1: {
            ClanInvitesWidget *item = screen->items[1];
            s32 row = item->methods->getSelection(item);
            s32 accountId;
            if (row < 0) break;
            accountId = screen->buddyIds[row];
            if (accountId < 0) return 1;
            func_L39_006CA060(screen, accountId);
            break;
        }
        case 2:
            if (screen->inviteCount > 0) {
                ClanInvitesWidget *item;
                item = screen->items[0]; item->methods->setListFocus(item, 1);
                item = screen->items[0]; item->methods->changeState(item, 3, 0);
                item = screen->items[0]; item->methods->setListMode(item, 1);
                item = screen->items[0]; item->methods->setSelection(item, 0);
                func_L39_0068B2F8(screen, 0, 0);
            }
            return 1;
        case 3:
            if (screen->buddyCount > 0) {
                ClanInvitesWidget *item;
                item = screen->items[1]; item->methods->setListFocus(item, 1);
                item = screen->items[1]; item->methods->changeState(item, 3, 0);
                item = screen->items[1]; item->methods->setListMode(item, 1);
                item = screen->items[1]; item->methods->setSelection(item, 0);
                func_L39_0068B2F8(screen, 1, 0);
            }
            return 1;
        /* The last command looks up an account by a typed name. */
        case 4: {
            u8 *title = D_002498D0;
            prompt[0] = 0;
            func_L39_00687450(D_00247914, title, prompt, 0, 0x20, 0, 0);
            if (prompt[0]) {
                ClanInvitesData *account = func_L39_006D9C90(lookup_service, prompt);
                s32 accountId;
                u8 found;
                if (account) accountId = account->id;
                found = valid_006C93C8(account);
                if (found) {
                    func_L39_006CA060(screen, accountId);
                    break;
                }
                func_120048(message, func_00381FF0(0x1175), prompt);
                func_L39_006872E8(D_00247914, message, title, 4, 0, 0.6f);
            }
            break;
        }
        default:
            goto draw;
        }
        return 1;
    }
draw:
    selection = screen->focus;
    if (selection == 0) {
        ClanInvitesWidget **items = screen->items;
        ClanInvitesWidget *item = screen->items[0];
        s32 row, arrows;
        item->methods->getRowPosition(item, &invite_row_x, &invite_row_y);
        items += screen->focus;
        item = *items;
        row = item->methods->getSelection(item);
        arrows = 0;
        if (row > 0) arrows |= 1;
        if (row < screen->inviteCount - 1) arrows |= 2;
        func_L39_00689F00(screen, arrows, 3, 3, 0.29100001f, invite_row_y + -0.001f, 0.36200001f, 0.032f, 0.04f, 1.0f);
    } else if (selection == 1) {
        ClanInvitesWidget **items = screen->items;
        ClanInvitesWidget *item = screen->items[1];
        s32 row, arrows;
        item->methods->getRowPosition(item, &buddy_row_x, &buddy_row_y);
        items += screen->focus;
        item = *items;
        row = item->methods->getSelection(item);
        arrows = 0;
        if (row > 0) arrows |= 1;
        if (row < screen->buddyCount - 1) arrows |= 2;
        func_L39_00689F00(screen, arrows, 3, 3, 0.29100001f, buddy_row_y + -0.001f, 0.36200001f, 0.032f, 0.04f, 1.0f);
    } else {
        ClanInvitesWidget *item = screen->items[selection];
        item->methods->getPosition(item, &widget_x, &widget_y);
        func_L39_00689F00(screen, 0, 3, 3, widget_x, widget_y + (screen->focus != 4 ? 0.005f : 0.0f), 0.382f, 0.045f, 0.041f, 1.0f);
    }
    return 0;
}
/* localdecomp:end func_L39_006C93C8 */
