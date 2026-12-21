#include "common.h"

typedef struct {
    u8 pad0[0x10];
    f32 x, y, z;
    u8 pad1c[0x34 - 0x1C];
    u16 flags;
} Obj_0048B8C0;
typedef struct {
    u8 pad0[0x30];
    f32 x, y, z;
    u8 pad3c[4];
} Ent_0048B8C0;
typedef struct {
    u8 pad0[0x10];
    u16 w;
    u8 pad12[0x0E];
} Slot_0048B8C0;

/* localdecomp:start func_L41_0048B8C0 */
extern s32 func_L03_0043C438(void *);
extern void func_L39_005F62A0(s32, s32);
__asm__(".extern D_L41_002490FC, 16");
extern Ent_0048B8C0 *D_L41_002490FC;
__asm__(".extern D_L41_002490F4, 16");
extern Slot_0048B8C0 *D_L41_002490F4;
extern Slot_0048B8C0 *D_L41_00249148[];
__asm__(".extern D_L41_00241120, 16");
extern s32 *D_L41_00241120;

/* effect_entry_place_at_moby: Finds the table entry of a moby (func_L03_0043C438), makes the moby visible, copies its position into the entry, sets the entry's value to 0x7F80 for every local player and starts sound 1 for it (func_L39_005F62A0). The twin of effect_entry_mark_active.
 * @param o the moby.
 */
void func_L41_0048B8C0(Obj_0048B8C0 *moby)
{
    s32 entry;
    s32 i;
    Ent_0048B8C0 *position_row;
    s32 *players;

    entry = func_L03_0043C438(moby);
    if (entry == -1) {
        return;
    }
    moby->flags |= 0x41;
    position_row = &D_L41_002490FC[entry];
    position_row->x = moby->x;
    position_row->y = moby->y;
    position_row->z = moby->z;
    D_L41_002490F4[entry].w = 0x7F80;
    players = D_L41_00241120;
    if (*players >= 2) {
        for (i = 1; i < *players; i++) {
            D_L41_00249148[i][entry].w = 0x7F80;
        }
    }
    func_L39_005F62A0(entry, 1);
}
/* localdecomp:end func_L41_0048B8C0 */
