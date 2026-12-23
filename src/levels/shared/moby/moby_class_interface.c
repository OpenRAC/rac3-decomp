#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_005C1018 */
typedef struct {
    u8 data[36];
} Entry36;

extern s16 moby_interface_class_id_by_type[];
extern u8 moby_interface_index_by_type[];
extern u8 moby_interface_alt_index_by_type[];
extern Entry36 moby_class_interfaces[];

/* Returns the moby's 36-byte class interface entry, chosen by its byte +0x22 and by whether that
   entry's class id matches the moby's (+0xAA). */
Entry36 *moby_class_interface(u8 *moby) {
    u8 class_index = moby[34];
    if (moby_interface_class_id_by_type[class_index] != *(s16 *)(moby + 170)) {
        return &moby_class_interfaces[moby_interface_alt_index_by_type[class_index]];
    }
    return &moby_class_interfaces[moby_interface_index_by_type[class_index]];
}
/* localdecomp:end func_L39_005C1018 */
