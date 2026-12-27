#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"

/* localdecomp:start func_L39_00577148 */
extern s32 split_screen_alternate_mp[];
extern u8 *mp_player_objects[];
extern void pads_update_all(void);
extern void pad_reprocess_report_mp(s32);
extern void mp_gameplay_update(void);
extern void pad_rumble_update_mp(void);

/* Small update run while split-screen drawing waits: reads the controllers of all connected
   players (or runs a single shared update when a flag is set), then advances two more
   subsystems, including rumble. */
void pads_rumble_update_mp(void)
{
    s32 i;
    struct MpHero *player_data;

    if (split_screen_alternate_mp[0] != 0) {
        pads_update_all();
    } else {
        for (i = 0; i < 8; i++) {
            player_data = mp_player_objects[i];
            if (player_data != 0 && player_data->pad != 0) {
                pad_reprocess_report_mp((s32)player_data->pad);
            }
        }
    }
    mp_gameplay_update();
    pad_rumble_update_mp();
}
/* localdecomp:end func_L39_00577148 */
