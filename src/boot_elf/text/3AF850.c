#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003AFA18(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003AF850 */
typedef s32 (*FN_A9EF0)();
typedef struct { FN_A9EF0 a; s32 b; } E_A9EF0;
typedef struct { u8 pad[0x24DD0]; void (*update_callback)(); u8 padA[0x14]; FN_A9EF0 veto_callback; u8 padB[4]; E_A9EF0 hooks_a[4]; E_A9EF0 hooks_b[3]; } P_A9EF0;
extern P_A9EF0 *D_001D5C78_003AF850;
extern s32 D_001D9EC0;
extern s32 D_001D5B94;
extern s32 func_003E17A8();
extern void func_003AF760();
/* Per-frame update of the object at D_001D5C78: does nothing while D_001D9EC0 is set, its veto
   callback returns nonzero or any registered hook returns nonzero (or in state 4 unless
   func_003E17A8 returns 7). Otherwise runs its update callback and updates its element. */
void func_003AF850(void) {
    s32 busy, i, state;
    E_A9EF0 *e;
    if (D_001D9EC0 == 0) {
        if (D_001D5C78_003AF850 != 0) {
            if (D_001D5C78_003AF850->veto_callback != 0) {
                if (D_001D5C78_003AF850->veto_callback() != 0) return;
            }
            busy = 0;
            for (i = 0; i < 4; i++) {
                if (D_001D5C78_003AF850->hooks_a[i].a != 0) {
                    E_A9EF0 *first_hook = (E_A9EF0 *)(i * 8 + (s32)D_001D5C78_003AF850 + 0x24DF0);
                    busy |= first_hook->a();
                }
            }
            if (busy != 0) return;
            for (i = 0; i < 3; i++) {
                if (D_001D5C78_003AF850->hooks_b[i].a != 0) {
                    E_A9EF0 *second_hook = (E_A9EF0 *)(i * 8 + (s32)D_001D5C78_003AF850 + 0x24E10);
                    busy |= second_hook->a();
                }
            }
            if (busy != 0) return;
        }
        state = D_001D5B94;
        if (state != 0 && state != 5 && state == 4) {
            if (func_003E17A8() != 7) return;
        }
        if (D_001D5C78_003AF850 != 0) {
            D_001D5C78_003AF850->update_callback();
            func_003AF760();
        }
    }
}
/* localdecomp:end func_003AF850 */

/* localdecomp:start func_003AF9E0 */
extern s32 D_001D5C78;
extern s32 D_001D52F0;
/* Draws the element at D_001D52F0 of the array at +0x1FCA8 in the object at D_001D5C78, if that
   object exists. */
void func_003AF9E0(void) {
    if (D_001D5C78 != 0) {
        func_003AF448(D_001D5C78 + 0x1FCA8, D_001D52F0);
    }
}
/* localdecomp:end func_003AF9E0 */

/* localdecomp:start func_003AFA18 */
typedef s32 (*FN_AA0B8)();
typedef struct { s32 a; FN_AA0B8 f; } E_AA0B8;
typedef struct { u8 pad[0x24DCC]; void (*draw_callback)(); u8 pad2[0x1C]; FN_AA0B8 cb24DEC; E_AA0B8 e1[4]; E_AA0B8 e2[3]; } P_AA0B8;
extern P_AA0B8 *D_001D5C78_003AFA18;
extern s32 D_001D9EC0;
extern s32 D_001D5B94;
typedef struct { u8 p0[0xB0]; f32 fB0; } G_AA0B8;
extern G_AA0B8 D_00225900[];
extern void func_00397FC0();
extern s32 func_003E17A8();
extern void func_003877A0();
extern void func_003AF9E0();
/* Per-frame draw of the object at D_001D5C78: runs its hooks and, unless one returns nonzero,
   its draw callback and element drawing with the view's horizontal half-angle tangent set to
   0.62, which is restored afterwards. */
void func_003AFA18(void) {
    s32 busy, i, state;
    E_AA0B8 *e;
    G_AA0B8 *view;
    f32 saved_view_tangent;
    if (D_001D9EC0 == 0) {
        if (D_001D5C78_003AFA18 != 0) {
            func_00397FC0();
            busy = 0;
            if (D_001D5C78_003AFA18->cb24DEC != 0) busy = D_001D5C78_003AFA18->cb24DEC() != 0;
            for (i = 0; i < 4; i++) {
                if (D_001D5C78_003AFA18->e1[i].f != 0) {
                    E_AA0B8 *first_hook = (E_AA0B8 *)(i * 8 + (s32)D_001D5C78_003AFA18 + 0x24DF0);
                    busy |= first_hook->f();
                }
            }
            for (i = 0; i < 3; i++) {
                if (D_001D5C78_003AFA18->e2[i].f != 0) {
                    E_AA0B8 *second_hook = (E_AA0B8 *)(i * 8 + (s32)D_001D5C78_003AFA18 + 0x24E10);
                    busy |= second_hook->f();
                }
            }
            if (busy != 0) return;
        }
        state = D_001D5B94;
        if (state != 0x11 && state != 0 && state != 5 && state == 4) {
            if (func_003E17A8() != 7) return;
        }
        if (D_001D5C78_003AFA18 != 0) {
            D_001D5C78_003AFA18->draw_callback();
            view = D_00225900;
            saved_view_tangent = view->fB0;
            view->fB0 = 0.62f;
            func_003877A0();
            func_003AF9E0();
            view->fB0 = saved_view_tangent;
            func_003877A0();
        }
    }
}
/* localdecomp:end func_003AFA18 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003AFBD8);

/* localdecomp:start func_003AFBF0 */
extern s32 D_001D5C78;
extern s32 D_0031D050[];
extern int func_00396948();
extern void func_003AF850();
/* Calls func_00396948(1) and runs the per-frame update (func_003AF850) when the object at
   D_001D5C78 exists and D_0031D050 is zero. */
void func_003AFBF0(void) {
    if (D_001D5C78 != 0 && D_0031D050[0] == 0) {
        func_00396948(1);
        func_003AF850();
    }
}
/* localdecomp:end func_003AFBF0 */

LINKER_REMNANT("asm/boot_elf/remnants", func_003AFC30);
