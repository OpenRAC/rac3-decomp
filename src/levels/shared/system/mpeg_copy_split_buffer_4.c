#include "common.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0060AB18 */
extern void *mp_memcpy(void *, const void *, unsigned int);

/* from rac2-decomp's func_00350460, renamed */
int mpeg_copy_split_buffer_level(char *dst1, int pos, char *dst2, int size, char *src1, int len1, char *src2, int len2)
{
    int rest;
    if (pos + size < len1 + len2)
        return 0;
    if (len1 >= pos) {
        mp_memcpy(dst1, src1, pos);
        mp_memcpy(dst2, src1 + pos, len1 - pos);
        mp_memcpy(dst2 + len1 - pos, src2, len2);
    } else {
        rest = pos - len1;
        if (len2 >= rest) {
            mp_memcpy(dst1, src1, len1);
            mp_memcpy(dst1 + len1, src2, rest);
            mp_memcpy(dst2, src2 + pos - len1, len2 - rest);
        } else {
            mp_memcpy(dst1, src1, len1);
            mp_memcpy(dst1 + len1, src2, len2);
        }
    }
    return len1 + len2;
}
/* localdecomp:end func_L39_0060AB18 */
