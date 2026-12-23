#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_004C4EF0 */
/* Returns the word at +0x18 of an SSL connection: what it is waiting on (2 write, 3 read, 4
   certificate lookup, as the error classification reads it). */
s32 ssl_want(void *ssl) {
    return (*(s32 *)((u8 *)ssl + 0x18));
}
/* localdecomp:end func_L39_004C4EF0 */
