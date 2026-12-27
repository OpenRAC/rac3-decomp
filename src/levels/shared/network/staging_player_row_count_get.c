#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_004D5DE0 */
extern s32 D_L01_001DB8DC;
/* Returns the word at D_L01_001DB8DC. */
s32 func_L01_004D5DE0(void) {
    return D_L01_001DB8DC;
}
/* localdecomp:end func_L01_004D5DE0 */

/* localdecomp:start func_L01_004D5DE8 */
extern s32 D_L01_001DB8D8;
/* Returns the word at D_L01_001DB8D8, which the multiplayer staging screen uses as the number of
   player rows. */
s32 staging_player_row_count_get(void) {
    return D_L01_001DB8D8;
}
/* localdecomp:end func_L01_004D5DE8 */
