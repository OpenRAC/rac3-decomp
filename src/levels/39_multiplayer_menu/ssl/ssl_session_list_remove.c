#include "common.h"
#include "names/levels/level_39.h"
#include "structs/ssl_types.h"

/* localdecomp:start func_L39_004CBE68 */

/* Detach session from the cache list, fixing the sentinel links at either end. */
void ssl_session_list_remove(SslSessionListNode *cache, SslSessionListNode *session)
{
    SslSessionListNode *next = session->next;
    SslSessionListNode *prev;

    /* Offsets 0xC4 and 0xC8 are the session links. The cache holds the head at 0x28 and tail at
     * 0x2C. */
    if (next != 0 && (prev = session->session2) != 0) {
        if (next == (SslSessionListNode *)&cache->session) {
            if (prev == (SslSessionListNode *)&cache->session3) {
                cache->session3 = 0;
                cache->session = 0;
            } else {
                cache->session = prev;
                session->session2->next = next;
            }
        } else if (prev == (SslSessionListNode *)&cache->session3) {
            cache->session3 = next;
            session->next->session2 = prev;
        } else {
            next->session2 = prev;
            session->session2->next = session->next;
        }
        session->next = 0;
        session->session2 = 0;
    }
}
/* localdecomp:end func_L39_004CBE68 */
