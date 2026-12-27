#include "common.h"
#include "structs/globals_gameplay.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_hud_frame_index */
extern struct MpHudKeys *mp_hud_keys[];
s32 mp_find_hud_key(s32);
typedef struct {
    /* 0x00 */ s16 palette;
    /* 0x02 */ s16 image;
} HudFrame;
extern u8 mp_hud_lookup_failed;
extern HudFrame *mp_hud_frame_refs[];
extern struct MpHudImages *mp_hud_images[];
extern struct MpHudImages *mp_hud_palettes[];
/*
 * Look up the frame of the animation selected by key. Return its index if both image and palette
 * have been relocated, otherwise zero.
 */
s32 mp_hud_frame_index(s32 key, s32 frame) {
    s32 lookup;
    s32 index;
    u32 unusedMask;
    struct MpHudKeys *animation;
    HudFrame *reference;
    if (mp_hud_lookup_failed == 0) {
        lookup = mp_find_hud_key(key);
        mp_hud_lookup_failed = (u32)lookup >> 31;
        animation = (struct MpHudKeys *)((lookup << 3) + (s32)mp_hud_keys[0]);
        if (animation->key != 0xFFFF && frame < animation->frame_count) {
            index = animation->first_frame + frame;
            reference = (HudFrame *)((index << 2) + (s32)mp_hud_frame_refs[0]);
            if (((s32)mp_hud_palettes[0][reference->palette].address & 0x80000000) == 0) {
                return ((s32)mp_hud_images[0][reference->image].address & 0x80000000) ? 0 : index;
            }
        }
    }
    return 0;
}
/* localdecomp:end mp_hud_frame_index */
