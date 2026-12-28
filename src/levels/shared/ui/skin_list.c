#include "common.h"
#include "version.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/skin_list.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"


/* declared by functions of L01_004BA278.c, which this file was cut from */
extern struct VendorScreen vendor_screen[];
extern u8 vendor_purchase_made;

/* localdecomp:start func_L01_004BB140 */
typedef struct {
    s32 unk_00;
    s32 unk_04;
    s32 unk_08;
    s32 unk_0C;
} SkinListRow;
typedef struct {
    u8 pad0[320];
    SkinListRow items[96];
    s32 count;
} SkinList;
typedef struct {
    s32 unk_00;
    void *unk_04;
    s32 unk_08;
    s32 count;
    s32 unk_10;
    s32 unk_14;
} SkinListWidgetDesc;
extern struct SkinTable skin_table[];
extern SkinListWidgetDesc vendor_skin_list_widget_desc;
extern u8 D_L01_002F1900[];
extern u8 D_0014279F[];
extern s32 vendor_skin_worn;
extern f32 D_L01_001DABAC;
extern f32 D_L01_001DABB0;
extern f32 D_L01_001DABB4;
extern u8 D_L01_001DABB8;
extern f32 D_L01_001DABBC;
extern f32 D_L01_001DABC0;
extern f32 D_L01_001DABC4;
__asm__(".extern D_L01_001DABC8, 1");
__asm__(".extern D_L01_001DABCC, 4");
__asm__(".extern D_L01_001DABAC, 4");
__asm__(".extern D_L01_001DABB0, 4");
__asm__(".extern D_L01_001DABB4, 4");
__asm__(".extern D_L01_001DABB8, 1");
__asm__(".extern D_L01_001DABBC, 4");
__asm__(".extern D_L01_001DABC0, 4");
__asm__(".extern D_L01_001DABC4, 4");
extern u8 skin_get(void);
extern s32 skin_available(s32 a0);
extern void skin_unlock_forward(u32 a0);
extern s32 list_widget_get(s32);
extern s32 list_widget_release(s32);
extern void list_widget_setup(s32, SkinListWidgetDesc *);
extern void list_widget_set_highlight(s32, u8, f32, f32, f32, f32, f32);
extern void list_widget_set_rect(s32, f32, f32, f32, f32);
extern void vendor_skin_list_fill(void);

/* Builds the vendor's skin list from the skin table and sets up the list widget that
   shows it. Skins already unlocked cost 0, entries priced 0xFF are left out; returns the number
   of rows. */
s32 skin_list(void) {
    u32 i;
    u32 j;

    vendor_purchase_made = 0;
    (*(SkinList *)&vendor_screen).count = 0;
    vendor_skin_worn = skin_get();
    if (D_0014279F[0] != 0) {
        skin_table[6].unk_08 = 0;
        skin_unlock_forward(10);
    }
    for (i = 0; i < SKIN_COUNT; i++) {
        if (skin_available(skin_table[i].unk_0C) != 0) {
            skin_table[i].unk_08 = 0;
        }
    }
    for (j = 0; j < SKIN_COUNT; j++) {
        if (skin_table[j].unk_08 != 0xFF) {
            (*(SkinList *)&vendor_screen).items[(*(SkinList *)&vendor_screen).count].unk_08 = skin_table[j].unk_0C;
            (*(SkinList *)&vendor_screen).items[(*(SkinList *)&vendor_screen).count].unk_04 = skin_table[j].unk_08;
            (*(SkinList *)&vendor_screen).items[(*(SkinList *)&vendor_screen).count].unk_00 = 0;
            (*(SkinList *)&vendor_screen).items[(*(SkinList *)&vendor_screen).count].unk_0C = j;
            (*(SkinList *)&vendor_screen).count++;
        }
    }
    list_widget_release(list_widget_get(0));
    vendor_skin_list_widget_desc.unk_04 = D_L01_002F1900;
    vendor_skin_list_widget_desc.unk_00 = ASIA_OR(0x430, 0x320);
    vendor_skin_list_widget_desc.count = (*(SkinList *)&vendor_screen).count;
    list_widget_setup(list_widget_get(0), &vendor_skin_list_widget_desc);
    list_widget_set_highlight(list_widget_get(0), D_L01_001DABB8, D_L01_001DABAC, D_L01_001DABB0, D_L01_001DABB4, D_L01_001DABBC, D_L01_001DABC0);
    list_widget_set_rect(list_widget_get(0), 0.5f, 0.77f, D_L01_001DABC4, 0.12f);
    vendor_skin_list_fill();
    return (*(SkinList *)&vendor_screen).count;
}
/* localdecomp:end func_L01_004BB140 */
