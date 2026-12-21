#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_hud_frame_index */
typedef struct { u16 key; u16 frameCount; u16 firstFrame; u8 reserved6; u8 reserved7; } HudAnimation;
extern HudAnimation *mp_hud_keys[];
s32 mp_find_hud_key(s32);
typedef struct { s16 palette; s16 image; } HudFrame;
typedef struct { s32 address; s32 pad; } HudPage;
extern u8 mp_hud_lookup_failed;
extern HudFrame *mp_hud_frame_refs[];
extern HudPage *mp_hud_images[];
extern HudPage *mp_hud_palettes[];
/* mp_hud_frame_index: Look up the frame of the animation selected by key. Return its index if
   both image and palette have been relocated, otherwise zero. */
s32 mp_hud_frame_index(s32 key, s32 frame) {
    s32 lookup;
    s32 index;
    u32 unusedMask;
    HudAnimation *animation;
    HudFrame *reference;
    if (mp_hud_lookup_failed == 0) {
        lookup = mp_find_hud_key(key);
        mp_hud_lookup_failed = (u32)lookup >> 31;
        animation = (HudAnimation *)((lookup << 3) + (s32)mp_hud_keys[0]);
        if (animation->key != 0xFFFF && frame < animation->frameCount) {
            index = animation->firstFrame + frame;
            reference = (HudFrame *)((index << 2) + (s32)mp_hud_frame_refs[0]);
            if ((mp_hud_palettes[0][reference->palette].address & 0x80000000) == 0) {
                return (mp_hud_images[0][reference->image].address & 0x80000000) ? 0 : index;
            }
        }
    }
    return 0;
}
/* localdecomp:end mp_hud_frame_index */
