#include "common.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_006461A8 */
typedef struct {
    u8 reserved0[0xA4];
    u8 flags[0x100];
} MpCameraModeSettings;

extern MpCameraModeSettings mp_player_settings_us;
extern void help_show_mp_us(u8 *, u8 *);
extern void mp_profile_flag_set(u8 *, u8 *);

/* Calls `help_show_mp_us` with the second or first argument depending on a per-player flag in a
 * global table, then calls `mp_profile_flag_set` with the first. */
void mp_help_show_by_camera_us(u8 *object, u8 *first, u8 *second) {
    if (mp_player_settings_us.flags[*(s32 *)(object + 0x2544)]) {
        help_show_mp_us(object, second);
    } else {
        help_show_mp_us(object, first);
    }
    mp_profile_flag_set(object, first);
}
/* localdecomp:end func_L39_006461A8 */
