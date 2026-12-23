#include "common.h"

/* declared by functions of L39_0054A250.c, which this file was cut from */
typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad22[0x28 - 0x22];
    f32 f28;
    u8 pad2C[0x80 - 0x2C];
} T_0054A250;
extern s32 func_L39_00648AE0(void *, s32);
extern T_0054A250 D_L39_0049C890[];

/* localdecomp:start func_L39_0054C2B0 */
typedef int u128_0054C2B0 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x2544];
    s32 w2544;
} A_0054C2B0;
typedef struct {
    u8 pad0[0x2548];
    s32 w2548;
} B_0054C2B0;
typedef struct {
    u8 pad0[0x54];
    s32 w54;
    A_0054C2B0 *p58;
} S_0054C2B0;
typedef struct {
    u8 pad0[0x10];
    u128_0054C2B0 pos;
    u8 pad20[0x68 - 0x20];
    S_0054C2B0 *p68;
} O_0054C2B0;
typedef struct {
    u8 pad0[0x21];
    s8 b21;
    u8 pad22[0x34 - 0x22];
    f32 f34;
    u8 pad38[0x80 - 0x38];
} T_0054C2B0;

extern void func_0038CE20(u128_0054C2B0 *, u128_0054C2B0 *, f32);
extern void func_L39_005FFDF8(s32);
extern void func_L39_005FFE78(void);
extern s32 func_003D4D00(void *, f32, s32, void *, s32);
extern void func_L01_00447718(void *, void *, void *, s32, void *, s32, s32, s32, s32, f32, f32, f32);
extern B_0054C2B0 *D_L39_0024CE20[2];
__asm__(".extern D_L39_0024CE20, 16");
extern u8 D_L39_002637C0[];

/* Returns the weapon table row of weapon_id, or its upgraded row when the hero has the upgrade. */
static inline T_0054C2B0 *TabGet_0054C2B0(void *hero, s32 weapon_id) {
    T_0054C2B0 *row;
    if (func_L39_00648AE0(hero, weapon_id)) {
        row = &((T_0054C2B0 *)D_L39_0049C890)[((T_0054C2B0 *)((u8 *)D_L39_0049C890 + (weapon_id << 7)))->b21];
    } else {
        row = (T_0054C2B0 *)((u8 *)D_L39_0049C890 + (weapon_id << 7));
    }
    return row;
}

/* from func_L01_00384E68 */
/* Explodes a rocket: gathers the mobys within 4 units and applies blast damage, with the splash
   radius from the weapon table. remote_forced non-zero clears bit 0 of the damage flags. */
void func_L39_0054C2B0(O_0054C2B0 *rocket, u128_0054C2B0 *up, void *hit_moby, s32 remote_forced) {
    u128_0054C2B0 back;
    u128_0054C2B0 centre;
    S_0054C2B0 *pvars = rocket->p68;
    u128_0054C2B0 *pos;
    B_0054C2B0 *player;
    f32 splash_radius;
    s32 count;
    s32 player_index;
    s32 damage_flags;
    u128_0054C2B0 *cp;

    func_0038CE20(&back, up, -3.0f);
    splash_radius = TabGet_0054C2B0(pvars->p58, 4)->f34;
    pos = &rocket->pos;
    player_index = pvars->p58->w2544;
    player = D_L39_0024CE20[player_index];
    player_index = -1;
    if (player != 0) {
        player_index = player->w2548;
    }
    func_L39_005FFDF8(player_index);
    count = func_003D4D00(pos, 4.0f, 0x10, rocket, 0);
    func_L39_005FFE78();
    cp = &centre;
    centre = rocket->pos;
    damage_flags = remote_forced ? 0x1010000 : 0x1010001;
    func_L01_00447718(rocket, cp, D_L39_002637C0, count, hit_moby, damage_flags, 3, 1, -1, splash_radius, (f32)pvars->w54, 1.0f);
}
/* localdecomp:end func_L39_0054C2B0 */
