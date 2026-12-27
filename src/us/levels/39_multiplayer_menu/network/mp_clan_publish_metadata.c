#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_006D06F8 */
extern void mp_clan_format_metadata(void *);
extern void net_upload_clan_stats_us(s32, void *);

/* Fills a 256-byte buffer with `mp_clan_format_metadata` and passes it with the object's first field to
 * `net_upload_clan_stats_us`. */
void mp_clan_publish_metadata_us(s32 *object) {
    u8 buffer[0x100];
    mp_clan_format_metadata(buffer);
    net_upload_clan_stats_us(object[0], buffer);
}
/* localdecomp:end func_L39_006D06F8 */
