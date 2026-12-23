#include "common.h"

typedef struct {
    s32 f0;
    u8 *tags;
    s32 write_index;
    s32 count;
    s32 capacity;
} S_0060ACD0;

/* localdecomp:start func_L39_0060ACD0 */
extern void func_12CD60(void *);
extern void func_12CDB0(void);


/* Commits the frame just decoded: marks it ready (status 2), then advances the write index and
   count with interrupts off. */
void func_L39_0060ACD0(S_0060ACD0 *vo_buf) {
    func_12CD60(vo_buf);
    *(s32 *)(vo_buf->tags + vo_buf->write_index * 0x27E40) = 2;
    *(volatile s32 *)&vo_buf->count += 1;
    *(volatile s32 *)&vo_buf->write_index = (*(volatile s32 *)&vo_buf->write_index + 1) % vo_buf->capacity;
    func_12CDB0();
}
/* localdecomp:end func_L39_0060ACD0 */
