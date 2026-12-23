#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B6900 */
extern s32 D_001D8AA8;
extern s32 func_0039C428(void);
extern void func_0039C600(s32);
/* If the memory card error flag is set, restores the game data from the backup taken when the
   screen opened. */
void func_003B6900(void) {
    if (func_0039C428()) func_0039C600(D_001D8AA8);
}
/* localdecomp:end func_003B6900 */

extern s32 D_001D8A40[];

/* localdecomp:start func_003B6930 */
extern s32 D_001D8A40_003B6930;
/* Callback for a finished card check: sets the save slot screen to state 4, which returns it to
   the slot list. */
void func_003B6930(void) {
    D_001D8A40_003B6930 = 4;
}
/* localdecomp:end func_003B6930 */

typedef struct { u8 b[8]; } B8_3B10A8;
typedef struct { s32 f0, f4, f8, fC; B8_3B10A8 f10; s32 f18; } E_3B10A8;
typedef struct { u8 p0[0x30]; E_3B10A8 e[11]; u8 p1[0x17C - 0x30 - 11 * 0x1C]; s32 f17C; } S_3B10A8;
typedef struct { s32 f0; u8 p[0x2E]; u8 f32; } T_3B10A8;
extern S_3B10A8 D_00142430_003B6940;
extern T_3B10A8 D_00142660_003B6940;
extern B8_3B10A8 D_001D4BE0_003B6940;
extern s32 D_001D545C_003B6940;
extern s32 D_001D5528;
extern s32 D_001D8A9C;
extern s32 D_001D8AB4;
extern u8 D_001D8AB8;
extern void func_0039C2D0(s32, s32);
/* localdecomp:start func_003B6940 */
__asm__(".extern D_001D8A9C, 4");
__asm__(".extern D_001D8AB4, 4");
__asm__(".extern D_001D8AB8, 1");
/* Fills the chosen slot's summary (level, bolts, play time, date and the byte at D_00142660 +
   0x32) from the current game and starts writing the save from the buffer. */
void func_003B6940(void) {
    s32 save_buffer = D_001D8A9C;
    s32 slot;
    if (save_buffer != 0) {
        slot = D_001D8AB4;
        D_00142430_003B6940.f17C = 1;
        D_00142430_003B6940.e[slot].f4 = D_00142660_003B6940.f0;
        D_00142430_003B6940.e[slot].f0 = D_001D545C_003B6940;
        D_00142430_003B6940.e[slot].fC = D_001D5528;
        { B8_3B10A8 *date = &D_00142430_003B6940.e[slot].f10; *date = D_001D4BE0_003B6940; }
        D_00142430_003B6940.e[slot].f8 = D_00142660_003B6940.f32;
        func_0039C2D0(save_buffer, -1);
        D_001D8AB8 = 1;
    }
}
/* localdecomp:end func_003B6940 */

/* localdecomp:start func_003B69F0 */
extern s32 D_001D8A9C;
extern u8 D_001D8AB8;
extern void func_0039C2D0(s32, s32);
extern void func_0039C6E0(void);
/* Resets the game data to that of a new game and starts writing it to the chosen slot as level
   1. */
void func_003B69F0(void) {
    func_0039C6E0();
    if (D_001D8A9C != 0) {
        func_0039C2D0(D_001D8A9C, 1);
        D_001D8AB8 = 1;
    }
}
/* localdecomp:end func_003B69F0 */

/* localdecomp:start func_003B6A28 */
extern s32 D_001D8A9C;
extern u8 D_001D8AB8;
extern void func_0039C2D0(s32, s32);
/* Starts writing the current game data to the chosen slot with level 1 in its summary. */
void func_003B6A28(void) {
    if (D_001D8A9C != 0) {
        func_0039C2D0(D_001D8A9C, 1);
        D_001D8AB8 = 1;
    }
}
/* localdecomp:end func_003B6A28 */
