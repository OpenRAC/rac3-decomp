#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_006921B8 */
extern u8 mp_challenges_screen_vtable[];
extern void mp_menu_destroy(u8 *, s32);

/* from rac4-decomp's func_004EE7B0, renamed, constants adapted */
void mp_challenges_screen_destroy(struct MpErrorDialogScreen2 *menu, s32 flags)
{
    menu->unk_60 = mp_challenges_screen_vtable;
    mp_menu_destroy(menu, flags);
}
/* localdecomp:end func_L39_006921B8 */

/* localdecomp:start func_L39_006921E0 */
extern s32 mp_menu_slot_push(s32);
extern void mp_menu_frame_reset(s32);
extern s32 text_get(s32);
extern void mp_menu_set_title(void *, s32);
extern void mp_menu_set_footer_left(void *, s32);
extern void mp_menu_set_footer_right(void *, s32);
extern void mp_menu_enter(void *);
extern s32 mp_clan_refresh(void *, s32);

struct MpChallengesEnterWidget;
typedef struct {
    u8 pad0[0x1C];
    void (*show)(struct MpChallengesEnterWidget *, s32, void *);
    u8 pad20[0x6C - 0x20];
    s32 (*set)(struct MpChallengesEnterWidget *, s32, void *);
    u8 pad70[0xB4 - 0x70];
    void (*reset)(struct MpChallengesEnterWidget *);
} MpChallengesEnterWidgetVtable;
typedef struct MpChallengesEnterWidget {
    u8 pad[0x60];
    MpChallengesEnterWidgetVtable *vt;
} MpChallengesEnterWidget;
typedef struct {
    s32 a;
    u8 b;
    u8 c;
    u8 pad2AE[2];
    s32 d;
    u8 rest[0x24C - 0xC];
} MpChallengesListState;
typedef struct {
    u8 pad0[0x110];
    MpChallengesEnterWidget *widgets[5];
    u8 pad124[0x2A8 - 0x124];
    MpChallengesListState p[3];
} MpChallengesEnterScreen;
__asm__(".extern D_L39_0024D760, 16");
extern struct MpLobbyContext *mp_lobby_context;

/* Enters the challenges: title, footers, frame and lists. */
void mp_challenges_screen_enter(MpChallengesEnterScreen *menu) {
    s32 headings[3];
    struct MpLobbyContextClan *clan;

    mp_menu_slot_push(0x260000);
    mp_menu_frame_reset(0);
    mp_menu_set_title(menu, text_get(0xFCF));
    mp_menu_set_footer_left(menu, text_get(0x124));
    mp_menu_set_footer_right(menu, text_get(0xCD5));
    mp_menu_enter(menu);

    headings[0] = text_get(0x1011);
    menu->widgets[0]->vt->set(menu->widgets[0], 1, &headings[0]);
    menu->widgets[0]->vt->show(menu->widgets[0], 2, 0);
    headings[1] = text_get(0x1012);
    menu->widgets[1]->vt->set(menu->widgets[1], 1, &headings[1]);
    menu->widgets[1]->vt->show(menu->widgets[1], 2, 0);
    headings[2] = text_get(0x1013);
    menu->widgets[2]->vt->set(menu->widgets[2], 1, &headings[2]);
    menu->widgets[2]->vt->show(menu->widgets[2], 2, 0);

    menu->widgets[3]->vt->reset(menu->widgets[3]);
    menu->widgets[3]->vt->show(menu->widgets[3], 0, 0);
    menu->widgets[4]->vt->show(menu->widgets[4], 0, 0);

    menu->p[0].b = 0;
    menu->p[0].c = 0;
    menu->p[0].d = 0;
    menu->p[0].a = 0;
    menu->p[1].b = 0;
    menu->p[1].c = 0;
    menu->p[1].d = 0;
    menu->p[1].a = 0;
    menu->p[2].b = 0;
    menu->p[2].c = 0;
    menu->p[2].d = 0;
    menu->p[2].a = 0;

    clan = mp_lobby_context->clan;
    mp_clan_refresh(clan, 0);
    if (clan->is_leader) {
        menu->widgets[3]->vt->show(menu->widgets[3], 2, 0);
        menu->widgets[4]->vt->show(menu->widgets[4], 2, 0);
    }
    menu->p[0].b = 1;
    menu->p[1].b = 1;
    menu->p[2].b = 1;
}
/* localdecomp:end func_L39_006921E0 */

/* localdecomp:start func_L39_006923F0 */
extern void mp_menu_close(void *);
extern void mp_challenges_screen_leave(void *);

extern s32 mp_menu_slot_pop();
/* Leaves the screen: gives its GUI slot back and closes the menu. */
void mp_challenges_screen_leave(void *menu) {
    mp_menu_slot_pop(menu);
    mp_menu_close(menu);
}
/* localdecomp:end func_L39_006923F0 */
