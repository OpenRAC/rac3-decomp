#include "common.h"

/* localdecomp:start func_L09_00317798 */
s32 func_L01_00517918(s32);

/* Frees GUI slot 0x15, which holds the radar's elements. */
void func_L09_00317798(void) {
    func_L01_00517918(0x15);
}
/* localdecomp:end func_L09_00317798 */

/* localdecomp:start func_L09_003177B8 */
typedef struct Fn_003177B8 {
    u8 pad0[0x40];
    s32 (*f40)(void *);
    u8 pad44[4];
    s32 (*f48)(void *);
} Fn_003177B8;
extern u8 *D_L09_001E009C;
extern s32 D_001A71A4[];
extern s32 D_L09_001DFDB4[2];
extern s32 D_L09_001DF9DC;
extern u8 D_L09_001E1660[];
__asm__(".extern D_L09_001E009C, 16");
__asm__(".extern D_L09_001DFDB4, 16");
__asm__(".extern D_L09_001DF9DC, 16");
extern s32 func_L01_0043B568(s32, s32, s32);
extern void *func_003E6C08();
extern s32 func_L01_00515C78(void *, void *);
extern void func_L09_00317D00(void);

/* Queues the radar drawing (func_L09_00317D00) for this frame, if the interface of class 0x1ADD
   allows it for the linked moby and neither the game mode nor the flags it tests block it. */
void func_L09_003177B8(void *moby, void *pvars) {
    u8 *linked_moby = D_L09_001E009C + (*(s32 *)((u8 *)pvars + 0x60) << 8);
    Fn_003177B8 *iface = func_L01_0043B568(0x1ADD, 0, 0x68);
    if (iface->f48(linked_moby) == 0) return;
    if (iface->f40(linked_moby) == 0) return;
    if (D_001A71A4[0] == 0x74) return;
    if (D_001A71A4[0] == 0x65) return;
    if (D_L09_001DFDB4[1] != 0) return;
    if (D_L09_001DF9DC != 0) return;
    {
        void *gui_manager = D_L09_001E1660;
        if (*(s32 *)((u8 *)gui_manager + 0x4) == 0) {
            gui_manager = func_003E6C08();
        }
        func_L01_00515C78(gui_manager, func_L09_00317D00);
    }
}
/* localdecomp:end func_L09_003177B8 */
