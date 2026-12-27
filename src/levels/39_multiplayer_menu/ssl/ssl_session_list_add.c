#include "common.h"
#include "names/levels/level_39.h"
#include "structs/ssl_types.h"


/* localdecomp:start func_L39_004CBEE0 */
/* Move session to the front of cache, unlinking it first if necessary. */
void ssl_session_list_add(SslSessionListNode *cache, SslSessionListNode *session) {
    SslSessionListNode *head;
    if (session->next != 0 && session->session2 != 0) {
        ssl_session_list_remove(cache, session);
    }
    head = cache->session3;
    /* An empty list uses the addresses of the cache head and tail as sentinels. */
    if (head == 0) {
        cache->session3 = session;
        cache->session = session;
        session->session2 = (SslSessionListNode *)&cache->session3;
        session->next = (SslSessionListNode *)&cache->session;
    } else {
        session->next = head;
        head->session2 = session;
        session->session2 = (SslSessionListNode *)&cache->session3;
        cache->session3 = session;
    }
}
/* localdecomp:end func_L39_004CBEE0 */

/* localdecomp:start func_L39_004CBF60 */
extern s32 ssl_ex_classes[];

/* Return the shared SSL auxiliary data class table. */
s32 *ssl_global_classes(void) {
    return ssl_ex_classes;
}
/* localdecomp:end func_L39_004CBF60 */
