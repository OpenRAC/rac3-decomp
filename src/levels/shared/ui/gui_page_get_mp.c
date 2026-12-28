#include "common.h"
#include "version.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0060EE98 */
/* from the frontbin copy `gui_page_get` */
extern u8 D_L39_002E54E0_0060EE98[];
extern s32 gui_pages_constructed_mp;
extern void gui_element_table_construct(void *);
extern void gui_pages_destruct(void);
extern void mp_atexit(void (*)(void));

/* Returns GUI page idx, constructing all five pages (empty root slots and element tables) and
   registering their exit handler on first use. */
void *gui_page_get_mp(s32 index) {
    u8 *page;
    s32 *slot;
    s32 n, j;
    if (gui_pages_constructed_mp == 0) {
        page = D_L39_002E54E0_0060EE98;
        n = 4;
        do {
            slot = (s32 *)(page + 0x50);
            for (j = 0x22; j != -1; j--) *slot++ = 0;
            gui_element_table_construct(page + 0x1C4);
            gui_element_table_construct(page + 0x21CC);
            page += GUI_CONTEXT_SIZE;
            n--;
        } while (n != -1);
        gui_pages_constructed_mp = 1;
        mp_atexit(gui_pages_destruct);
    }
    return D_L39_002E54E0_0060EE98 + index * GUI_CONTEXT_SIZE;
}
/* localdecomp:end func_L39_0060EE98 */
