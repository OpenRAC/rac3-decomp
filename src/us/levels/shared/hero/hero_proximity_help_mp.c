#include "common.h"
#include "version.h"
#include "names/us/levels/shared.h"
#include "structs/shared_hero_records.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_0065F000 */
typedef struct {
    f32 first;
    f32 second;
    f32 third;
    u8 flagC;
    u8 flagD;
    u8 flagE;
} HeroPositionMessageMp;


extern struct MpNetworkState mp_network_state_us;
extern void dme_send_app_us(s32, s32, s32, s32, s32, void *);

/* Builds a 16-byte payload from the vector, flag bytes of the object and a mode, flags and index,
 * and, when `mp_network_state_us` offset 0x170 is zero, sends it with `dme_send_app_us`. */
void hero_position_message_send_mp_us(struct HeroPositionMessageObject *object, f32 *vector, s32 mode, s8 index, s32 flags) {
    HeroPositionMessageMp payload;
    u8 base_flag;
    payload.flagD = object->unk_2544;
    payload.flagC = object->unk_44ED;
    base_flag = object->base_flag;
    payload.flagE = base_flag;
    if (mode != 0) {
        payload.flagE = base_flag | 0x40;
    }
    if (flags != 0) {
        payload.flagE |= 0x20;
    }
    payload.flagD |= (index + 1) << 4;
    payload.first = vector[0];
    payload.second = vector[1];
    payload.third = vector[2];
    if (mp_network_state_us.offline == 0) {
        dme_send_app_us(mp_network_state_us.reliable | 0x80, mp_network_state_us.connection, -1,
                        *(s32 *)BY_VERSION(0x00240764, 0x246CA4, 0x286F64), 0x10, &payload);
    }
}
/* localdecomp:end func_L39_0065F000 */
