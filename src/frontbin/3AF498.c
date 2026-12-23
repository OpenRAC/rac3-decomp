#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void func_003AF660(void);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

typedef s32 (*FN_A9EF0)();
typedef struct { FN_A9EF0 a; s32 b; } E_A9EF0;
typedef struct { u8 pad[0x24DD0]; void (*cb24DD0)(); u8 padA[0x14]; FN_A9EF0 cb24DE8; u8 padB[4]; E_A9EF0 e1[4]; E_A9EF0 e2[3]; } P_A9EF0;
extern P_A9EF0 *D_001D5C78_003AF498;
extern s32 D_001D9EC0;
extern s32 D_001D5B94;
extern s32 func_003E13F0();
extern void func_003AF3A8();

/* localdecomp:start func_003AF498 */
/* from boot_elf's func_003AF850 */
/* Per-frame update of the GUI, skipped while D_001D9EC0 is set. The installed update hooks run
   first and any that returns nonzero suppresses the rest; otherwise the default update callback
   and the message box update run (in mode 4 of D_001D5B94 only when func_003E13F0 returns 7). */
void func_003AF498(void) {
    s32 handled, i, mode;
    if (D_001D9EC0 == 0) {
        if (D_001D5C78_003AF498 != 0) {
            if (D_001D5C78_003AF498->cb24DE8 != 0) {
                if (D_001D5C78_003AF498->cb24DE8() != 0) return;
            }
            handled = 0;
            for (i = 0; i < 4; i++) {
                if (D_001D5C78_003AF498->e1[i].a != 0) {
                    E_A9EF0 *hook = (E_A9EF0 *)(i * 8 + (s32)D_001D5C78_003AF498 + 0x24DF0);
                    handled |= hook->a();
                }
            }
            if (handled != 0) return;
            for (i = 0; i < 3; i++) {
                if (D_001D5C78_003AF498->e2[i].a != 0) {
                    E_A9EF0 *late_hook = (E_A9EF0 *)(i * 8 + (s32)D_001D5C78_003AF498 + 0x24E10);
                    handled |= late_hook->a();
                }
            }
            if (handled != 0) return;
        }
        mode = D_001D5B94;
        if (mode != 0 && mode != 5 && mode == 4) {
            if (func_003E13F0() != 7) return;
        }
        if (D_001D5C78_003AF498 != 0) {
            D_001D5C78_003AF498->cb24DD0();
            func_003AF3A8();
        }
    }
}
/* localdecomp:end func_003AF498 */

extern s32 D_001D5C78;
extern s32 D_001D52F0;
/* localdecomp:start func_003AF628 */
extern void func_003AF090(void *, s32);
/* Draws the message box with index D_001D52F0 (probably the current player), if the GUI exists. */
void func_003AF628(void) {
    if (D_001D5C78 != 0) {
        func_003AF090((void *)(D_001D5C78 + 0x1FCA8), D_001D52F0);
    }
}
/* localdecomp:end func_003AF628 */

typedef s32 (*FN_AA0B8)();
typedef struct { s32 a; FN_AA0B8 f; } E_AA0B8;
typedef struct { u8 pad[0x24DCC]; void (*cb24DCC)(); u8 pad2[0x1C]; FN_AA0B8 cb24DEC; E_AA0B8 e1[4]; E_AA0B8 e2[3]; } P_AA0B8;
extern P_AA0B8 *D_001D5C78_003AF660;
extern s32 D_001D9EC0;
extern s32 D_001D5B94;
typedef struct { u8 p0[0xB0]; f32 fB0; } G_AA0B8;
extern G_AA0B8 D_00225900[];
extern void func_00397BE0();
extern s32 func_003E13F0();
extern void func_003873C0();
extern void func_003AF628();
/* localdecomp:start func_003AF660 */
/* Per-frame drawing of the GUI, skipped while D_001D9EC0 is set. Updates the screen dimming and
   runs the installed draw hooks; if none returns nonzero, runs the default draw callback and
   draws the message box with the view set to 0.62. */
void func_003AF660(void) {
    s32 handled, i, mode;
    E_AA0B8 *e;
    G_AA0B8 *view;
    f32 saved_fov;
    if (D_001D9EC0 == 0) {
        if (D_001D5C78_003AF660 != 0) {
            func_00397BE0();
            handled = 0;
            if (D_001D5C78_003AF660->cb24DEC != 0) handled = D_001D5C78_003AF660->cb24DEC() != 0;
            for (i = 0; i < 4; i++) {
                if (D_001D5C78_003AF660->e1[i].f != 0) {
                    E_AA0B8 *hook = (E_AA0B8 *)(i * 8 + (s32)D_001D5C78_003AF660 + 0x24DF0);
                    handled |= hook->f();
                }
            }
            for (i = 0; i < 3; i++) {
                if (D_001D5C78_003AF660->e2[i].f != 0) {
                    E_AA0B8 *late_hook = (E_AA0B8 *)(i * 8 + (s32)D_001D5C78_003AF660 + 0x24E10);
                    handled |= late_hook->f();
                }
            }
            if (handled != 0) return;
        }
        mode = D_001D5B94;
        if (mode != 0x11 && mode != 0 && mode != 5 && mode == 4) {
            if (func_003E13F0() != 7) return;
        }
        if (D_001D5C78_003AF660 != 0) {
            D_001D5C78_003AF660->cb24DCC();
            view = D_00225900;
            saved_fov = view->fB0;
            view->fB0 = 0.62f;
            func_003873C0();
            func_003AF628();
            view->fB0 = saved_fov;
            func_003873C0();
        }
    }
}
/* localdecomp:end func_003AF660 */

LINKER_REMNANT("asm/remnants", func_003AF820);

extern s32 D_001D5C78;
extern s32 D_0031D050[];
extern int func_00396568();
extern void func_003AF498();
/* localdecomp:start func_003AF838 */
/* Updates the HUD widgets and the GUI, unless D_0031D050 is set or the GUI does not exist. */
void func_003AF838(void) {
    if (D_001D5C78 != 0 && D_0031D050[0] == 0) {
        func_00396568(1);
        func_003AF498();
    }
}
/* localdecomp:end func_003AF838 */
