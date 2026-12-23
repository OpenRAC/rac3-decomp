#include "common.h"
#include "names/levels/shared.h"

typedef struct HudWidget HudWidget;
typedef struct {
    u8 pad[8];
    void (*fn8)(HudWidget *);
} HudWidgetMethods;
struct HudWidget {
    u8 pad[36];
    HudWidgetMethods *vt;
    u8 pad2[20];
};

/* localdecomp:start func_L01_004D25D0 */
/* Returns the address of player b's block in the table at a (1560 bytes a block); the third
   argument is unused. */
s32 quick_select_player_block(s32 table, s32 player, s32 unused) {
    return table + player * 1560;
}
/* localdecomp:end func_L01_004D25D0 */
