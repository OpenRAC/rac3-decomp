#include "common.h"
#include "names/frontbin.h"
#include "structs/frontbin_records.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 3B3750.c's earlier functions */
extern void wad_decompress(u8 *, u32);
void wad_decompress(u8 *, u32);

/* localdecomp:start func_003B4470 */
/* Puts an image loader in state 8, in which it takes no load requests. Returns 1. */
s32 image_loader_disable(s32 *loader) {
    *loader = 8;
    return 1;
}
/* localdecomp:end func_003B4470 */

/* localdecomp:start func_003B4480 */
extern s32 disc_read_start(s32, s32, s32);
extern s16 front_disc_read_state[];
/* Asks the loader for image number arg1 of its table: starts the disc read, or leaves it pending
   (state 0x10) while the disc is busy. Returns 0 if the loader is not ready. */
s32 image_loader_request(struct ImageLoaderRequestRecord2 *loader, s32 index)
{
  s32 state;
  s32 buffer;
  s32 table;
  u8 *new_var2;
  char accepted;
  int new_var;
  void *entry;
  table = loader->table;
  accepted = 0;
  if (table != 0)
  {
    buffer = loader->buffer;
    if (buffer != 0)
    {
      state = loader->state;
      if (((state ^ 4) != 0) && ((state ^ 8) != 0))
      {
        if (front_disc_read_state[0] == 0)
        {
          new_var = 8;
 do { entry = (index * new_var) + table; if ((((struct ImageTableEntry2 *) entry)->size) > 0) { new_var2 = (u8 *) loader; ((struct ImageLoaderRequestRecord2 *) new_var2)->unk_1C = index; ((s32 (*)(s32, s32, s32, s32))disc_read_start)(buffer, (((struct ImageTableEntry2 *) entry)->offset) + (loader->unk_18), ((struct ImageTableEntry2 *) entry)->size, 0); accepted = 1; loader->state = 4; } } while (0);
        }
        else
        {
          loader->unk_1C = index;
          loader->state = 0x10;
          accepted = 1;
        }
      }
    }
  }
  return accepted;
}
/* localdecomp:end func_003B4480 */

typedef struct {
    /* 0x00 */ s32 state;
    /* 0x04 */ s8 pad4[8];
    /* 0x0C */ s32 load_buffer;
    /* 0x10 */ s32 unpack_buffer;
    /* 0x14 */ s32 table;
    /* 0x18 */ s32 base_sector;
} ImageLoader;
/* localdecomp:start func_003B4528 */
/* Gives an image loader its buffers, base sector and table of images. Only done in states 1, 2
   and 8. Returns 1 if it was. */
s32 image_loader_configure(ImageLoader *loader, s32 load_buffer, s32 unpack_buffer, s32 base_sector, s32 table) {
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
s32 image_loader_data(s32 *loader) {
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
s32 image_loader_update(struct ImageLoaderRecord2 *loader) {
    s32 state = loader->ready;
    if ((state ^ 0x10) == 0) {
        if (front_disc_read_state[0] == 0) {
            s32 *entry = (s32 *)(loader->unk_1C * 8 + loader->unk_14);
            disc_read_start(loader->dest, entry[0] + loader->unk_18, entry[1]);
            loader->ready = 4;
        }
    } else if ((state ^ 8) == 0) {
        if (front_disc_read_state[0] == 0) {
            loader->ready = 1;
        }
    } else if ((state ^ 4) == 0) {
        if (front_disc_read_state[0] == 0) {
            s32 ready = 2;
            if (loader->unk_10 != 0) {
                wad_decompress((u8 *)loader->dest, loader->unk_10);
            }
            loader->ready = ready;
        }
    }
    return 1;
}
/* localdecomp:end func_003B4588 */
