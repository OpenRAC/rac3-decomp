#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

typedef struct {
    u8 pad0[0x1C];
    u8 *object;
} Entry_L39_005726D0;

/* localdecomp:start func_L39_005726D0 */
extern Entry_L39_005726D0 *level_cameras_mp_us;
extern u8 *func_L39_00577EE8(s32, s32);

/* Looks up an object with func_L39_00577EE8(0, 0x21) and sets field 0x46 of its table item to 30. */
void camera_match_start_fade_out_mp_us(void) {
    u8 *object = func_L39_00577EE8(0, 0x21);
    s32 index = *(s16 *)(object + 0x84);
    u8 *item = level_cameras_mp_us[index].object;
    *(s16 *)(item + 0x46) = 30;
}
/* localdecomp:end func_L39_005726D0 */
