#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/multiplayer_menu_records.h"

/* localdecomp:start func_L39_006AF7A8 */
__asm__(".extern D_L39_0024D760, 16");
extern struct MpNewsChatReplyMpLobbyContext *mp_lobby_context;
extern s32 mp_session_close_session(s32, s32);

/* from rac4-decomp's func_L00_00708980 */
/* mp_license_end_session: Close the lobby session when the player declines the agreement. */
void mp_license_end_session(void) {
    mp_session_close_session((s32)(mp_lobby_context)->session_key, 0);
}
/* localdecomp:end func_L39_006AF7A8 */

/* localdecomp:start func_L39_006AF7D0 */
__asm__(".extern D_L39_0024D760, 16");
extern s32 mp_news_chat_mode_one(s32);
extern void mecha_tyhrranoid_remove_quiet(s32);

/* mp_license_clear_account: Reset the policy service and the active account before ending the
 * session. */
void mp_license_clear_account(void) {
    mp_news_chat_mode_one((s32)(mp_lobby_context)->news);
    mecha_tyhrranoid_remove_quiet((s32)(mp_lobby_context)->unk_30);
}
/* localdecomp:end func_L39_006AF7D0 */

LINKER_REMNANT("asm/levels", func_L39_006AF808);
