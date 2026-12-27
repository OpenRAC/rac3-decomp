#include "common.h"
#include "names/boot_elf.h"
#include "structs/boot_elf_records.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void wad_decompress(u8 *, u32);
void wad_decompress(u8 *, u32);
/* --- end of declarations from other files --- */

/* localdecomp:start func_003B4828 */
/* Sets the object's state to 8 and returns 1. */
s32 image_loader_disable(s32 *loader) {
    *loader = 8;
    return 1;
}
/* localdecomp:end func_003B4828 */

/* localdecomp:start func_003B4838 */
extern s32 disc_read_start(s32, s32, s32);
extern s16 disc_read_state[];
/* Starts loading entry `index` of the loader's sector table into its buffer if it is not already
   busy, or waits (state 0x10) while the disc is in use. Returns nonzero if the load was started
   or deferred. */
s32 image_loader_request(struct ImageLoaderRequestRecord *loader, s32 index)
{
  s32 state;
  s32 buffer;
  s32 table;
  u8 *loader_bytes;
  char started;
  int entry_size;
  void *entry;
  table = loader->table;
  started = 0;
  if (table != 0)
  {
    buffer = loader->buffer;
    if (buffer != 0)
    {
      state = loader->state;
      if (((state ^ 4) != 0) && ((state ^ 8) != 0))
      {
        if (disc_read_state[0] == 0)
        {
          entry_size = 8;
 do { entry = (index * entry_size) + table; if ((((struct ImageTableEntry *) entry)->size) > 0) { loader_bytes = (u8 *) loader; ((struct ImageLoaderRequestRecord *) loader_bytes)->unk_1C = index; ((s32 (*)(s32, s32, s32, s32))disc_read_start)(buffer, (((struct ImageTableEntry *) entry)->offset) + (loader->unk_18), ((struct ImageTableEntry *) entry)->size, 0); started = 1; loader->state = 4; } } while (0);
        }
        else
        {
          loader->unk_1C = index;
          loader->state = 0x10;
          started = 1;
        }
      }
    }
  }
  return started;
}
/* localdecomp:end func_003B4838 */

typedef struct {
    /* 0x00 */ s32 state;
    /* 0x04 */ s8 pad4[8];
    /* 0x0C */ s32 buffer;
    /* 0x10 */ s32 unpack_dest;
    /* 0x14 */ s32 table;
    /* 0x18 */ s32 base_sector;
} ImageLoader;
/* localdecomp:start func_003B48E0 */
/* Configures an idle loader (state 1, 2 or 8) with its buffer, unpack destination, base sector
   and sector table. Returns 1 if it was accepted. */
s32 image_loader_configure(ImageLoader *loader, s32 buffer, s32 unpack_dest, s32 base_sector, s32 table) {
    s32 result = 0;
    s32 state = loader->state;
    if ((state ^ 2) == 0 || (state ^ 1) == 0 || (state ^ 8) == 0) {
        loader->buffer = buffer;
        loader->unpack_dest = unpack_dest;
        loader->base_sector = base_sector;
        loader->table = table;
        result = 1;
    }
    return result;
}
/* localdecomp:end func_003B48E0 */

/* localdecomp:start func_003B4920 */
/*
 * Returns where the loaded data ends up: the unpack destination if there is one, else the buffer.
 */
s32 image_loader_data(s32 *loader) {
    s32 unpack_dest = loader[4]; // offset 0x10 (4 * 4 bytes)
    
    if (unpack_dest != 0) {
        return unpack_dest;
    }
    
    return loader[3]; // offset 0x0C (3 * 4 bytes)
}
/* localdecomp:end func_003B4920 */

/* localdecomp:start func_003B4940 */
/* Per-frame update of a file loader: starts a deferred read once the disc is free and, when a
   read has finished, unpacks it with `wad_decompress` if a destination is set and marks it done
   (state 2). Returns 1. */
s32 image_loader_update(struct ImageLoaderRecord *loader) {
    s32 state = loader->done_state;
    if ((state ^ 0x10) == 0) {
        if (disc_read_state[0] == 0) {
            s32 *entry = (s32 *)(loader->unk_1C * 8 + loader->unk_14);
            disc_read_start(loader->buffer, entry[0] + loader->unk_18, entry[1]);
            loader->done_state = 4;
        }
    } else if ((state ^ 8) == 0) {
        if (disc_read_state[0] == 0) {
            loader->done_state = 1;
        }
    } else if ((state ^ 4) == 0) {
        if (disc_read_state[0] == 0) {
            s32 done_state = 2;
            if (loader->unk_10 != 0) {
                wad_decompress((u8 *)loader->buffer, loader->unk_10);
            }
            loader->done_state = done_state;
        }
    }
    return 1;
}
/* localdecomp:end func_003B4940 */
