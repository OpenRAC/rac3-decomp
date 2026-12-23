#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad0[0x24];
    s32 x24;
    u8 pad28[0x90 - 0x28];
} HudWidgetSlot;

/* localdecomp:start func_L01_0041BFE8 */
extern HudWidgetSlot hud_widget_slots_level[];
extern s32 D_L01_001DFD00;
extern s32 D_L01_001DFD04;
extern u8 *D_L01_001DFD78;
extern u8 *D_L01_001DFD7C;
extern u8 *D_L01_001DFD80;
extern s32 D_L01_001DFD84;
extern s32 D_L01_001DFD8C;
extern s32 D_L01_001DFD90;
extern s32 D_L01_001DFD94;
extern s32 D_L01_001DFD98;
extern s32 D_L01_001DFD9C;
extern char D_L01_001D68A8[];
extern void front_hud_widget_set(s32, s32, s32, s32, s32, s32, s32);
extern s32 hud_heap_alloc(s32, s32, char *, s32);
extern void zero_qwords(void *, s32);
extern void fill_words(void *, s32, s32);
extern void quick_select_fill_slots(s32);

/* Sets up the HUD: resets the 13 widget slots, allocates three work buffers on first use, clears
   them and fills quick-select ring 0. */
void hud_widgets_init(void)
{
    int *entry = (int *)hud_widget_slots_level;
    int *fields;
    int i = 0;

    D_L01_001DFD00 = 0;
    D_L01_001DFD04 = 0;
    do {
        fields = entry + 9;
        fields[16] = -1;
        fields[-1] = 0x10000;
        front_hud_widget_set(i, 0xffff, 0, 0, 0, 0, 1);
        i++;
        fields[22] = 0;
        fields[18] = -6;
        fields[-8] = 0;
        fields[0] = 0;
        entry = fields + 27;
    } while (i < 13);
    if (D_L01_001DFD78 == 0) {
        char *file = D_L01_001D68A8;
        D_L01_001DFD78 = (u8 *)hud_heap_alloc(0, 0, file, 0x17E);
        D_L01_001DFD84 = hud_heap_alloc(0, 0, file, 0x17F);
        D_L01_001DFD8C = hud_heap_alloc(0, 0, file, 0x180);
    }
    D_L01_001DFD7C = D_L01_001DFD78;
    D_L01_001DFD80 = D_L01_001DFD78;
    if (D_L01_001DFD78 != 0) {
        zero_qwords(D_L01_001DFD78, 0);
        D_L01_001DFD90 = 0;
        D_L01_001DFD94 = 0;
        D_L01_001DFD98 = D_L01_001DFD8C;
        D_L01_001DFD9C = D_L01_001DFD8C;
        fill_words((void *)D_L01_001DFD8C, 0, 0);
    }
    D_L01_001DFD78[0x20] = 0xFF;
    quick_select_fill_slots(0);
}
/* localdecomp:end func_L01_0041BFE8 */

/* localdecomp:start func_L01_0041C170 */
extern u8 *hud_bank_header;
extern s32 hud_bank0_size[];
#define D_L01_001DFD40 (D_L01_001DFD40[0])
extern s32 hud_bank2_size[];
#define D_L01_001DFD48 (D_L01_001DFD48[0])
extern s32 hud_bank3_size[];
#define D_L01_001DFD4C (D_L01_001DFD4C[0])
extern s32 hud_bank4_size[];
#define D_L01_001DFD50 (D_L01_001DFD50[0])

extern void stash_read(void *, s32, s32, s32, s32);
extern void wad_decompress(void *, u8 *);
extern void hud_link_bank(s32, u8 *);

/* Reads the stashed HUD banks into buffer, unpacks each to dest one after another and links it.
   mode picks the optional ones: bank 3 for 0 or 2, bank 4 for 1 or 2. */
void func_L01_0041C170(s32 mode, u8 *dest, void *buffer) {
    if (*(s32 *)(hud_bank_header + 84) != 0) {
        s32 size = *(s32 *)(hud_bank_header + 84);
        stash_read(buffer, *(s32 *)(hud_bank_header + 148), 0, hud_bank0_size / 16, 0);
        wad_decompress(buffer, dest);
        hud_link_bank(0, dest);
        dest += size;
    }
    if (*(s32 *)(hud_bank_header + 92) != 0) {
        s32 size = *(s32 *)(hud_bank_header + 92);
        stash_read(buffer, *(s32 *)(hud_bank_header + 156), 0, hud_bank2_size / 16, 0);
        wad_decompress(buffer, dest);
        hud_link_bank(2, dest);
        dest += size;
    }
    if (mode == 0 || mode == 2) {
        if (*(s32 *)(hud_bank_header + 96) != 0) {
            s32 size = *(s32 *)(hud_bank_header + 96);
            stash_read(buffer, *(s32 *)(hud_bank_header + 160), 0, hud_bank3_size / 16, 0);
            wad_decompress(buffer, dest);
            hud_link_bank(3, dest);
            dest += size;
        }
    }
    if ((u32)(mode - 1) < 2) {
        u8 *banks = *(u8 * volatile *)&hud_bank_header;
        if (*(s32 *)(banks + 100) != 0) {
            stash_read(buffer, *(s32 *)(banks + 164), 0, hud_bank4_size / 16, 0);
            wad_decompress(buffer, dest);
            hud_link_bank(4, dest);
        }
    }
}
/* localdecomp:end func_L01_0041C170 */
