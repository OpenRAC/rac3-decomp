#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_006096D0 */
typedef struct { s32 data; s32 tags; s32 block_count; u8 unk_0C[0xC]; s32 total_size; u8 unk_1C[0x24]; s32 sema; u8 unk_44[4]; long unk_48; s32 timestamps; s32 timestamp_capacity; } Type1;
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
    /* 0x08 */ s32 unk_08;
    /* 0x0C */ s32 pad[5];
} Type2;
extern s32 mp_create_sema();
extern s32 vi_buf_reset();

/* from rac4-decomp's func_004F0CF0, renamed */
/* Creates the video input buffer over data (block_count blocks of 2 KB) with its DMA tag list
   and timestamp array, creates its semaphore and resets it. Returns 1. */
s32 vi_buf_create_mp(Type1 *vi_buf, s32 data, s32 tags, s32 block_count, s32 timestamps, s32 timestamp_count)
{  Type2 *params;
  Type2 sema_params;
  vi_buf->data = data;
  vi_buf->block_count = block_count;
  vi_buf->timestamps = timestamps;
  vi_buf->timestamp_capacity = timestamp_count;
  sema_params.unk_08 = 1;
  vi_buf->tags = (tags & 0xFFFFFFF) | 0x20000000;
  sema_params.unk_04 = 1;
  params = &sema_params;
  vi_buf->total_size = block_count << 11;
  vi_buf->sema = mp_create_sema(params);
  ((s32 (*)(void *))vi_buf_reset)(vi_buf);
  vi_buf->unk_48 = 0;
  return 1;
}
/* localdecomp:end func_L39_006096D0 */
