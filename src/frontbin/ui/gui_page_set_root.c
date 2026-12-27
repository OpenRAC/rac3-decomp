#include "common.h"
#include "names/frontbin.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3E58A8.c's earlier functions */
extern s32 gui_page_find_element();
extern s32 gui_object_release();

extern s32 gui_element_type_id[];
extern void gui_object_add_ref();
/* localdecomp:start func_003E5CE8 */

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ s32 unk_10;
} GuiPageSetRootElement;

/* Puts the element with id a2 into empty root slot a1 (below 35) of the page and takes a
   reference, if the element passes the type test against `gui_element_type_id`. Returns 1 on success. */
s32 gui_page_set_root(s32 *page, u32 slot, s32 id) {
    s32 *entry;
    s32 *element;
    s32 *root;
    if (slot < 0x23) {
        if (((s32 *)(*page))[slot + 20] == 0) {
            element = (s32 *)gui_page_find_element(page, id);
            if (element != 0 && ((s32 (*)())(((GuiPageSetRootElement *)element[2])->unk_10))(element, gui_element_type_id[0]) != 0) root = element; else root = 0;
            if (root != 0) {
                entry = (s32 *)(slot * 4 + *page); entry += 0x14;
                if (*entry != 0) gui_object_release(*entry);
                *entry = (s32)root;
                gui_object_add_ref(root);
                return 1;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}
/* localdecomp:end func_003E5CE8 */
