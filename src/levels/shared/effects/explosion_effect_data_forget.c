#include "common.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_003119D8 */
extern s32 D_L01_001DC6A8_003119D8;

/* Clears D_L01_001DC6A8. */
void explosion_effect_data_clear(void) { D_L01_001DC6A8_003119D8 = 0; }
/* localdecomp:end func_L01_003119D8 */

/* localdecomp:start func_L01_003119E0 */
extern s32 explosion_effect_data[];
extern s32 D_L01_001DC6A8;

/* Forgets the explosion effect's shared data by clearing its pointer and D_L01_001DC6A8. */
void explosion_effect_data_forget(void) {
    explosion_effect_data[0] = 0;
    D_L01_001DC6A8 = 0;
}
/* localdecomp:end func_L01_003119E0 */
