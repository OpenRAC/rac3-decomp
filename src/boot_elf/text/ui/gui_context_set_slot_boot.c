#include "common.h"
#include "names/boot_elf.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3E5C60.c's earlier functions */
extern s32 gui_page_find_element();
extern s32 gui_object_release();

extern s32 gui_element_type_id[];
extern void gui_object_add_ref();
/* localdecomp:start func_003E60A0 */
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ s32 (*isA)(void *, s32);
} GuiTypedElementVtable;
typedef struct {
    /* 0x00 */ u8 pad[8];
    /* 0x08 */ GuiTypedElementVtable *vt;
} GuiTypedElement;
/* Puts the element with the given id into empty root slot number slot (under 35) of the context
   and takes a reference on it. Returns 0 if the slot is taken or there is no such element of the
   base element type. */
s32 gui_page_set_root(s32 *context_ref, u32 slot, s32 id) {
    s32 *entry;
    GuiTypedElement *found;
    GuiTypedElement *element;
    if (slot < 0x23) {
        if (((s32 *)(*context_ref))[slot + 20] == 0) {
            found = (GuiTypedElement *)gui_page_find_element(context_ref, id);
            if (found != 0 && found->vt->isA(found, gui_element_type_id[0]) != 0) element = found; else element = 0;
            if (element != 0) {
                entry = (s32 *)(slot * 4 + *context_ref); entry += 0x14;
                if (*entry != 0) gui_object_release(*entry);
                *entry = (s32)element;
                gui_object_add_ref(element);
                return 1;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}
/* localdecomp:end func_003E60A0 */
