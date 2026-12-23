#include "common.h"

typedef struct Obj_004CE458 Obj_004CE458;
typedef struct {
    u8 pad[8];
    void (*fn8)(Obj_004CE458 *);
} Vt_004CE458;
struct Obj_004CE458 {
    u8 pad[36];
    Vt_004CE458 *vt;
    u8 pad2[20];
};

/* localdecomp:start func_L01_004D23E8 */
extern void func_L01_004D2470(void *p, s32 i);
extern s32 D_001D545C[];
extern void func_L01_004D0E90(u8 *, s32);
extern void func_003ACBC0(u8 *);

/* Unless the level number is -2, updates the player's part of the HUD (one player here) and its
   message box, then the message box at +0x4ED0 of the HUD. */
void func_L01_004D23E8(u8 *hud) {
    s32 i;

    if (D_001D545C[0] != -2) {
        for (i = 0; i < 1; i++) {
            func_L01_004D0E90(hud + 6304 + i * 2896, i);
            ((void (*)(u8 *, s32))func_L01_004D2470)(hud, i);
        }
        func_003ACBC0(hud + 20176);
    }
}
/* localdecomp:end func_L01_004D23E8 */

/* localdecomp:start func_L01_004D2470 */
extern void func_003ACBC0(u8 *);
/* Updates player i's message box (0x230 bytes each from +0x4610 of the HUD). */
void func_L01_004D2470(void *hud, s32 player) {
    func_003ACBC0((u8 *)hud + 17936 + player * 560);
}
/* localdecomp:end func_L01_004D2470 */

/* localdecomp:start func_L01_004D2498 */
extern void func_003AD278(u8 *);
/* Draws player i's message box (0x230 bytes each from +0x4610 of the HUD). */
void func_L01_004D2498(u8 *hud, s32 player) {
    func_003AD278(hud + (player * 0x230 + 0x4610));
}
/* localdecomp:end func_L01_004D2498 */
