#include "common.h"
#include "names/levels/level_39.h"

/* declared by functions of L39_004CA568.c, which this file was cut from */
typedef struct SslSessionListNode {
    u8 pad0[0x28];
    struct SslSessionListNode *f28;
    struct SslSessionListNode *f2C;
    u8 pad30[0xC4 - 0x30];
    struct SslSessionListNode *fC4;
    struct SslSessionListNode *fC8;
} SslSessionListNode;

/* localdecomp:start func_L39_004CBEE0 */
/* ssl_session_list_add: Move session to the front of cache, unlinking it first if necessary. */
void ssl_session_list_add(SslSessionListNode *cache, SslSessionListNode *session) {
    SslSessionListNode *head;
    if (session->fC8 != 0 && session->fC4 != 0) {
        ssl_session_list_remove(cache, session);
    }
    head = cache->f28;
    /* An empty list uses the addresses of the cache head and tail as sentinels. */
    if (head == 0) {
        cache->f28 = session;
        cache->f2C = session;
        session->fC4 = (SslSessionListNode *)&cache->f28;
        session->fC8 = (SslSessionListNode *)&cache->f2C;
    } else {
        session->fC8 = head;
        head->fC4 = session;
        session->fC4 = (SslSessionListNode *)&cache->f28;
        cache->f28 = session;
    }
}
/* localdecomp:end func_L39_004CBEE0 */

/* localdecomp:start func_L39_004CBF60 */
extern s32 ssl_ex_classes[];

/* ssl_global_classes: Return the shared SSL auxiliary data class table. */
s32 *ssl_global_classes(void) {
    return ssl_ex_classes;
}
/* localdecomp:end func_L39_004CBF60 */
