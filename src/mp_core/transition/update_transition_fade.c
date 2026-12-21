#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*net_app_handlers[16])(void *, s32, s32, void *);
extern void (*mp_pre_draw_callbacks[])(s32);
extern void (*mp_post_draw_callbacks[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start mp_update_transition_fade */
extern f32 mp_transition_fade_opacity;
/* mp_update_transition_fade: Compute black opacity for the given frame of a sequence. Fade in
   over the opening frames and back out over the closing frames. */
void mp_update_transition_fade(s32 frame, s32 duration, s32 fadeInFrames, s32 fadeOutFrames) {
  duration = duration - 1;
  if (frame <= 0 || frame >= duration) {
    mp_transition_fade_opacity = 0.0f;
  } else if (fadeInFrames >= frame) {
    mp_transition_fade_opacity = (f32)frame / (f32)fadeInFrames;
  } else if (duration - fadeOutFrames < frame) {
    mp_transition_fade_opacity = (f32)(duration - frame) / (f32)fadeOutFrames;
  } else {
    mp_transition_fade_opacity = 1.0f;
  }
  mp_transition_fade_opacity = 1.0f - mp_transition_fade_opacity;
}
/* localdecomp:end mp_update_transition_fade */

/* localdecomp:start mp_set_transition_fade */
extern f32 mp_transition_fade_opacity;
/* mp_set_transition_fade: Set the black overlay opacity. Zero leaves the scene visible and one
   covers it completely. */
void mp_set_transition_fade(f32 opacity) {
    mp_transition_fade_opacity = opacity;
}
/* localdecomp:end mp_set_transition_fade */
