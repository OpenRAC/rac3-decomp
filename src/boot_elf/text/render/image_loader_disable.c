#include "common.h"
#include "names/boot_elf.h"
#include "names/variants/boot_elf/text/render/image_loader_disable.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void wad_decompress(u8 *, u32);
extern void (*camera_view_callbacks[2])(s32);
extern void (*camera_view_callbacks_00382B20[1])(s32);
extern void (*moby_draw_callbacks[])(s32);
extern void (*draw_callbacks_early[])(s32);
extern void (*draw_callbacks_middle[])(s32);
extern void (*moby_effect_callbacks[])(s32);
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
s32 image_loader_request(void *loader, s32 index)
{
  s32 state;
  s32 buffer;
  s32 table;
  u8 *loader_bytes;
  char started;
  int entry_size;
  void *entry;
  table = *((s32 *) (((u8 *) loader) + 0x14));
  started = 0;
  if (table != 0)
  {
    buffer = *((s32 *) (((u8 *) loader) + 0xC));
    if (buffer != 0)
    {
      state = *((s32 *) (((u8 *) loader) + 0));
      if (((state ^ 4) != 0) && ((state ^ 8) != 0))
      {
        if (disc_read_state[0] == 0)
        {
          entry_size = 8;
 do { entry = (index * entry_size) + table; if ((*((s32 *) (((u8 *) entry) + 4))) > 0) { loader_bytes = (u8 *) loader; *((s32 *) (loader_bytes + 0x1C)) = index; ((s32 (*)(s32, s32, s32, s32))disc_read_start)(buffer, (*((s32 *) (((u8 *) entry) + 0))) + (*((s32 *) (((u8 *) loader) + 0x18))), *((s32 *) (((u8 *) entry) + 4)), 0); started = 1; *((s32 *) (((u8 *) loader) + 0)) = 4; } } while (0);
        }
        else
        {
          *((s32 *) (((u8 *) loader) + 0x1C)) = index;
          *((s32 *) (((u8 *) loader) + 0)) = 0x10;
          started = 1;
        }
      }
    }
  }
  return started;
}
/* localdecomp:end func_003B4838 */

typedef struct { s32 state; s8 pad4[8]; s32 buffer; s32 unpack_dest; s32 table; s32 base_sector; } ImageLoader;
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
/* Returns where the loaded data ends up: the unpack destination (+0x10) if there is one, else
   the buffer (+0xC). */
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
s32 image_loader_update(s32 *loader) {
    s32 state = loader[0];
    if ((state ^ 0x10) == 0) {
        if (disc_read_state[0] == 0) {
            s32 *entry = (s32 *)(loader[7] * 8 + loader[5]);
            disc_read_start(loader[3], entry[0] + loader[6], entry[1]);
            loader[0] = 4;
        }
    } else if ((state ^ 8) == 0) {
        if (disc_read_state[0] == 0) {
            loader[0] = 1;
        }
    } else if ((state ^ 4) == 0) {
        if (disc_read_state[0] == 0) {
            s32 done_state = 2;
            if (loader[4] != 0) {
                wad_decompress((u8 *)loader[3], loader[4]);
            }
            loader[0] = done_state;
        }
    }
    return 1;
}
/* localdecomp:end func_003B4940 */
