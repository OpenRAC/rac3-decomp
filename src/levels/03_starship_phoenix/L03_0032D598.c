#include "common.h"

typedef struct S_Foo_0032D228 {
    u8 pad0[0xF2];
    u16 f2;
    u8 f4;
    u8 pad1[0x108 - 0xF5];
    s32 f108;
} S_Foo_0032D228;

typedef struct S_0032D598 {
    u8 pad[0xB4];
    s32 cnt[16];
} S_0032D598;

typedef struct { u8 pad0[0x30]; u8 b30[0x40]; u8 b70[0x10]; } Ent_32CF78;
typedef struct { u8 pad0[0x68]; struct { u8 pad[0xD0]; s32 idx; } *p68; } Obj_32CF78;

/* localdecomp:start func_L03_0032D598 */
void *func_L03_0032F6A8();

/* Gives an enemy an attack token from its group's count. Returns 1 if it holds one (or is in
   token state 3), 0 if the controller is missing or none is left. */
s32 func_L03_0032D598(void *controller, u8 *member) {
    S_0032D598 *vars;
    s32 group;

    member = func_L03_0032F6A8(member);
    if (member[0x1C] == 1 || member[0x1C] == 3) {
        return 1;
    }
    if (controller != 0) {
        if (*(s16 *)((u8 *)controller + 0xAA) == 0x1936) {
            vars = *(S_0032D598 **)((u8 *)controller + 0x68);
            group = member[0x1D];
            if (vars->cnt[group] > 0) {
                goto body;
            }
        }
    }
    return 0;
body:
    member[0x1C] = 1;
    {
        s32 group_id = member[0x1D];
        vars->cnt[group_id] = vars->cnt[group_id] - 1;
    }
    return 1;
}
/* localdecomp:end func_L03_0032D598 */

/* localdecomp:start func_L03_0032D640 */
typedef struct S_0032D640 {
    u8 pad[0xB4];
    s32 cnt[16];
} S_0032D640;

void *func_L03_0032F6A8();

/* Clears an enemy's token state, returning its token to the group count if it held one. */
void func_L03_0032D640(void *controller, void *member) {
    u8 *block;
    if (controller != 0) {
        if (*(s16 *)((u8 *)controller + 0xAA) == 0x1936) {
            block = func_L03_0032F6A8(member);
            if (block[0x1C] != 1) {
                block[0x1C] = 0;
            } else {
                S_0032D640 *vars = *(S_0032D640 **)((u8 *)controller + 0x68);
                vars->cnt[block[0x1D]]++;
                block[0x1C] = 0;
            }
        }
    }
}
/* localdecomp:end func_L03_0032D640 */

/* localdecomp:start func_L03_0032D6B8 */
typedef struct S_0032D6B8 {
    char pad0[0xC];
    struct S_0032D6B8 *tgt;
    f32 f10;
    f32 f14;
    char pad1[0x1C - 0x18];
    u8 t1C;
} S_0032D6B8;
typedef struct S_0032D6B8b {
    char pad0[0x10];
    f32 f10;
    f32 f14;
    char pad1[0x21 - 0x18];
    u8 idx;
    char pad2[0xAA - 0x22];
    short hAA;
} S_0032D6B8b;
extern int D_L03_0021C620_0032D6B8[];
extern char *D_L03_001DF99C_0032D6B8;
__asm__(".extern D_L03_001DF99C_0032D6B8, 16");
extern int D_001DF9D8_sda;
__asm__(".extern D_001DF9D8_sda, 4");
S_0032D6B8 *func_L03_0032F6A8_func_L03_0032D6B8();
f32 func_L03_0032FB70(f32 a);
f32 func_0038D160(f32 a, f32 b);
f32 func_0038DAB8(f32 a, f32 b);

/* Sets the angle an enemy should take around its target. If other group members of its class
   share that target and token state, the angle moves to the middle of the gap between the
   nearest neighbors; otherwise it stays at the current bearing. */
void func_L03_0032D6B8(S_0032D6B8b *moby) {
    S_0032D6B8 *block;
    S_0032D6B8 *other_block;
    S_0032D6B8b *other;
    short *member;
    f32 gap_one_way, gap_other_way, bearing, difference, turn_one_way, turn_other_way;
    block = func_L03_0032F6A8_func_L03_0032D6B8(moby);
    gap_one_way = 100.0f;
    gap_other_way = gap_one_way;
    if (block->tgt != 0) {
        block->f10 = func_0038D160(moby->f10 - block->tgt->f10, moby->f14 - block->tgt->f14);
        bearing = func_L03_0032FB70(block->f10);
        if (moby->idx == 0xFF) {
            goto same;
        }
        member = (short *)D_L03_0021C620_0032D6B8[moby->idx];
        for (; moby->idx != 0xFF && D_001DF9D8_sda >= moby->idx && member != 0 &&
               (member[-1] >= 0 || member == (short *)D_L03_0021C620_0032D6B8[moby->idx]); member++) {
            other = (S_0032D6B8b *)(D_L03_001DF99C_0032D6B8 + ((*(unsigned short *)member & 0x7FFF) << 8));
            if (other == 0) break;
            if (other == moby) continue;
            if (other->hAA != moby->hAA) continue;
            other_block = func_L03_0032F6A8_func_L03_0032D6B8(other);
            if (block->tgt != other_block->tgt) continue;
            if (block->t1C != other_block->t1C) continue;
            difference = bearing - func_L03_0032FB70(other_block->f10);
            turn_one_way = func_L03_0032FB70(difference);
            turn_other_way = func_L03_0032FB70(-difference);
            if (turn_one_way < gap_one_way) gap_one_way = turn_one_way;
            if (turn_other_way < gap_other_way) gap_other_way = turn_other_way;
        }
        if (10.0f < gap_one_way) goto same;
        block->f14 = func_0038DAB8(block->f10, (gap_other_way - gap_one_way) * 0.5f);
        return;
same:
        block->f14 = block->f10;
    }
}
/* localdecomp:end func_L03_0032D6B8 */

/* localdecomp:start func_L03_0032D8C0 */
extern u16 *D_L03_0021C620[];
extern u8 *D_L03_001DF99C;
__asm__(".extern D_L03_001DF99C, 16");
extern s32 D_L03_001DF9D8;

/* Returns the enemy's place in the attack order: -1 in token states 2 and 3, its existing place
   if it has one, else one more than the highest among its class's token holders in the group. */
s32 func_L03_0032D8C0(u8 *moby) {
    s32 highest;
    u16 *member;
    u8 *other;
    u8 *block;

    block = func_L03_0032F6A8(moby);
    if ((u8)(block[0x1C] - 2) < 2) return -1;
    if (*(s16 *)(block + 0x1A) != -1) return *(s16 *)(block + 0x1A);
    highest = -1;
    member = D_L03_0021C620[moby[0x21]];
    while (moby[0x21] != 0xFF && moby[0x21] <= D_L03_001DF9D8 && member != 0 &&
           ((s16)member[-1] >= 0 || member == D_L03_0021C620[moby[0x21]])) {
        other = D_L03_001DF99C + ((*member & 0x7FFF) << 8);
        if (other == 0) break;
        if (other != moby && *(s16 *)(other + 0xAA) == *(s16 *)(moby + 0xAA) && other[0x20] != 1) {
            block = func_L03_0032F6A8(other);
            if (block[0x1C] == 1) {
                s16 order = *(s16 *)(block + 0x1A);
                if (highest < order) highest = order;
            }
        }
        member++;
    }
    return highest + 1;
}
/* localdecomp:end func_L03_0032D8C0 */
