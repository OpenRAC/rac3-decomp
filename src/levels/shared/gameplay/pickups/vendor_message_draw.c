#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/pickups/vendor_message_draw.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"


/* declared by functions of L01_004BA278.c, which this file was cut from */

/* localdecomp:start func_L01_004BEA70 */
extern struct VendorScreen vendor_screen;
extern f32 vendor_y_scale;
extern s32 display_is_50hz __attribute__((section(".data")));
extern s32 vendor_common_remark_text_id;
extern s32 vendor_remark_text_ids[2];
extern void packet_set_scissor(s32, s32, s32, s32);
extern s32 libc_strlen(char *);
extern s32 rand_below(s32);
extern s32 text_get(s32);
extern void vendor_set_message(s32);
/* the colour word is a 64-bit argument: as a `long` its constant stays one `li` for the scheduler */
extern void vendor_draw_text(long, s32, s32, f32, f32, f32);
__asm__(".extern D_L01_001DAD60, 4");
__asm__(".extern D_L01_001DAD68, 8");

/* Draws the vendor's scrolling message line, advancing it each frame. When a message has
   scrolled past (outside the Ship Upgrades mode and the special vendor), queues a random vendor
   remark. */
void vendor_message_draw(void) {
    f32 scale;
    s32 base_y;
    s32 remark;
    s32 x;
    f32 text_x;
    f32 text_y;

    if (vendor_screen.unk_50 == 2) {
        base_y = 0x14;
        scale = 1.0f;
        packet_set_scissor(0x4B, 0x163, (s32)(vendor_y_scale * 19.0f + 0.5f), (s32)(vendor_y_scale * 36.0f + 0.5f));
    } else {
        base_y = 0x3C;
        scale = 1.5f;
        packet_set_scissor(0x50, 0x1B0, (s32)(vendor_y_scale * 56.0f + 0.5f), (s32)(vendor_y_scale * 100.0f + 0.5f));
    }
    if (libc_strlen((char *)vendor_screen.text) - vendor_screen.unk_64 / 20 > 0) {
        vendor_screen.unk_64 += 2;
    } else if (vendor_screen.slots[77].item_weapon_row_index == 0 && vendor_screen.unk_50 != 2) {
        remark = rand_below(12);
        if (remark >= 6) {
            vendor_set_message(text_get(vendor_common_remark_text_id));
        } else {
            vendor_set_message(text_get(vendor_remark_text_ids[remark]));
        }
    }
    text_x = (f32)-vendor_screen.unk_64;
    x = (s32)((f32)base_y * vendor_y_scale + 0.5f);
    if (display_is_50hz != 0) {
        text_y = (f32)(x - 2);
    } else {
        text_y = (f32)x;
    }
    vendor_draw_text(0xF0C070, vendor_screen.text, -1, text_x, text_y, scale);
}
/* localdecomp:end func_L01_004BEA70 */
