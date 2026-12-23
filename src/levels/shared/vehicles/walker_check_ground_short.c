#include "common.h"
#include "names/levels/shared.h"

typedef struct { u8 pad[0x10]; f32 x; f32 y; } WalkerMoby;
typedef struct {
    u8 pad[0xDC];
    f32 fDC;
    s16 hE0;
    s16 hE2;
    s16 hE4;
} MobyWalker;
typedef struct { u8 pad[16]; u8 sub[248 - 16]; f32 f; } S457;
typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L01_0045B538 */
extern void walker_probe_ground(u8 *, u8 *, f32);
extern u8 *moby_reaction_vars(u8 *);
extern void walker_restore_position(u8 *, u8 *);
extern s32 walker_inside_boundary(u8 *);
extern s32 walker_below_zone_height(u8 *, u8 *);
extern void damage_queue_add_unpushed(u8 *, s32, s32, u8 *, f32);

#define U8(p, o) (*(u8 *)((p) + (o)))
#define S16(p, o) (*(s16 *)((p) + (o)))
#define U16(p, o) (*(u16 *)((p) + (o)))
#define S32(p, o) (*(s32 *)((p) + (o)))
#define F32(p, o) (*(f32 *)((p) + (o)))

/* The shorter form of walker_check_ground used by walker_move_by: undoes a step onto flagged
   ground, keeps the moby on the ground, updates the grounded and airborne counts and boundary
   flags, and applies the water or death-zone kill. */
void walker_check_ground_short(u8 *moby, u8 *walker) {
    s32 blocked = 0;
    u8 *zone;
    f32 moby_z;
    f32 ground_z;

    walker_probe_ground(moby, walker, 0.0f);
    if (S32(walker, 216) != -1 && S16(walker, 192) != 0) {
        zone = moby_reaction_vars(moby);
        if (zone != 0 && U8(zone, 73) != 0 && U16(zone, 74) != 0 &&
            ((U16(zone, 74) >> S32(walker, 216)) & 1)) {
            blocked = 1;
            S32(walker, 148) |= 0x200;
        }
    }
    if (blocked) {
        walker_restore_position(moby, walker);
        walker_probe_ground(moby, walker, 0.0f);
    }
    moby_z = F32(moby, 24);
    ground_z = F32(walker, 144);
    if (moby_z <= ground_z) {
        if (ground_z <= moby_z - F32(walker, 168)) {
            F32(moby, 24) = ground_z;
        }
        U16(walker, 194) = 0;
        U16(walker, 192)++;
    } else {
        U16(walker, 192) = 0;
        U16(walker, 194)++;
    }
    if (S32(walker, 156) & 1) {
        if (walker_inside_boundary(moby)) {
            S32(walker, 156) &= ~1;
        } else {
            S32(walker, 148) |= 0x100;
        }
    }
    if (S32(walker, 56) & 0x200) {
        if (walker_below_zone_height(moby, walker)) {
            damage_queue_add_unpushed(moby, 0, 0x10000, moby + 16, 255.0f);
        }
    }
}
/* localdecomp:end func_L01_0045B538 */
