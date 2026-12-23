#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"

/* localdecomp:start func_L39_006CB260 */
typedef struct TipsWidget TipsWidget;
typedef struct {
    char _p0[0xD8];
    void (*setScrollOffset)(TipsWidget *, f32, f32);
} TipsWidgetMethods;
struct TipsWidget {
    char _p0[0x60];
    TipsWidgetMethods *methods;
};
typedef struct {
    char _p0[0x114];
    TipsWidget *list;
    char _p1[0x2B4 - 0x118];
    f32 scrollOffset;
} TipsListData;
extern f32 D_001DE300_sda;
__asm__(".extern D_001DE300_sda, 4");
extern void mp_tips_refresh(void *);
extern s32 mp_menu_input(void *, s32);
extern void approach_float(f32 *, f32, f32);

/* mp_tips_input: (screen, event) Refresh tips and ease the vertical text offset toward its
 * upper or lower bound on Up or Down. Return 1 for a handled event, 0 otherwise. */
s32 mp_tips_input(TipsListData *screen, s32 event) {
    mp_tips_refresh(screen);
    if (mp_menu_input(screen, event)) return 1;
    if (event == 1) {
        approach_float(&screen->scrollOffset, 0.0f, 0.03f);
        screen->list->methods->setScrollOffset(screen->list, 0.0f, screen->scrollOffset);
        return 1;
    }
    if (event == 2) {
        approach_float(&screen->scrollOffset, D_001DE300_sda, 0.03f);
        screen->list->methods->setScrollOffset(screen->list, 0.0f, screen->scrollOffset);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_006CB260 */
