#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/mp_hero.h"
#include "structs/globals_movie.h"

/* localdecomp:start func_L39_006461A8 */

extern struct MpPlayerSettings mp_player_settings_us;
extern void help_show_mp_us(struct MpHero *, u8 *);
extern void mp_profile_flag_set(struct MpHero *, u8 *);

/* Calls `help_show_mp_us` with the second or first argument depending on a per-player flag in a
 * global table, then calls `mp_profile_flag_set` with the first. */
void mp_help_show_by_camera_us(struct MpHero *object, u8 *first, u8 *second) {
    if (mp_player_settings_us.time[object->player_index]) {
        help_show_mp_us(object, second);
    } else {
        help_show_mp_us(object, first);
    }
    mp_profile_flag_set(object, first);
}
/* localdecomp:end func_L39_006461A8 */
