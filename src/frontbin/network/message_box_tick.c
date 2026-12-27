#include "common.h"
#include "names/frontbin.h"
#include "structs/globals_ui.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3A6790.c's earlier functions (tools/port_from_us.py) */
void assert_fail(void *, s32, void *);
void assert_fail(void *, s32, void *);
extern u8 message_box_bracket_name[], message_box_top_name[];
extern char framed_message_format_split_icons_1_break[], framed_message_format_split_icons_2_breaks[], framed_message_format_joined_icons_1_break[], framed_message_format_joined_icons_2_breaks[], framed_message_format_icon_1_break[], framed_message_format_icon_2_breaks[], framed_message_format_text_only[];

/* localdecomp:start func_003ACBB8 */
/* Does nothing (the update for message boxes of kind 2). */
s32 message_box_update_kind2() {
}
/* localdecomp:end func_003ACBB8 */

/* localdecomp:start func_003ACBC0 */
extern s32 message_box_update(void *);

typedef struct {
    /* 0x000 */ u8 pad_00[0x4];
    /* 0x004 */ f32 *unk_04;
    /* 0x008 */ u8 pad_08[0x1A0];
    /* 0x1A8 */ s32 kind;
} MessageBoxTickBox;


/* Updates a visible message box according to its kind. */
void message_box_tick(MessageBoxTickBox *box) {
    s32 kind;

    if (*(box->unk_04) != 0.0f) {
        kind = (box->kind);
        switch (kind) {                          /* irregular */
        case 0:
            message_box_update(box);
            break;
        case 2:
            message_box_update_kind2(box);
            break;
        }
        message_box_post_update(box);
    }
}
/* localdecomp:end func_003ACBC0 */
