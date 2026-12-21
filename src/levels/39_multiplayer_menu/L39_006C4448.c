#include "common.h"

/* localdecomp:start func_L39_006C4448 */
__asm__(".extern D_L39_00241640, 16");
__asm__(".extern D_L39_00241120, 16");


typedef struct {
    u8 pad[0xF0];
    void (*close)(void *);
} StagingWidgetMethods;

extern u8 *D_L39_00241640;
extern s32 *D_L39_00241120;
extern s32 D_L39_002404C0;

extern s32 func_L39_006C45C8(void *, s32, void **);
extern void func_L39_0059A638(void *);
extern void func_L39_00689A70(void);
extern void func_L39_006C4148(void *);
extern void func_0019BF20(void);
extern void func_0019BEB8(s32);
extern void func_0019CA28(s32);
extern void func_L39_0059A578(s32, s32);

/* mp_staging_start_match: (screen) Release staging resources, record recent players, shut down
 * menu voice and enter the selected map. */
void func_L39_006C4448(u8 *screen) {
    void *names;
    s32 i;
    s32 localPlayers;

    if (D_L39_00241640 == 0) {
        return;
    }
    for (i = 0; i < 8; i++) {
        if (func_L39_006C45C8(screen, i, &names) != 0) {
            func_L39_0059A638(names);
        }
    }
    (*(StagingWidgetMethods **)(screen + 0x60))->close(screen);
    func_L39_00689A70();
    func_L39_006C4148(screen);
    localPlayers = *(s16 *)(D_L39_00241640 + 0x17C);
    if (*D_L39_00241120 >= 2 && localPlayers <= 0x2D) {
        localPlayers += 10;
    }
    func_0019BF20();
    func_0019BEB8(0);
    if (*(s32 *)(D_L39_00241640 + 0x180) != 2) {
        func_0019CA28(0);
    }
    func_L39_0059A578(localPlayers, 0);
    D_L39_002404C0 = -1;
    {
        s32 j;
        s32 slot;
        for (j = 0; j < 32 && D_L39_00241640 != 0; j++) {
            D_L39_002404C0 ^= D_L39_00241640[j];
            for (slot = 7; slot >= 0; slot--) {
                if (D_L39_002404C0 & 1) {
                    D_L39_002404C0 = (D_L39_002404C0 >> 1) ^ 0xEDB88320;
                } else {
                    D_L39_002404C0 = D_L39_002404C0 >> 1;
                }
            }
        }
    }
}
/* localdecomp:end func_L39_006C4448 */
