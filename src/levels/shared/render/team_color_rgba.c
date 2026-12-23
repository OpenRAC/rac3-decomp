#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0066C788 */
typedef struct { u8 v[1]; } TeamColourByte;
extern TeamColourByte team_colour_table_mp;
extern TeamColourByte team_colour_table_green_mp;
extern TeamColourByte team_colour_table_blue_mp;
__asm__(".extern D_L39_002462A9, 16");
__asm__(".extern D_L39_002462AA, 16");

/* Returns color i of the 3-byte team color table as a packed word with alpha 0x80. */
u32 team_color_rgba(s32 team) {
    s32 offset = team * 3;
    return 0x80000000 | (team_colour_table_blue_mp.v[offset] << 16) | (team_colour_table_green_mp.v[offset] << 8) | team_colour_table_mp.v[offset];
}
/* localdecomp:end func_L39_0066C788 */
