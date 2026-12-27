#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/shared_movie_records.h"

/* localdecomp:start func_L39_0059A280 */
extern void *mp_memset(void *, s32, s32);

/* from rac4-decomp's func_0045C768, renamed */
void movie_queue_reset_mp(struct MovieQueueResetRecord *p)
{
    p->unk_58 = 0;
    p->unk_5C = 0;
    p->unk_60 = 0;
    mp_memset(p->unk_08, 0xcd, 0x50);
    p->unk_68 = 1;
    p->unk_6C = 0;
}
/* localdecomp:end func_L39_0059A280 */
