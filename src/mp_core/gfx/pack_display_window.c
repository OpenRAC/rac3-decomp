#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start mp_pack_display_window */
extern s32 mp_display_x[];
extern s32 mp_display_y[];
extern s32 mp_display_magh[];
extern s32 mp_display_magv[];
extern s32 mp_display_dw[];
extern s32 mp_display_dh[];
extern s32 mp_video_environment[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ unsigned long unk_18;
} MpVideoEnvironmentDataView;

/* Rebuild the GS DISPLAY register from the saved offsets, magnification and output dimensions. */
void mp_pack_display_window(void) {
    ((MpVideoEnvironmentDataView *)mp_video_environment[0])->unk_18 = mp_display_x[0] | ((long)mp_display_y[0] << 12) | ((long)mp_display_magh[0] << 23) | ((long)mp_display_magv[0] << 27) | ((long)mp_display_dw[0] << 32) | ((long)mp_display_dh[0] << 44);
}
/* localdecomp:end mp_pack_display_window */

LINKER_REMNANT("asm/mp_core/remnants", func_002834B8);
