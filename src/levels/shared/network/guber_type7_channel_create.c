#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"

typedef struct {
    u8 pad0[24];
    struct Moby *unk_18;
    u16 unk_1C;
    u8 pad1E[2];
    s32 unk_20;
    u8 pad24[8];
    u8 unk_2C;
} Type7ChannelGuber;
extern Type7ChannelGuber *guber_alloc(s32, s32, s32);
extern u8 *guber_type7_channel;

/* localdecomp:start func_L39_0066CDA0 */
extern s32 guber_client_index[];
/* Creates the special type-7 guber kept in `guber_type7_channel`, which carries the type-7 control
   events; it takes no part in elections. */
void guber_type7_channel_create(void) {
    u8 *guber = ((u8 * (*)(s32, s32, s32))guber_alloc)(7, guber_client_index[0], -2);
    guber_type7_channel = guber;
    guber[44] = 0;
}
/* localdecomp:end func_L39_0066CDA0 */
