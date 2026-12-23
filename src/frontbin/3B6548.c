#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B6548 */
extern s32 D_001D8AA8;
extern s32 func_0039C048(void);
extern void func_0039C220(s32);
/* Save completion callback: if card flag 0x40 is set, restores the game from the card buffer. */
void func_003B6548(void) {
    if (func_0039C048()) func_0039C220(D_001D8AA8);
}
/* localdecomp:end func_003B6548 */

extern s32 D_001D8A40[];
/* localdecomp:start func_003B6578 */
extern s32 D_001D8A40_003B6578;
/* Sets the save screen to state 4, which starts it over; called when creating the save data has
   finished. */
void func_003B6578(void) {
    D_001D8A40_003B6578 = 4;
}
/* localdecomp:end func_003B6578 */

typedef struct { u8 b[8]; } B8_3B10A8;
typedef struct { s32 f0, f4, f8, fC; B8_3B10A8 f10; s32 f18; } E_3B10A8;
typedef struct { u8 p0[0x30]; E_3B10A8 e[11]; u8 p1[0x17C - 0x30 - 11 * 0x1C]; s32 f17C; } S_3B10A8;
typedef struct { s32 f0; u8 p[0x2E]; u8 f32; } T_3B10A8;
extern S_3B10A8 D_00142430_003B6588;
extern T_3B10A8 D_00142660_003B6588;
extern B8_3B10A8 D_001D4BE0_003B6588;
extern s32 D_001D545C_003B6588;
extern s32 D_001D5528;
extern s32 D_001D8A9C;
extern s32 D_001D8AB4;
extern u8 D_001D8AB8;
extern void func_0039BEF0(s32, s32);
/* localdecomp:start func_003B6588 */
__asm__(".extern D_001D8A9C, 4");
__asm__(".extern D_001D8AB4, 4");
__asm__(".extern D_001D8AB8, 1");
/* Save start callback: records the slot's summary (level, bolts, time of saving and so on), then
   builds the save image in the card buffer. */
void func_003B6588(void) {
    s32 buffer = D_001D8A9C;
    s32 slot;
    if (buffer != 0) {
        slot = D_001D8AB4;
        D_00142430_003B6588.f17C = 1;
        D_00142430_003B6588.e[slot].f4 = D_00142660_003B6588.f0;
        D_00142430_003B6588.e[slot].f0 = D_001D545C_003B6588;
        D_00142430_003B6588.e[slot].fC = D_001D5528;
        { B8_3B10A8 *clock = &D_00142430_003B6588.e[slot].f10; *clock = D_001D4BE0_003B6588; }
        D_00142430_003B6588.e[slot].f8 = D_00142660_003B6588.f32;
        func_0039BEF0(buffer, -1);
        D_001D8AB8 = 1;
    }
}
/* localdecomp:end func_003B6588 */

/* localdecomp:start func_003B6638 */
extern s32 D_001D8A9C;
extern u8 D_001D8AB8;
extern void func_0039BEF0(s32, s32);
extern void func_0039C300(void);
/* Save start callback for a new game: resets the game to a fresh state and builds its save image
   at level 1. */
void func_003B6638(void) {
    func_0039C300();
    if (D_001D8A9C != 0) {
        func_0039BEF0(D_001D8A9C, 1);
        D_001D8AB8 = 1;
    }
}
/* localdecomp:end func_003B6638 */

/* localdecomp:start func_003B6670 */
extern s32 D_001D8A9C;
extern u8 D_001D8AB8;
extern void func_0039BEF0(s32, s32);
/* Save start callback: builds a save image with the level set to 1. */
void func_003B6670(void) {
    if (D_001D8A9C != 0) {
        func_0039BEF0(D_001D8A9C, 1);
        D_001D8AB8 = 1;
    }
}
/* localdecomp:end func_003B6670 */

/* Candidate for func_003B66A0 (frontbin, PAL).
   Retail reads D_001D545C / D_001D5571 with lui + lw in the same register (the
   assembler's expansion), so they are read through an alias declared sized with an `.extern X, 16` hint (docs/wiki/Matching-Patterns.md: gcc leaves the access to the assembler as one macro, which the hint makes it expand with lui, as SN's single-pass Ps2EeAs did); the US draft
   needed -mno-split-addresses for the symbol form, this wording does not.
   The flag byte comes from a 64-bit value in retail (the daddu copies), and the
   comparison is done against that 64-bit value, so it stays 64-bit too. */

/* localdecomp:start func_003B66A0 */
extern s32 D_001D545C_003B66A0;
extern u8 D_001D5571_003B66A0;
__asm__(".extern D_001D545C_003B66A0, 16");
__asm__(".extern D_001D5571_003B66A0, 16");
extern s32 D_001D8A9C;
extern s32 D_001D8AB4;
extern u8 D_001D8AB9;
extern void func_0039E5E0(s32);
extern void func_0039BEC0(s16);
/* Load start callback: notes in D_001D8AB9 whether the current game is a new one (level below 2
   and D_001D5571 clear) and requests the chosen slot. */
void func_003B66A0(void)
{
  unsigned long flag;
  u8 is_new_game;
  func_0039E5E0(D_001D8A9C);
  flag = 0;
  is_new_game = flag;
  if (D_001D545C_003B66A0 < 2)
  {
    flag = (D_001D5571_003B66A0 == flag);
    is_new_game = flag;
  }
  D_001D8AB9 = is_new_game;
  ((void (*)(s32)) func_0039BEC0)(D_001D8AB4);
}
/* localdecomp:end func_003B66A0 */
