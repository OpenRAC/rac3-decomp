#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/ui/screen_fade_update.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_save.h"
#include "structs/globals_system.h"
#include "structs/globals_ui.h"
#include "structs/hero.h"
#include "structs/sound.h"
#include "structs/system_types.h"
#include "structs/ui_types.h"
#include "structs/stream.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3BB3B8.c's earlier functions (tools/port_from_us.py) */
extern f32 transition_fade_opacity;
s32 play_movie(s32);

/* localdecomp:start func_003BE318 */
/* Sets the screen fade for a frame of a timed sequence: fully black outside it, ramping from
   black over the first fade_in frames and back to black over the last fade_out frames, and clear
   in between. */
void screen_fade_update(s32 frame, s32 length, s32 fade_in, s32 fade_out) {
  length = length - 1;
  if (frame <= 0 || frame >= length) {
    transition_fade_opacity = 0.0f;
  } else if (fade_in >= frame) {
    transition_fade_opacity = (f32)frame / (f32)fade_in;
  } else if (length - fade_out < frame) {
    transition_fade_opacity = (f32)(length - frame) / (f32)fade_out;
  } else {
    transition_fade_opacity = 1.0f;
  }
  transition_fade_opacity = 1.0f - transition_fade_opacity;
}
/* localdecomp:end func_003BE318 */

/* localdecomp:start func_003BE3C0 */
/* Sets the screen fade amount directly: 0 is clear, 1 is black. */
void screen_fade_set(f32 amount) {
    transition_fade_opacity = amount;
}
/* localdecomp:end func_003BE3C0 */
