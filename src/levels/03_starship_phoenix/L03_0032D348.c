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

/* declared by functions of L03_0032CED0.c, which this file was cut from */
extern s32 func_L03_0032D348(void *p, s32 i);

/* localdecomp:start func_L03_0032D348 */
typedef struct S_0032D348 {
    char pad[0xA8];
    s32 idx[3];
    s32 cnt[16];
} S_0032D348;
extern u16 *D_L03_0021C620[];
extern u8 *D_L03_001DF99C;
__asm__(".extern D_L03_001DF99C, 16");
extern s32 D_L03_001DF9D8;
extern char D_L03_001A4C60[];
void *func_L03_0032F6A8();
f32 func_0038CF38();
void func_L03_0032D640(void *arg0, void *arg1);
s32 func_L03_0032D598(void *arg0, u8 *arg1);

/* Hands attack tokens of one enemy group to the member nearest the hero, taking the token from
   the farthest holder when none is free. Returns 1 if the group has a member in moby state 4 or
   higher. */
s32 func_L03_0032D348(void *controller, s32 group) {
    S_0032D348 *vars = *(S_0032D348 **)((char *)controller + 0x68);
    s32 none_free = vars->cnt[group] < 1;
    s32 any_left = 0;
    u8 *farthest_holder = 0, *nearest = 0;
    f32 farthest_distance = -1.0f, nearest_distance = 10000000.0f;
    u16 *member = D_L03_0021C620[vars->idx[group]];
    while ((vars->idx[group] & 0xFF) != 0xFF && D_L03_001DF9D8 >= vars->idx[group] && member != 0 &&
           ((s16)member[-1] >= 0 || member == D_L03_0021C620[vars->idx[group]])) {
        u8 *member_moby = D_L03_001DF99C + ((*member & 0x7FFF) << 8);
        u8 *block;
        f32 distance;
        if (member_moby == 0) break;
        if (member_moby[0x20] >= 4) {
            block = func_L03_0032F6A8(member_moby);
            if (block[0x1D] == group) {
                any_left = 1;
                if (block[0x1C] != 3) {
                    distance = func_0038CF38(member_moby + 0x10, D_L03_001A4C60);
                    if (distance < nearest_distance) { nearest = member_moby; nearest_distance = distance; }
                    if (none_free && block[0x1C] == any_left && farthest_distance < distance) { farthest_holder = member_moby; farthest_distance = distance; }
                }
            }
        }
        member++;
    }
    if (nearest != 0) {
        u8 *block = func_L03_0032F6A8(nearest);
        if (block[0x1C] != 1) {
            if (farthest_holder != 0) func_L03_0032D640(controller, farthest_holder);
            func_L03_0032D598(controller, nearest);
        }
    }
    return any_left;
}
/* localdecomp:end func_L03_0032D348 */
