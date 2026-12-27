#include "common.h"
#include "structs/globals_gameplay.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_find_hud_key */
typedef struct HudKey {
    u16 key;
    u8 reserved[6];
} HudKey;
extern HudKey *mp_hud_keys_002847D8[];
/*
 * Scan eight-byte records for key or the 0xFFFF terminator. Return the stopping index up to 1023,
 * otherwise -1.
 */
s32 mp_find_hud_key(s32 key) {
    HudKey *entry = *mp_hud_keys_002847D8;
    s32 index = 0;
    if (entry->key != 0xFFFF && entry->key != key) {
        HudKey *cursor = entry;
        s32 current;
        for (;;) {
            cursor++;
            current = cursor->key;
            index++;
            if (current == 0xFFFF || current == key) break;
        }
    }
    return index <= 0x3FF ? index : -1;
}
/* localdecomp:end mp_find_hud_key */

LINKER_REMNANT("asm/mp_core/remnants", func_00284830);

/* localdecomp:start mp_relocate_hud_group */
extern struct MpHudGroups *mp_hud_groups_00284840[];
extern struct MpHudImages *mp_hud_images_00284840[];
extern struct MpHudImages *mp_hud_palettes_00284840[];
/*
 * Relocate the palettes and images of group once. Align base to 16 bytes and clear the unresolved
 * bit before adding it to each offset.
 */
void mp_relocate_hud_group(s32 group, s32 base) {
    s32 first;
    s32 index;
    s32 end;
    if (mp_hud_groups_00284840[0]->bases[group] == 0) {
        base = (base + 0xF) & 0xFFFFFFF0;
        mp_hud_groups_00284840[0]->bases[group] = base;
        first = (group != 0) ? mp_hud_groups_00284840[0]->palette_ends[group - 1] : 0;
        end = mp_hud_groups_00284840[0]->palette_ends[group];
        for (index = first; index < end; index++) {
            *(u32 *)&mp_hud_palettes_00284840[0][index].address &= 0x7FFFFFFF;
            mp_hud_palettes_00284840[0][index].address += base;
        }
        first = (group != 0) ? mp_hud_groups_00284840[0]->image_ends[group - 1] : 0;
        end = mp_hud_groups_00284840[0]->image_ends[group];
        for (index = first; index < end; index++) {
            *(u32 *)&mp_hud_images_00284840[0][index].address &= 0x7FFFFFFF;
            mp_hud_images_00284840[0][index].address += base;
        }
    }
}
/* localdecomp:end mp_relocate_hud_group */

LINKER_REMNANT("asm/mp_core/remnants", func_002849A0);

/* localdecomp:start mp_hud_texels_remaining */
extern u32 mp_hud_upload_end;
/* Return the number of four-byte texels left below the 0x1D0000 HUD limit, clamped to zero. */
u32 mp_hud_texels_remaining(void) {
    u32 address = mp_hud_upload_end;
    u32 available = 0;
    if (address <= 0x1CFFFF) available = (0x1D0000 - address) >> 2;
    return available;
}
/* localdecomp:end mp_hud_texels_remaining */
