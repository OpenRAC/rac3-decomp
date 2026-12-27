#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/39_multiplayer_menu/network/mp_online_reset_account.h"
#include "structs/multiplayer_menu_records.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_006B2CE0 */
__asm__(".extern D_L39_0024D760_006B2CE0, 16");
extern struct MpLobbyContext *mp_lobby_context_006B2CE0;
extern s32 mp_news_chat_mode_one(s32);
extern void mecha_tyhrranoid_remove_quiet(s32);

/* Clear policy and account state on logout. */
void mp_online_reset_account(void) {
    mp_news_chat_mode_one((s32)mp_lobby_context_006B2CE0->news);
    mecha_tyhrranoid_remove_quiet((s32)mp_lobby_context_006B2CE0->account);
}
/* localdecomp:end func_L39_006B2CE0 */

/* localdecomp:start func_L39_006B2D18 */

__asm__(".extern D_L39_0024D760, 16");
extern struct MpLobbyContext *mp_lobby_context;
extern s32 mp_session_close_session(s32, s32);

/* from rac4-decomp's func_L00_00708980 */
/* End the lobby session after the user confirms logout. */
void mp_online_close_session(void) {
    mp_session_close_session((s32)mp_lobby_context->connection, 0);
}
/* localdecomp:end func_L39_006B2D18 */

LINKER_REMNANT("asm/levels", func_L39_006B2D40);
