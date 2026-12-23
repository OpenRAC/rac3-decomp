#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
/* localdecomp:start func_L39_006460E8 */
typedef struct {
    s32 f00;
    u8 pad_04[0x20];
    s32 f24;
    s32 f28;
    u8 pad_2C[0x14];
    s32 f40;
    s32 f44;
} MpHelpRequest;

typedef struct {
    u8 pad_00[0x24];
    s32 f24;
    u8 pad_28[0x44];
    s32 f6C;
    u8 pad_70[0x24];
    s32 f94;
} MpHelpBlockers;

typedef struct {
    s32 first;
    s32 second;
} Ent_648960;

extern u8 mp_help_messages_enabled_us __attribute__((section(".data")));
extern s32 frame_count_mp_us;
__asm__(".extern D_L39_002412AC, 4");
extern s32 D_L39_00246250;
__asm__(".extern D_L39_00246250, 4");
extern MpHelpRequest help_box_mp_us;
extern MpHelpBlockers mp_stream_state_level_us;
extern const s32 mp_help_message_pairs_us[];
extern void mp_profile_flag_set(u8 *, s32);

void help_show_mp_us(u8 *obj, s32 idx) {
    if (mp_help_messages_enabled_us != 0 && obj[0x1A14] != 0 && frame_count_mp_us >= 10 && help_box_mp_us.f00 == 0 &&
        help_box_mp_us.f24 == -1 && mp_stream_state_level_us.f6C == 0 && mp_stream_state_level_us.f24 == help_box_mp_us.f24 &&
        mp_stream_state_level_us.f94 == 0) {
        help_box_mp_us.f24 = mp_help_message_pairs_us[idx * 2];
        help_box_mp_us.f28 = mp_help_message_pairs_us[idx * 2 + 1];
        help_box_mp_us.f40 = D_L39_00246250;
        help_box_mp_us.f44 = 0;
        mp_profile_flag_set(obj, idx);
    }
}
/* localdecomp:end func_L39_006460E8 */
