#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_ui.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/shared_gameplay_records.h"
#include "structs/hero.h"
#include "structs/globals_network.h"

extern struct MpMenuManager *D_001DC1E4_sda;

/* localdecomp:start func_L39_00683528 */
__asm__(".extern D_001DC1E4_sda, 4");
extern u8 *D_L39_0024D860_00683528;
extern u8 mp_network_state_us[];
extern void mp_strcpy_us(void *, void *);
extern s32 mp_player_record_is_valid(void *);
extern void mp_session_prepare_us(void *);

/* Copies player settings from the global block `mp_network_state_us` into the menu's three sub-records (name
 * strings, ids and bytes), calls `mp_session_prepare_us` if `mp_player_record_is_valid` accepts the first, then
 * sets two flags on a menu object. */
void mp_menu_profile_load_us(void) {
    struct MpLobbyContext *g = D_L39_0024D860_00683528;
    struct MpNetworkState *d = mp_network_state_us;
    struct MpMenuProfileRecord *a;
    struct MpMenuProfileAccount *b;
    u8 *c;
    s32 t;
    u8 x, y;

    g->first_error = 0;
    g->error = 0;
    a = *(s32 *)&g->connection;
    x = d->online;
    y = d->unk_2E5;
    t = d->port;
    c = g->clan;
    b = *(s32 *)&g->account;
    a->flag_b = y;
    a->flag_a = x;
    mp_strcpy_us(a->unk_11, d->unk_182);
    a->player_id = t;
    if (mp_player_record_is_valid(a)) {
        mp_session_prepare_us(a);
    }

    b->account_id = d->account;
    mp_strcpy_us(b->unk_04, d->name);
    b->unk_28 = d->city_id;
    b->unk_2C = d->unk_74[0];

    *(s32 *)c = d->clan_id;
    c[0x34] = d->unk_3C[33];
    mp_strcpy_us(c + 4, d->unk_3C);

    {
        u8 *p = D_001DC1E4_sda->screens[0];
        p[0x2B8] = 1;
        p[0x2B9] = 1;
    }
}
/* localdecomp:end func_L39_00683528 */
