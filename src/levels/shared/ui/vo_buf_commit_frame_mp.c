#include "common.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/vo_buf_commit_frame_mp.h"

typedef struct {
    s32 f0;
    u8 *tags;
    s32 write_index;
    s32 count;
    s32 capacity;
} VideoOutputRingMp;

/* localdecomp:start func_L39_0060ACD0 */
extern void mp_disable_interrupts(void *);
extern void mp_enable_interrupts(void);


/* Commits the frame just decoded: marks it ready (status 2), then advances the write index and
   count with interrupts off. */
void vo_buf_commit_frame_mp(VideoOutputRingMp *vo_buf) {
    mp_disable_interrupts(vo_buf);
    *(s32 *)(vo_buf->tags + vo_buf->write_index * 0x27E40) = 2;
    *(volatile s32 *)&vo_buf->count += 1;
    *(volatile s32 *)&vo_buf->write_index = (*(volatile s32 *)&vo_buf->write_index + 1) % vo_buf->capacity;
    mp_enable_interrupts();
}
/* localdecomp:end func_L39_0060ACD0 */
