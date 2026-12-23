#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void func_003B3228(void *);
extern void func_003B3050(void);
extern void func_003B3088();
extern void func_003B30E8(void);
extern void func_003B3158(s32);
extern void func_003B3120(void);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
extern void func_003B3218();
/* --- end of declarations from other files --- */

typedef struct { s32 f0; s32 f4; } S_003AD8A8;
extern u8 D_001DA938_003AD8A8[];
extern void func_003A9CA8();
extern void func_003E9470_003AD8A8();
extern void *func_003E6C08();
extern void *func_003B2DC8();
extern void func_003E5AA0_003AD8A8();
extern void func_003E6CD8_003AD8A8();
extern s32 *func_003B42C0();
extern s32 *func_003B4380();
extern s32 func_003E69B0();
extern s32 func_003E6D10();
extern void func_003E6E10_003AD8A8();

/* localdecomp:start func_003B3050 */
extern void *func_003E6C08();
extern void func_003E69F8(void *);
extern u8 D_001DA938[];
 
/* Updates the image sources registered with the GUI manager. */
void func_003B3050(void) {
    void *gui = D_001DA938;
    if (*(s32 *)((u8 *)gui + 0x4) == 0) {
        gui = func_003E6C08();
    }
    func_003E69F8(gui);
}
/* localdecomp:end func_003B3050 */

extern u8 D_001D8880;
extern void func_003E82F8();
extern void *func_003E6C08();
extern void func_003E6A60();
extern s32 func_003E6518();
extern s32 func_003E6F18();
/* localdecomp:start func_003B3088 */
/* Updates the GUI for the given context, unless D_001D8880 is set: selects the context, runs its
   current screen and then does 0x14 steps of func_003E6F18. */
void func_003B3088(s32 context) {
    if (D_001D8880 == 0) {
        u8 *manager;
        void *gui;
        ((s32 (*)(s32))func_003E82F8)(context);
        manager = D_001DA938;
        if (*(s32 *)(manager + 4) != 0) gui = manager; else gui = func_003E6C08(manager);
        func_003E6A60(gui);
        func_003E6F18(func_003E6518(0), 0x14);
    }
}
/* localdecomp:end func_003B3088 */

/* localdecomp:start func_003B30E8 */
extern u8 D_001DA938[];
extern void *func_003E6C08();
extern void func_003E6A98();
 
/* Runs and empties one of the GUI manager's deferred call lists (func_003E6A98). */
void func_003B30E8(void) {
    void *gui = D_001DA938;
    if (*(s32 *)((u8 *)gui + 0x4) == 0) {
        gui = func_003E6C08();
    }
    func_003E6A98(gui);
}
/* localdecomp:end func_003B30E8 */

/* localdecomp:start func_003B3120 */
extern u8 D_001DA938[];
extern void *func_003E6C08();
extern void func_003E6B28(void *);

/* Runs and empties one of the GUI manager's deferred call lists (func_003E6B28). */
void func_003B3120(void) {
    void *gui = D_001DA938;
    if (*(s32 *)((u8 *)gui + 0x4) == 0) {
        gui = func_003E6C08();
    }
    func_003E6B28(gui);
}
/* localdecomp:end func_003B3120 */

extern void func_003A9CA8();
extern void func_003E6E10_003B3158();
extern void func_003E6BB8();
extern void *func_003E6C08();
extern s32 D_001D9EC0;
extern s32 D_001D9BDC;
extern u8 D_001D8881;
typedef struct { s32 f0; s32 f4; s32 f8[4]; } S_003ADBB0;
extern S_003ADBB0 D_001DA938_003B3158;
/* localdecomp:start func_003B3158 */
__asm__(".extern D_001D9EC0, 16");
__asm__(".extern D_001D9BDC, 16");
typedef struct { s32 f0; s32 f4; } S_003B3158;
extern S_003B3158 D_001D9EBC_003B3158;
__asm__(".extern D_001D9EBC_003B3158, 16");
/* Draws the current screen of the given GUI context, unless D_001D8881 is set. While D_001D9EC0
   or D_001D9BDC is set it only clears D_001D9EC0. */
void func_003B3158(s32 context) {
    S_003ADBB0 *manager;
    void *gui;
    if (D_001D9EC0 || D_001D9BDC) {
        D_001D9EBC_003B3158.f4 = 0;
        return;
    }
    func_003A9CA8(1);
    if (D_001D8881) return;
    manager = &D_001DA938_003B3158;
    if (manager->f4 != 0) gui = manager; else gui = func_003E6C08(manager);
    func_003E6E10_003B3158(gui, context);
    manager = &D_001DA938_003B3158;
    if (manager->f4 != 0) gui = manager; else gui = func_003E6C08(manager);
    func_003E6BB8(gui);
}
/* localdecomp:end func_003B3158 */

LINKER_REMNANT("asm/remnants", func_003B3210);

extern s32 D_001D8888;
extern s32 D_001D888C;
/* localdecomp:start func_003B3218 */
extern s32 D_001D8888;
extern s32 D_001D888C;
/* Opens one of the memory card screens (see func_003B3910) at its first step. */
void func_003B3218(s32 screen) { D_001D8888 = screen; D_001D888C = 0; }
/* localdecomp:end func_003B3218 */

/* localdecomp:start func_003B3228 */
extern void *D_001D8890;
/* Sets the buffer used for saved game data. */
void func_003B3228(void *buffer) {
    D_001D8890 = buffer;
}
/* localdecomp:end func_003B3228 */

/* localdecomp:start func_003B3230 */
extern void *D_001D8890;
extern void func_003B3258(void *, s32);
/* Writes the current game to save slot 0 from the card buffer, if one is set. */
void func_003B3230(void) {
    if (D_001D8890 != 0) func_003B3258(D_001D8890, 0);
}
/* localdecomp:end func_003B3230 */
