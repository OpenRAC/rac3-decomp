#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_find_hud_key */
typedef struct HudKey {
    u16 key;
    u8 reserved[6];
} HudKey;
extern HudKey *mp_hud_keys_002847D8[];
/* mp_find_hud_key: Scan eight-byte records for key or the 0xFFFF terminator. Return the
   stopping index up to 1023, otherwise -1. */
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
typedef struct { u8 p0[0x14]; s32 paletteEnds[8]; s32 imageEnds[16]; s32 bases[1]; } HudGroups;
typedef struct { u32 address; u32 metadata; } HudAsset;
extern HudGroups *mp_hud_groups_00284840[];
extern HudAsset *mp_hud_images_00284840[];
extern HudAsset *mp_hud_palettes_00284840[];
/* mp_relocate_hud_group: Relocate the palettes and images of group once. Align base to 16 bytes
   and clear the unresolved bit before adding it to each offset. */
void mp_relocate_hud_group(s32 group, s32 base) {
    s32 first;
    s32 index;
    s32 end;
    if (mp_hud_groups_00284840[0]->bases[group] == 0) {
        base = (base + 0xF) & 0xFFFFFFF0;
        mp_hud_groups_00284840[0]->bases[group] = base;
        first = (group != 0) ? mp_hud_groups_00284840[0]->paletteEnds[group - 1] : 0;
        end = mp_hud_groups_00284840[0]->paletteEnds[group];
        for (index = first; index < end; index++) {
            mp_hud_palettes_00284840[0][index].address &= 0x7FFFFFFF;
            mp_hud_palettes_00284840[0][index].address += base;
        }
        first = (group != 0) ? mp_hud_groups_00284840[0]->imageEnds[group - 1] : 0;
        end = mp_hud_groups_00284840[0]->imageEnds[group];
        for (index = first; index < end; index++) {
            mp_hud_images_00284840[0][index].address &= 0x7FFFFFFF;
            mp_hud_images_00284840[0][index].address += base;
        }
    }
}
/* localdecomp:end mp_relocate_hud_group */

LINKER_REMNANT("asm/mp_core/remnants", func_002849A0);

/* localdecomp:start mp_hud_texels_remaining */
extern u32 mp_hud_upload_end;
/* mp_hud_texels_remaining: Return the number of four-byte texels left below the 0x1D0000 HUD
   limit, clamped to zero. */
u32 mp_hud_texels_remaining(void) {
    u32 address = mp_hud_upload_end;
    u32 available = 0;
    if (address <= 0x1CFFFF) available = (0x1D0000 - address) >> 2;
    return available;
}
/* localdecomp:end mp_hud_texels_remaining */
