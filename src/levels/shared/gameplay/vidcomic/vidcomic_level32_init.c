#include "common.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L30_003595C0 */
typedef struct {
    /* 0x00 */ char unk_00[0xA0];
    /* 0xA0 */ s32 unk_A0;
    /* 0xA4 */ char unk_A4[0x18];
    /* 0xBC */ s32 unk_BC;
    /* 0xC0 */ char unk_C0[0x14];
    /* 0xD4 */ s32 unk_D4;
} VidcomicLevel32InitVars;
typedef struct {
    /* 0x00 */ char unk_00[0x68];
    /* 0x68 */ VidcomicLevel32InitVars *unk_68;
} VidcomicLevel32Controller;
extern s32 vidcomic_counted_enemy_count[] __attribute__((section(".sdata")));
extern u8 scene_seen_bits_1[]; __asm__(".extern D_00142BC4, 16");
extern u8 popup_queue[];
extern s32 popup_queue_push(void *, s32);
extern s32 popup_queue_show_next(void *);
/* Level 32 start-up: resets the level's event state, then plays the level's opening scene unless
   its seen bit is already set, and marks the controller as waiting for it. */
void vidcomic_level32_init(VidcomicLevel32Controller *controller) {
    VidcomicLevel32InitVars *vars = controller->unk_68;
    unsigned long seen_bits;
    vidcomic_counted_enemy_count[0] = 0;
    vars->unk_BC = -1;
    vars->unk_A0 = 0;
    seen_bits = scene_seen_bits_1[0];
    if ((seen_bits >> 7) == 0) {
        popup_queue_push(popup_queue, 0x27);
        popup_queue_show_next(popup_queue);
        vars->unk_D4 = 1;
    }
}
/* localdecomp:end func_L30_003595C0 */
