#include "common.h"
#include "names/us/levels/level_39.h"

/* localdecomp:start func_L39_006D06F8 */
extern void mp_clan_format_metadata(void *);
extern void func_00197008(s32, void *);

/* Fills a 256-byte buffer with `mp_clan_format_metadata` and passes it with the object's first field to
 * func_00197008. */
void mp_clan_publish_metadata_us(s32 *object) {
    u8 buffer[0x100];
    mp_clan_format_metadata(buffer);
    func_00197008(object[0], buffer);
}
/* localdecomp:end func_L39_006D06F8 */
