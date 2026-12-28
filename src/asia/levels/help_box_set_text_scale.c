#include "common.h"

typedef struct {
    /* 0x00 */ u8 unk_00[0x48];
    /* 0x48 */ s32 text_scale_frames;
    /* 0x4C */ f32 text_scale;
} HelpBoxAsia;

extern HelpBoxAsia help_box_asia;

/* Draws the help box's text with SCALE for FRAMES frames. */
void help_box_set_text_scale(s32 frames, f32 scale) {
    help_box_asia.text_scale_frames = frames + 1;
    help_box_asia.text_scale = scale;
}
