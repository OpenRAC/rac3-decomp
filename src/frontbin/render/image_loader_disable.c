#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3B3750.c's earlier functions */
extern void func_003A0760(u8 *, u32);
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);
void func_003A0760(u8 *, u32);

/* localdecomp:start func_003B4470 */
/* Puts an image loader in state 8, in which it takes no load requests. Returns 1. */
s32 func_003B4470(s32 *loader) {
    *loader = 8;
    return 1;
}
/* localdecomp:end func_003B4470 */

/* localdecomp:start func_003B4480 */
extern s32 func_003A2598(s32, s32, s32);
extern s16 D_001CCFD4[];
/* Asks the loader for image number arg1 of its table: starts the disc read, or leaves it pending
   (state 0x10) while the disc is busy. Returns 0 if the loader is not ready. */
s32 func_003B4480(void *loader, s32 index)
{
  s32 state;
  s32 buffer;
  s32 table;
  u8 *new_var2;
  char accepted;
  int new_var;
  void *entry;
  table = *((s32 *) (((u8 *) loader) + 0x14));
  accepted = 0;
  if (table != 0)
  {
    buffer = *((s32 *) (((u8 *) loader) + 0xC));
    if (buffer != 0)
    {
      state = *((s32 *) (((u8 *) loader) + 0));
      if (((state ^ 4) != 0) && ((state ^ 8) != 0))
      {
        if (D_001CCFD4[0] == 0)
        {
          new_var = 8;
 do { entry = (index * new_var) + table; if ((*((s32 *) (((u8 *) entry) + 4))) > 0) { new_var2 = (u8 *) loader; *((s32 *) (new_var2 + 0x1C)) = index; ((s32 (*)(s32, s32, s32, s32))func_003A2598)(buffer, (*((s32 *) (((u8 *) entry) + 0))) + (*((s32 *) (((u8 *) loader) + 0x18))), *((s32 *) (((u8 *) entry) + 4)), 0); accepted = 1; *((s32 *) (((u8 *) loader) + 0)) = 4; } } while (0);
        }
        else
        {
          *((s32 *) (((u8 *) loader) + 0x1C)) = index;
          *((s32 *) (((u8 *) loader) + 0)) = 0x10;
          accepted = 1;
        }
      }
    }
  }
  return accepted;
}
/* localdecomp:end func_003B4480 */

typedef struct { s32 state; s8 pad4[8]; s32 load_buffer; s32 unpack_buffer; s32 table; s32 base_sector; } S_3AEF70;
/* localdecomp:start func_003B4528 */
/* Gives an image loader its buffers, base sector and table of images. Only done in states 1, 2
   and 8. Returns 1 if it was. */
s32 func_003B4528(S_3AEF70 *loader, s32 load_buffer, s32 unpack_buffer, s32 base_sector, s32 table) {
    s32 result = 0;
    s32 state = loader->state;
    if ((state ^ 2) == 0 || (state ^ 1) == 0 || (state ^ 8) == 0) {
        loader->load_buffer = load_buffer;
        loader->unpack_buffer = unpack_buffer;
        loader->base_sector = base_sector;
        loader->table = table;
        result = 1;
    }
    return result;
}
/* localdecomp:end func_003B4528 */

/* localdecomp:start func_003B4568 */
/* Returns the loader's image data: the unpack buffer if it has one, else the load buffer. */
s32 func_003B4568(s32 *loader) {
    s32 unpacked = loader[4]; // offset 0x10 (4 * 4 bytes)
    
    if (unpacked != 0) {
        return unpacked;
    }
    
    return loader[3]; // offset 0x0C (3 * 4 bytes)
}
/* localdecomp:end func_003B4568 */

/* localdecomp:start func_003B4588 */
/* Advances an image loader each frame: starts a pending read when the disc is free, and when a
   read finishes unpacks it and marks the image ready (state 2). Returns 1. */
s32 func_003B4588(s32 *loader) {
    s32 state = loader[0];
    if ((state ^ 0x10) == 0) {
        if (D_001CCFD4[0] == 0) {
            s32 *entry = (s32 *)(loader[7] * 8 + loader[5]);
            func_003A2598(loader[3], entry[0] + loader[6], entry[1]);
            loader[0] = 4;
        }
    } else if ((state ^ 8) == 0) {
        if (D_001CCFD4[0] == 0) {
            loader[0] = 1;
        }
    } else if ((state ^ 4) == 0) {
        if (D_001CCFD4[0] == 0) {
            s32 ready = 2;
            if (loader[4] != 0) {
                func_003A0760((u8 *)loader[3], loader[4]);
            }
            loader[0] = ready;
        }
    }
    return 1;
}
/* localdecomp:end func_003B4588 */
