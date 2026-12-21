#include "common.h"

/* declared by functions of L39_004CA568.c, which this file was cut from */
typedef struct S_004CBE68 {
    u8 pad0[0x28];
    struct S_004CBE68 *f28;
    struct S_004CBE68 *f2C;
    u8 pad30[0xC4 - 0x30];
    struct S_004CBE68 *fC4;
    struct S_004CBE68 *fC8;
} S_004CBE68;

/* localdecomp:start func_L39_004CBEE0 */
/* ssl_session_list_add: Move session to the front of cache, unlinking it first if necessary. */
void func_L39_004CBEE0(S_004CBE68 *cache, S_004CBE68 *session) {
    S_004CBE68 *head;
    if (session->fC8 != 0 && session->fC4 != 0) {
        func_L39_004CBE68(cache, session);
    }
    head = cache->f28;
    /* An empty list uses the addresses of the cache head and tail as sentinels. */
    if (head == 0) {
        cache->f28 = session;
        cache->f2C = session;
        session->fC4 = (S_004CBE68 *)&cache->f28;
        session->fC8 = (S_004CBE68 *)&cache->f2C;
    } else {
        session->fC8 = head;
        head->fC4 = session;
        session->fC4 = (S_004CBE68 *)&cache->f28;
        cache->f28 = session;
    }
}
/* localdecomp:end func_L39_004CBEE0 */

/* localdecomp:start func_L39_004CBF60 */
extern s32 D_L39_00465708[];

/* ssl_global_classes: Return the shared SSL auxiliary data class table. */
s32 *func_L39_004CBF60(void) {
    return D_L39_00465708;
}
/* localdecomp:end func_L39_004CBF60 */
