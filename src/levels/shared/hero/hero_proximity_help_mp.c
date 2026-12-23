#include "common.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    u8 b0C;
    u8 b0D;
    u8 b0E;
} S_006618D8;
typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 pad8[0x128 - 8];
    s32 w128;
    u8 pad12C[0x170 - 0x12C];
    s32 w170;
    u8 pad174[0x7D4 - 0x174];
    u8 b7D4;
} S_1A5CD0_006618D8;

/* localdecomp:start func_L39_006617C8 */
extern s32 func_L39_00648840(void *, s32);
extern void func_L39_00648A20(void *, s32, s32);
extern f32 func_L01_0040E570(void *, void *);
extern s32 D_L39_0024112C;
typedef struct { u8 pad0[0x18]; f32 f18; u8 pad1C[0x15]; u8 b31; u8 pad32[2]; u16 h34; } E_006617C8;
extern E_006617C8 *D_L39_00264B68[];

/* Every 64 frames, until profile flag 8 is set, looks through a list of up to 32 mobys for a
   visible one close to the hero (within 17 units across and no more than 3 below) and shows a
   help message for it. */
void func_L39_006617C8(u8 *hero) {
    s32 i;
    E_006617C8 *moby;
    if (D_L39_0024112C & 0x3F) return;
    if (D_L39_0024112C == 0) return;
    if (func_L39_00648840(hero, 8) != 0) return;
    for (i = 0; i < 32; i++) {
        moby = D_L39_00264B68[i];
        if (moby == 0) break;
        if (moby->b31 == 0) continue;
        if (moby->h34 & 1) continue;
        if (3.0f < *(f32 *)(hero + 0xA8) - moby->f18) continue;
        if (func_L01_0040E570(hero + 0xA0, (u8 *)moby + 0x10) < 289.0f) {
            func_L39_00648A20(hero, 8, 9);
        }
    }
}
/* localdecomp:end func_L39_006617C8 */

/* localdecomp:start func_L39_006618D8 */
extern void func_0014AD08(s32, s32, s32, s32, s32, void *);


extern S_1A5CD0_006618D8 D_001A5CD0;

/* Broadcasts a 16-byte message holding a position, the player index, a kind value, two of the
   hero's packet bytes and two flag bits. Does nothing when the network state word at +0x170 is
   set. */
void func_L39_006618D8(u8 *hero, f32 *position, s32 flag_40, s8 kind, s32 flag_20) {
    S_006618D8 message;
    u8 b;

    message.b0D = hero[0x2544];
    message.b0C = hero[0x44ED];
    b = hero[0x44EE];
    message.b0E = b;
    if (flag_40 != 0) {
        message.b0E = b | 0x40;
    }
    if (flag_20 != 0) {
        message.b0E |= 0x20;
    }
    message.b0D |= (kind + 1) << 4;
    message.f0 = position[0];
    message.f4 = position[1];
    message.f8 = position[2];
    if (D_001A5CD0.w170 == 0) {
        func_0014AD08(D_001A5CD0.b7D4 | 0x80, D_001A5CD0.w4, -1,
                    *(s32 *)0x2405E4, 0x10, &message);
    }
}
/* localdecomp:end func_L39_006618D8 */

/* localdecomp:start func_L39_00661988 */
extern s32 D_001A58D0[];
extern s32 D_001A5930[];
extern s32 D_001A5990[];
extern S_1A5CD0_006618D8 D_001A5CD0;

/* Copies the local player's three pairs of camera settings (invert y, invert x and speed) into
   his shared player data, and refreshes the timestamp there when it is more than 1200 ticks old. */
void func_L39_00661988(u8 *hero) {
    s32 player = *(s32 *)(hero + 0x2544);
    s32 *invert_y = &D_001A58D0[player];
    s32 *invert_x = &D_001A5930[player];
    s32 *speeds = &D_001A5990[player];
    u8 *info = *(u8 **)(*(u8 **)(hero + 0x2558) + 4);
    u8 *dest = info + 0x70;
    s32 i;
    s32 now;

    for (i = 0; i < 3; i++) {
        *(s32 *)(dest - 0x18) = invert_y[0];
        *(s32 *)(dest - 0xC) = invert_x[0];
        *(s32 *)(dest) = speeds[0];
        invert_y += 8;
        invert_x += 8;
        speeds += 8;
        dest += 4;
    }
    now = D_001A5CD0.w128;
    if (*(s32 *)(info + 0x4C) < now - 0x4B0) {
        *(s32 *)(info + 0x4C) = now;
    }
}
/* localdecomp:end func_L39_00661988 */
