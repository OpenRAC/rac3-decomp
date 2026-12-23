#include "common.h"

/* localdecomp:start func_L39_005D7C18 */
typedef struct {
    char pad0[0x20C];
    s32 *tbl;
} S_005D7C18;
extern s32 D_L39_00352B34[];
extern S_005D7C18 D_L39_00352940;

/* Returns the match HUD's node-marker layout: the marker count, the first y position, marker
   height and spacing for that count, and how many of the eight entries of the match table belong
   to team 0 and to team 1. */
void func_L39_005D7C18(s32 *node_count, f32 *first_y, f32 *height, f32 *spacing, s32 *team0_count, s32 *team1_count) {
    s32 i;
    s32 owner;
    s32 count;
    S_005D7C18 *match;
    s32 *owners;

    count = D_L39_00352B34[0];
    *node_count = count;
    switch (count) {
    case 4:
        *first_y = -0.144f;
        *height = 0.06f;
        *spacing = 0.0718f;
        break;
    case 5:
        *first_y = -0.151f;
        *height = 0.046f;
        *spacing = 0.057f;
        break;
    case 6:
        *first_y = -0.154f;
        *height = 0.0376f;
        *spacing = 0.047f;
        break;
    default:
        *first_y = -0.159f;
        *height = 0.03f;
        *spacing = 0.041f;
        break;
    }
    *team0_count = 0;
    *team1_count = 0;
    match = &D_L39_00352940;
    for (i = 0; i < 8; i++) {
        owners = match->tbl + 42;
        owner = owners[i];
        if (owner == 0) {
            *team0_count += 1;
        } else if (owner == 1) {
            *team1_count += 1;
        }
    }
}
/* localdecomp:end func_L39_005D7C18 */

/* localdecomp:start func_L39_005D7D80 */
extern s32 D_L39_0024C284;
__asm__(".extern D_L39_0024C284, 4");
extern s32 D_L39_0024C280_005D7D80;
__asm__(".extern D_L39_0024C280_005D7D80, 4");
extern s32 D_001D7F24_sda;
__asm__(".extern D_001D7F24_sda, 4");
extern s32 *D_L39_00241120;
extern s32 func_L01_00516AA0(s32, s32, s32);
extern s32 func_L01_00516470(s32, f32, f32);
extern s32 func_L01_00517538(s32, f32, f32);
extern s32 func_L01_005170B8(s32, s32);

typedef struct { u8 pad[0x1F4]; s32 w1F4; } V_005D7D80;

/* Draws the row of up to seven node markers: team 0's from the left, team 1's from the right and
   the unowned ones between, spaced to fit the node count. */
void func_L39_005D7D80(void) {
    s32 team0_count = 0;
    s32 team1_count = 0;
    s32 i;
    s32 v;
    s32 j;
    f32 x;
    f32 width;
    f32 first_x;
    s32 id;

    for (j = 0; j < 8; j++) {
        v = D_L39_00352940.tbl[42 + j];
        if (v == 0) {
            team0_count++;
        } else if (v == 1) {
            team1_count++;
        }
    }
    if (D_L39_0024C284 == 0) {
        D_L39_0024C284 = 1;
        D_L39_0024C280_005D7D80 = ((V_005D7D80 *)&D_L39_00352940)->w1F4;
    }
    width = 0.5f / (f32)(D_L39_0024C280_005D7D80 + (D_L39_0024C280_005D7D80 + 1));
    first_x = width * 1.5f + 0.25f;
    for (i = 0; i < D_L39_0024C280_005D7D80; i++) {
        long color;
        s32 unowned;
        id = i + 0x7001B;
        x = first_x + (f32)i * 2 * width;
        func_L01_00516AA0(id, 1, 1);
        func_L01_00516470(id, x, 0.5f);
        func_L01_00517538(id, width, 0.018f);
        unowned = D_L39_0024C280_005D7D80 - (team1_count + team0_count);
        if (i < team0_count) {
            color = 0x60FF0000;
        } else {
            color = i < team0_count + unowned ? D_001D7F24_sda : 0x600000FF;
        }
        func_L01_005170B8(id, color);
    }
    for (i = D_L39_0024C280_005D7D80; i < 7; i++) {
        func_L01_00516AA0(i + 0x7001B, 1, 0);
    }
    func_L01_00516470(0x70022, 0.5f, 0.5f);
    func_L01_00516AA0(0x70022, 1, 1);
    func_L01_005170B8(0x70022, 0x60000000);
    func_L01_00517538(0x70022, 0.48f, 0.02f);
    if (*D_L39_00241120 < 3) {
        func_L01_00516AA0(0x7001A, 1, 0);
    }
}
/* localdecomp:end func_L39_005D7D80 */
