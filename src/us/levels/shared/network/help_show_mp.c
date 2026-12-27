#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/globals_ui.h"
/* localdecomp:start func_L39_006460E8 */



extern u8 mp_help_messages_enabled_us __attribute__((section(".data")));
extern s32 frame_count_mp_us;
__asm__(".extern D_L39_002412AC, 4");
extern s32 D_L39_00246250;
__asm__(".extern D_L39_00246250, 4");
extern struct HelpBoxMp help_box_mp_us;
extern struct MpStreamStateLevel mp_stream_state_level_us;
extern const s32 mp_help_message_pairs_us[];
extern void mp_profile_flag_set(struct MpHero *, s32);

/* Multiplayer help_show: for a local player, when no help message is up and nothing else blocks
   it, queues message idx and marks it seen in the profile. */
void help_show_mp_us(struct MpHero *obj, s32 idx) {
    if (mp_help_messages_enabled_us != 0 && obj->is_local != 0 && frame_count_mp_us >= 10 && help_box_mp_us.state == 0 &&
        help_box_mp_us.pending_id == -1 && mp_stream_state_level_us.unk_6C == 0 && mp_stream_state_level_us.unk_24 == help_box_mp_us.pending_id &&
        mp_stream_state_level_us.unk_94 == 0) {
        help_box_mp_us.pending_id = mp_help_message_pairs_us[idx * 2];
        help_box_mp_us.unk_28 = mp_help_message_pairs_us[idx * 2 + 1];
        help_box_mp_us.unk_40 = D_L39_00246250;
        help_box_mp_us.yoff_timer = 0;
        mp_profile_flag_set(obj, idx);
    }
}
/* localdecomp:end func_L39_006460E8 */
