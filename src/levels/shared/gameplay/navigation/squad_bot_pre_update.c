#include "common.h"
#include "names/levels/data_40.h"
#include "names/levels/level_40.h"
#include "names/levels/shared.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) Vec4;
typedef struct Moby Moby;
typedef struct {
    u8 pad0[0x29C];
    s32 field_29C;
    u8 pad2A0[0x5C];
    s32 count;
    s32 field_300;
    s32 field_304;
    u8 pad308[8];
    Moby *items[1];
} Vars;
typedef struct {
    u8 pad0[0x354];
    s32 field_354;
    u8 pad358[8];
    Vec4 pos;
} VarsB;
struct Moby {
    u8 pad0[0x10];
    Vec4 pos;
    u8 field_20;
    u8 pad21[0x47];
    void *pVar;
};
typedef int u128_3F1460 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vec4_003F1538;

/* localdecomp:start func_L40_003F12A0 */
extern u8 mp_game_cameras[];
extern s32 ranger_bot_init_state(Moby *, s32);
extern void squad_collect_members(Moby *, s32);
extern f32 vec_distance_squared(void *, void *);
extern void moby_ground_probe(void *);
extern void unit_take_damage_common(Moby *, void *, s32, s32, s32);
extern void squad_bot_handle_messages(s32, Moby *);

/* squad_bot_pre_update: First part of the squad bot's frame: boot in state 0, set the draw flag, probe the ground when the bot is within 16 of `mp_game_cameras`, take damage and handle messages.
 * @param self the bot moby.
 * @param a1 its guber UID.
 * @return 1 when squad_bot_update must stop for this frame.
 */
s32 squad_bot_pre_update(Moby *moby, s32 uid) {
    u8 *pvar = moby->pVar;

    if (moby->field_20 == 0) {
        if (ranger_bot_init_state(moby, uid) != 0) {
            return 1;
        }
        if (*(s32 *)(pvar + 0x264) == 0x539) {
            squad_collect_members(moby, 0);
        }
    }
    *(u16 *)((u8 *)moby + 0x34) |= 0x1000;
    if (((u8 *)moby)[0x31] != 0) {
        if (vec_distance_squared(mp_game_cameras, &moby->pos) < 256.0f) {
            moby_ground_probe(moby);
            ((u8 *)moby)[0x6F] = 0xF;
        }
    }
    unit_take_damage_common(moby, pvar + 0x160, uid, 0, 0);
    squad_bot_handle_messages(uid, moby);
    return 0;
}
/* localdecomp:end func_L40_003F12A0 */
