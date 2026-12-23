#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/variants/levels/39_multiplayer_menu/ui/mp_menu_profile_load.h"

typedef s32 (*FnVcall_006826C0)(void *, s32, s32);

typedef struct {
    u8 pad0[0x60];
    void *f60;
    s32 f64;
    s32 f68;
    s32 f6C;
    s32 f70;
    s32 f74;
} MpButtonWidget;
typedef struct {
    u8 pad0[0x48];
    s32 f48;
} MpButtonItem;

typedef struct MpWidgetVtable {
    u8 pad_00[0x30];
    s32 (*f30)(void *, void *, void *);
    s32 (*f34)(void *, void *, void *);
} MpWidgetVtable;

typedef void (*Fn_00686768)(void *);
typedef struct S_00686768 {
    u8 pad[0x110];
    u8 *arr[1];
} S_00686768;

/* declared by functions of L39_00685FF0.c, which this file was cut from */
typedef struct Vt_00685FF0 {
    u8 pad0[8];
    void (*destroy)(void *, s32);
} Vt_00685FF0;
typedef struct O_00685FF0 {
    u8 pad0[0x60];
    Vt_00685FF0 *vtable;
} O_00685FF0;
extern O_00685FF0 *mp_menu_manager;

/* localdecomp:start func_L39_00686048 */
/*
 * mp_menu_profile_load: Copies the signed-in player's data from the global record `mp_network_state`
 * into the multiplayer state: the player's own entry (+0x50 of the state record: its flags,
 * name from +0x182 and id from +0x2C4, refreshed through `mp_session_prepare` when
 * `mp_player_record_is_valid` says it is valid), the account block (+0x30, with its name from +0x5E) and
 * the clan block (+0x38, name from +0x3C). Then it sets two flags on the first screen (+0x2B8
 * and +0x2B9).
 */
__asm__(".extern D_001DC204_sda, 4");
extern u8 *mp_lobby_context;
extern u8 mp_network_state[];
extern void mp_strcpy(void *, void *);
extern s32 mp_player_record_is_valid(void *);
extern void mp_session_prepare(void *);

void mp_menu_profile_load(void) {
    u8 *state = mp_lobby_context;
    u8 *record = mp_network_state;
    u8 *player;
    u8 *account;
    u8 *clan;
    s32 player_id;
    u8 flag_a, flag_b;

    *(s32 *)(state + 0x14) = 0;
    *(s32 *)(state + 0x10) = 0;
    player = *(u8 **)(state + 0x50);
    flag_a = record[0x180];
    flag_b = record[0x2E5];
    player_id = *(s32 *)(record + 0x2C4);
    clan = *(u8 **)(state + 0x38);
    account = *(u8 **)(state + 0x30);
    player[0x9D] = flag_b;
    player[0x98] = flag_a;
    mp_strcpy(player + 0x11, record + 0x182);
    *(s32 *)(player + 0x94) = player_id;
    if (mp_player_record_is_valid(player)) {
        mp_session_prepare(player);
    }

    *(s32 *)account = *(s32 *)(record + 0x34);
    mp_strcpy(account + 4, record + 0x5E);
    *(s32 *)(account + 0x28) = *(s32 *)(record + 0x70);
    account[0x2C] = record[0x74];

    *(s32 *)clan = *(s32 *)(record + 0x38);
    clan[0x34] = record[0x5D];
    mp_strcpy(clan + 4, record + 0x3C);

    {
        u8 *first_screen = *(u8 **)((u8 *)mp_menu_manager + 0x64);
        first_screen[0x2B8] = 1;
        first_screen[0x2B9] = 1;
    }
}
/* localdecomp:end func_L39_00686048 */
