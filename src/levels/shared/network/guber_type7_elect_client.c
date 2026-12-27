#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/mp_hero.h"

/* localdecomp:start func_L39_0066CB78 */
typedef union {
    u8 b[8];
    u32 w[2];
} ElectDecodeBuf;
typedef struct {
    /* 0x00 */ s32 unk_00;
    /* 0x04 */ s32 unk_04;
} ElectClientLink;
extern struct MpHero *mp_player_objects[] __attribute__((section(".sdata")));
extern u8 hero_value_decode_table[];

/* Reads the encrypted 32-bit value whose index byte is at q: gathers 8 table bytes chosen by the
   index and address, XORs them with the address and returns the second word, or 0 when the index
   is 0. */
static __inline__ u32 Dec_0066CB78(u8 *q) {
    ElectDecodeBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *out;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    out = buf.b;
    for (i = 0; i < 40; i += 5) {
        *out++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

/* Returns 1 when the encrypted value at q equals v. */
static __inline__ s32 DecEq_0066CB78(u8 *q, s32 value) {
    return Dec_0066CB78(q) == value;
}

/* Picks the client that decides a guber's controller: counts the players with a connected client
   and whose encrypted state is not 0x92, then takes the one at the UID's index modulo that count
   and returns its client index. */
s32 guber_type7_elect_client(void *guber) {
    u32 uid;
    u32 pick;
    s32 seen = -1;
    s32 count = 0;
    s32 i;
    u8 eligible;

    uid = *(u32 *)guber;
    pick = uid & 0xFFF;
    if ((uid & 0xF0000000) != 0xF0000000) {
        pick += uid >> 28;
    }
    for (i = 0; i < 8; i++) {
        struct MpHero *p = mp_player_objects[i];
        if (p != 0) {
            if ((eligible = !DecEq_0066CB78(&p->state, 0x92) && p->net_data != 0 && ((ElectClientLink *)p->net_data)->unk_04 != 0)) {
                count++;
            }
        }
    }
    pick = pick % count;
    for (i = 0; i < 8; i++) {
        struct MpHero *p = mp_player_objects[i];
        if (p != 0) {
            if ((eligible = !DecEq_0066CB78(&p->state, 0x92) && p->net_data != 0 && ((ElectClientLink *)p->net_data)->unk_04 != 0)) {
                seen++;
                if (seen == pick) {
                    break;
                }
            }
        }
    }
    return ((ElectClientLink *)mp_player_objects[i]->net_data)->unk_00;
}
/* localdecomp:end func_L39_0066CB78 */
