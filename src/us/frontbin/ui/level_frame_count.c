#include "common.h"
#include "names/us/frontbin.h"
#include "structs/frontbin_records.h"
#include "vu0.h"
#include "structs/hero.h"
#include "structs/ui_types.h"

/*
 * NTSC-U version of `level_frame_count_update` in src/frontbin/ui/hud_health_update.c: (frontbin):
 * 750 -> 900.
 */

extern void level_frame_count_update(void);

typedef struct {
    /* 0x00 */ u8 pad[0x20];
    /* 0x20 */ u8 unk_20;
} LevelFrameCountHudHealthItemFlags;
extern u8 *D_001D52FC_003E55B8;
extern s32 D_U_001D9608_003E55B8;
extern s32 D_001D4C38_gp_003E55B8;
extern s32 D_001D4C38_003E55B8;
extern s32 D_001D545C_003E55B8;
extern s32 D_U_001D9D80_003E55B8;
extern s32 D_U_001D5BC4_003E55B8;
extern s32 D_U_001DA600_003E55B8;
extern s32 D_U_001D9140_003E55B8;
extern s32 D_001A91E8_003E55B8[];
__asm__(".extern D_001D52FC_003E55B8, 16");
__asm__(".extern D_U_001D9D80_003E55B8, 16");
__asm__(".extern D_001D4C38_003E55B8, 16");
__asm__(".extern D_U_001D5BC4_003E55B8, 16");
__asm__(".extern D_U_001DA600_003E55B8, 16");
__asm__(".extern D_U_001D9140_003E55B8, 16");
__asm__(".extern D_U_001D9608_003E55B8, 4");
__asm__(".extern D_001D4C38_gp_003E55B8, 4");
__asm__(".extern D_001D545C_003E55B8, 4");
/* localdecomp:start func_U_003E0068 */
void level_frame_count_update(void) {
    struct LevelFrameCountRecord2 *o = D_001D52FC_003E55B8;
    s32 *c;
    if (o->unk_1A0 != 0) {
        D_U_001D9608_003E55B8 = 0;
    } else if (o->unk_108 != 0.0f) {
        D_U_001D9608_003E55B8 = 0;
    } else if (o->unk_10C != 0.0f) {
        D_U_001D9608_003E55B8 = 0;
    } else if (o->unk_100 != 0.0f) {
        D_U_001D9608_003E55B8 = 0;
    } else if (o->unk_104 != 0.0f) {
        D_U_001D9608_003E55B8 = 0;
    } else {
        D_U_001D9608_003E55B8 = D_U_001D9608_003E55B8 + 1;
    }
    D_U_001D9D80_003E55B8 += 1;
    D_001D4C38_gp_003E55B8 = D_001D4C38_003E55B8 + 1;
    if (D_U_001D5BC4_003E55B8 != 0 && D_U_001D9608_003E55B8 < 0x384) {
        c = &D_001A91E8_003E55B8[D_001D545C_003E55B8];
        *c += 1;
    }
    if (D_U_001DA600_003E55B8 != D_001D4C38_003E55B8 - 1) {
        D_U_001D9140_003E55B8 = -1;
    }
}
/* localdecomp:end func_U_003E0068 */
TEXT_PADDING(2);
