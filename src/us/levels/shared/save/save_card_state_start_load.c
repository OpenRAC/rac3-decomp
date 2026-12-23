#include "common.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005A5920 (src/levels/shared/L39_005A5238.c) */
typedef struct MpCardJobCancelView {
    u8 pad_000[0x164];
    s32 f164;
    s32 f168;
} MpCardJobCancelView;
extern MpCardJobCancelView mp_memcard_block_us;
extern MpCardJobCancelView mp_memcard_block_us;
extern s32 D_L39_00240578;
extern s32 D_L39_00240578;
extern s32 D_L39_00240578;
extern int D_L39_00240578;
extern s32 D_L39_00240578;
extern s32 D_L39_00240578;
extern int D_L39_00240578;
extern s32 D_L39_00240578;
extern s32 D_001D7968_sda;

/* localdecomp:start func_L39_005A3CB0 */
__asm__(".extern D_001D795C_sda, 4");
__asm__(".extern D_001D7968_sda, 4");
extern void (*D_001D795C_sda)(void);
extern s32 D_001D7968_sda;
extern s32 D_L39_00240578;

typedef struct MpCardLoadStartView {
    u8 pad0[0x18];
    u16 f18;
    u8 pad1[0x148 - 0x1A];
    s32 f148;
    u8 pad2[0x15C - 0x14C];
    s32 f15C;
    u8 pad3[0x164 - 0x160];
    s32 f164;
} MpCardLoadStartView;

/* When the struct's mode at +0x15C is 2 and +0x164 is negative, runs and clears a stored callback,
 * copies a global into its field at +0x18, clears +0x148 and sets a global to 0x17. */
void save_card_state_start_load(void) {
    MpCardLoadStartView *p = (MpCardLoadStartView *)&mp_memcard_block_us;
    void (*fp)(void);

    if (p->f15C == 2 && p->f164 < 0) {
        fp = D_001D795C_sda;
        if (fp != 0) {
            fp();
            D_001D795C_sda = 0;
        }
        p->f18 = D_001D7968_sda;
        p->f148 = 0;
        D_L39_00240578 = 0x17;
    }
}
/* localdecomp:end func_L39_005A3CB0 */
