#include "common.h"

typedef struct { u8 pad[0x10]; f32 x; f32 y; } M_4574A0;
typedef struct {
    u8 pad[0xDC];
    f32 fDC;
    s16 hE0;
    s16 hE2;
    s16 hE4;
} S_4574A0;
typedef struct { u8 pad[16]; u8 sub[248 - 16]; f32 f; } S457;
typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L01_0045B538 */
extern void func_L01_0045B6C8(u8 *, u8 *, f32);
extern u8 *func_L01_00448FF0(u8 *);
extern void func_L01_0045B8F0(u8 *, u8 *);
extern s32 func_L01_0045D0B0(u8 *);
extern s32 func_L01_0045D158(u8 *, u8 *);
extern void func_L01_00446BC8(u8 *, s32, s32, u8 *, f32);

#define U8(p, o) (*(u8 *)((p) + (o)))
#define S16(p, o) (*(s16 *)((p) + (o)))
#define U16(p, o) (*(u16 *)((p) + (o)))
#define S32(p, o) (*(s32 *)((p) + (o)))
#define F32(p, o) (*(f32 *)((p) + (o)))

/* The shorter form of walker_check_ground used by walker_move_by: undoes a step onto flagged
   ground, keeps the moby on the ground, updates the grounded and airborne counts and boundary
   flags, and applies the water or death-zone kill. */
void func_L01_0045B538(u8 *moby, u8 *walker) {
    s32 blocked = 0;
    u8 *zone;
    f32 moby_z;
    f32 ground_z;

    func_L01_0045B6C8(moby, walker, 0.0f);
    if (S32(walker, 216) != -1 && S16(walker, 192) != 0) {
        zone = func_L01_00448FF0(moby);
        if (zone != 0 && U8(zone, 73) != 0 && U16(zone, 74) != 0 &&
            ((U16(zone, 74) >> S32(walker, 216)) & 1)) {
            blocked = 1;
            S32(walker, 148) |= 0x200;
        }
    }
    if (blocked) {
        func_L01_0045B8F0(moby, walker);
        func_L01_0045B6C8(moby, walker, 0.0f);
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
        if (func_L01_0045D0B0(moby)) {
            S32(walker, 156) &= ~1;
        } else {
            S32(walker, 148) |= 0x100;
        }
    }
    if (S32(walker, 56) & 0x200) {
        if (func_L01_0045D158(moby, walker)) {
            func_L01_00446BC8(moby, 0, 0x10000, moby + 16, 255.0f);
        }
    }
}
/* localdecomp:end func_L01_0045B538 */
