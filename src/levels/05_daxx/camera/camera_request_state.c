#include "common.h"

/* localdecomp:start func_L05_003E63C0 */
typedef int u128_t __attribute__((mode(TI)));

typedef struct Sub_003E63C0 {
    u8 pad00[0x10];
    f32 pos[4];
} Sub_003E63C0;

typedef struct Slot_003E63C0 {
    u8 pad00[0x50];
    char *camera;
    u8 pad54[0x180 - 0x54];
    Sub_003E63C0 sub;
    u8 pad1A0[0x460 - 0x1A0];
} Slot_003E63C0;

extern Slot_003E63C0 D_L05_001E2700[];
extern void func_L01_003F5FC0(void *, void *, void *);

/* Requests a new camera state for one view. State 2 just records arg; state 3 also copies the
   view's point and stores its spherical coordinates relative to the view named at camera +0x94. */
void func_L05_003E63C0(int view_index, int state, void *arg)
{
    Slot_003E63C0 *view = &D_L05_001E2700[view_index];
    char *camera = view->camera;
    char *camera_data = *(char **)(camera + 0x70);
    char *blend = camera_data + 0xE0;
    *(u8 *)(camera + 0x88) = state;
    if (state == 2) {
        *(void **)(blend + 4) = arg;
        *(void **)(camera_data + 0xE0) = arg;
    } else if (state == 3) {
        Sub_003E63C0 *view_sub;
        *(u128_t *)(camera_data + 0x110) = *(u128_t *)D_L05_001E2700[view_index].sub.pos;
        view_sub = &D_L05_001E2700[view_index].sub;
        func_L01_003F5FC0(camera_data + 0xFC, &D_L05_001E2700[*(int *)(camera + 0x94)], view_sub->pos);
        *(void **)(blend + 4) = arg;
        *(void **)(camera_data + 0xE0) = arg;
    }
}
/* localdecomp:end func_L05_003E63C0 */
