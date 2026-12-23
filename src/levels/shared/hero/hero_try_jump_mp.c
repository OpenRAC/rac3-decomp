#include "common.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

typedef struct {
    u8 pad0[8128];
    f32 hist[224];
    s32 head;
    s32 count;
} HeroHistoryView;
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef struct {
    u8 pad0[0x20];
    f32 m0[4][4];
    f32 m1[4][4];
    u8 pad[0x1A06 - 0xA0];
    u8 mode;
} HeroGravityFrame;
typedef struct {
    u8 pad[32];
    u8 m20[64];
    u8 m60[6662 - 96];
    u8 mode;
} HeroWallGravityView;

/* localdecomp:start func_L39_0062D7C8 */
typedef struct TryJumpHeroVtable {
    u8 pad0[0x34];
    void (*fn34)(void *, s32, s32, s32, s32);
} TryJumpHeroVtable;

typedef struct TryJumpPadView {
    u8 pad0[0x1A0];
    u32 w1A0;
} TryJumpPadView;

typedef union TryJumpDecodeBuf {
    u8 b[8];
    u32 w[2];
} TryJumpDecodeBuf;

typedef struct TryJumpHeroView {
    /* 0x000 */ u8 pad0[0x14];
    /* 0x014 */ TryJumpHeroVtable *vt;
    /* 0x018 */ u8 pad18[0x3E4 - 0x18];
    /* 0x3E4 */ s16 h3E4;
    /* 0x3E6 */ u8 pad3E6;
    /* 0x3E7 */ u8 b3E7;
    /* 0x3E8 */ u8 pad3E8[0x1310 - 0x3E8];
    /* 0x1310 */ s32 s1310;
    /* 0x1314 */ u8 pad1314[0x19E4 - 0x1314];
    /* 0x19E4 */ u8 b19E4;
    /* 0x19E5 */ u8 pad19E5[0x2468 - 0x19E5];
    /* 0x2468 */ f32 f2468;
    /* 0x246C */ u8 pad246C[0x2534 - 0x246C];
    /* 0x2534 */ TryJumpPadView *p2534;
    /* 0x2538 */ u8 pad2538[0x2544 - 0x2538];
    /* 0x2544 */ s32 s2544;
} TryJumpHeroView;

typedef struct TryJumpCameraTable {
    u8 pad0[0xA4];
    u8 bA4[4];
} TryJumpCameraTable;

extern TryJumpCameraTable mp_player_settings;
extern u8 hero_value_decode_table[];

extern s32 pad_pressed_within(s32, s32, void *, void *);
extern s32 pad_pressed_together(s32, s32, s32, s32, void *);
extern s32 hero_flip_window(void *);
extern s32 hero_pad_button_for_mp(s32, s32);
extern s32 hero_held_item_mp(void *);
extern s32 hero_push_direction_mp(void *);

/* Starts a jump if the jump button was pressed within the last window ticks: a flip jump (state
   0xB) with R1, or when strafing and pushing sideways or back, otherwise the normal jump (state
   7). Returns 1 if the state changed; with flip_only set it never does the normal jump. */
s32 hero_try_jump_mp(TryJumpHeroView *ratchet, s32 press_frames, s32 flip_only) {
    s32 pressed_at;
    s32 flip_window;

    if (pad_pressed_within(hero_pad_button_for_mp(0x40, ratchet->s2544), press_frames, &pressed_at, ratchet->p2534) == 0) {
        return 0;
    }
    flip_window = hero_flip_window(ratchet);
    if ((ratchet->p2534->w1A0 & hero_pad_button_for_mp(8, ratchet->s2544)) != 0 && flip_window > 0 &&
        (mp_player_settings.bA4[ratchet->s2544] != 2 || ratchet->b3E7 != 3) &&
        pad_pressed_together(hero_pad_button_for_mp(0x40, ratchet->s2544), 0x1F000, press_frames + flip_window, flip_window,
                          ratchet->p2534) != 0) {
        ratchet->vt->fn34(ratchet, 0xB, 1, 0, 1);
        return 1;
    }
    if (ratchet->h3E4 != 0 ||
        (ratchet->s1310 == 1 && pad_pressed_within(0x28, 2, 0, ratchet->p2534) != 0 &&
         hero_held_item_mp(ratchet) != 10)) {
        u8 *handle = &ratchet->b19E4;
        u32 value;
        s32 is_state_10;
        if (*handle == 0) {
            value = 0;
        } else {
            TryJumpDecodeBuf buf;
            u32 a;
            u32 b;
            s32 slot;
            s32 rotation;
            s32 column;
            s32 i;
            u8 *out_byte;

            slot = *handle;
            rotation = ((u32)handle - slot) & 7;
            column = slot + 1;
            out_byte = buf.b;
            for (i = 0; i < 40; i += 5) {
                *out_byte++ = hero_value_decode_table[column + ((rotation + i) & 7) * 255];
            }
            a = buf.w[0] ^ (u32)handle;
            b = buf.w[1] ^ a;
            buf.w[0] = a;
            buf.w[1] = b;
            value = b;
        }
        is_state_10 = value == 0x10;
        if (!is_state_10 && 0.9f < ratchet->f2468) {
            s32 direction = hero_push_direction_mp(ratchet);
            if (direction != 2 && !(mp_player_settings.bA4[ratchet->s2544] == 2 && direction == 3)) {
                ratchet->vt->fn34(ratchet, 0xB, 1, 0, 1);
                return 1;
            }
        }
    }
    if (flip_only != 0) {
        return 0;
    }
    ratchet->vt->fn34(ratchet, 7, 1, 0, 1);
    return 1;
}
/* localdecomp:end func_L39_0062D7C8 */
