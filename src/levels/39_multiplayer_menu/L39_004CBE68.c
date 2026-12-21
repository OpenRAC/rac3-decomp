#include "common.h"

/* localdecomp:start func_L39_004CBE68 */
typedef struct S_004CBE68 {
    u8 pad0[0x28];
    struct S_004CBE68 *f28;
    struct S_004CBE68 *f2C;
    u8 pad30[0xC4 - 0x30];
    struct S_004CBE68 *fC4;
    struct S_004CBE68 *fC8;
} S_004CBE68;

/* ssl_session_list_remove: Detach session from the cache list, fixing the sentinel links at
 * either end. */
void func_L39_004CBE68(S_004CBE68 *cache, S_004CBE68 *session)
{
    S_004CBE68 *next = session->fC8;
    S_004CBE68 *prev;

    /* Offsets 0xC4 and 0xC8 are the session links. The cache holds the head at 0x28 and tail at
     * 0x2C. */
    if (next != 0 && (prev = session->fC4) != 0) {
        if (next == (S_004CBE68 *)&cache->f2C) {
            if (prev == (S_004CBE68 *)&cache->f28) {
                cache->f28 = 0;
                cache->f2C = 0;
            } else {
                cache->f2C = prev;
                session->fC4->fC8 = next;
            }
        } else if (prev == (S_004CBE68 *)&cache->f28) {
            cache->f28 = next;
            session->fC8->fC4 = prev;
        } else {
            next->fC4 = prev;
            session->fC4->fC8 = session->fC8;
        }
        session->fC8 = 0;
        session->fC4 = 0;
    }
}
/* localdecomp:end func_L39_004CBE68 */
