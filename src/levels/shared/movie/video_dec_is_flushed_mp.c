#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0060A7D0 */
extern int level_video_dec_input_count(unsigned char *);
extern int mpeg_no_pending_pictures(void *);

/* from rac2-decomp's func_00351A38, renamed */
int video_dec_is_flushed_mp(void *a0) { int result = 0; if (!level_video_dec_input_count(a0)) result = mpeg_no_pending_pictures(a0) != 0; return result; }
/* localdecomp:end func_L39_0060A7D0 */
