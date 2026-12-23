#include "common.h"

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
extern void func_L39_006CB348(void *);
extern s32 func_L39_0068AEF8(void *, s32);
extern void func_003C4138(f32 *, f32, f32);

/* mp_tips_input: (screen, event) Refresh tips and ease the vertical text offset toward its
 * upper or lower bound on Up or Down. Return 1 for a handled event, 0 otherwise. */
s32 func_L39_006CB260(TipsListData *screen, s32 event) {
    func_L39_006CB348(screen);
    if (func_L39_0068AEF8(screen, event)) return 1;
    if (event == 1) {
        func_003C4138(&screen->scrollOffset, 0.0f, 0.03f);
        screen->list->methods->setScrollOffset(screen->list, 0.0f, screen->scrollOffset);
        return 1;
    }
    if (event == 2) {
        func_003C4138(&screen->scrollOffset, D_001DE300_sda, 0.03f);
        screen->list->methods->setScrollOffset(screen->list, 0.0f, screen->scrollOffset);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L39_006CB260 */
