#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_004CE670 */
extern s32 text_get(s32);
extern s32 libc_sprintf(char *, char *, ...);
extern void hud_l01_label_show(u8 *, s32, s32, f32, f32);

typedef struct {
    /* 0x0000 */ u8 pad_00[0x4614];
    /* 0x4614 */ f32 *unk_4614;
} HudLabelShowTextIdHud;


/* prints a localised format string into a label's text buffer (label + 0x88) */
static __inline__ void setTextf_004CE670(u8 *label, s32 id, s32 arg) {
    libc_sprintf((char *)label + 0x88, (char *)text_get(id), arg);
}

/* Shows HUD text label i with localized string id formatted with arg, for color frames (100 when
   -1). */
void hud_label_show_text_id(u8 *hud, s32 i, s32 text_id, s32 arg, s32 frames) {
    if (frames == -1) {
        frames = 0x64;
    }
    setTextf_004CE670(hud + (i * 0x230 + 0x4610), text_id, arg);
    hud_l01_label_show(hud + (i * 0x230 + 0x4610), 1, frames, 255.0f, 135.0f);
}
/* localdecomp:end func_L01_004CE670 */

/* localdecomp:start func_L01_004CE720 */
/* Returns whether HUD text label i is still visible. */
s32 hud_label_visible(u8 *hud, s32 index) {
    return 0.0f < *((HudLabelShowTextIdHud *)(hud + index * 0x230))->unk_4614;
}
/* localdecomp:end func_L01_004CE720 */

/* localdecomp:start func_L01_004CE758 */
extern char *str_copy_n(char *, char *, s32);
extern void hud_label_show_lines(void *, s32, s32, f32, f32);

/* copies a string into a label's text buffer (label + 0x88, 0xFE bytes) */
static __inline__ void setText_004CE758(u8 *label, char *src) {
    str_copy_n((char *)label + 0x88, src, 0xFE);
}

/* Shows HUD text label i with a copy of the given string, for color frames (150 when -1). */
void hud_label_show_string(u8 *hud, s32 i, char *text, s32 frames) {
    if (frames == -1) {
        frames = 0x96;
    }
    setText_004CE758(hud + (i * 0x230 + 0x4610), text);
    hud_label_show_lines(hud + (i * 0x230 + 0x4610), 1, frames, 255.0f, 135.0f);
}
/* localdecomp:end func_L01_004CE758 */

/* localdecomp:start func_L01_004CE7E8 */
/* Empty; does nothing. */
void func_L01_004CE7E8(void) {

}
/* localdecomp:end func_L01_004CE7E8 */
