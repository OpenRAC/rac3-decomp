#include "common.h"

/* localdecomp:start func_L39_0062BC30 */
typedef union {
    u8 b[8];
    u32 w[2];
} Buf_0062BC30;

typedef struct {
    u8 pad0[0x23];
    u8 b23;
} Obj_0062BC30;

typedef struct {
    u8 pad0[0x748];
    Obj_0062BC30 *objs[2];
    u8 pad750[4];
    s32 w754;
    u8 pad758[0x1A0B - 0x758];
    u8 b1A0B;
    u8 pad1A0C[0x1A17 - 0x1A0C];
    u8 b1A17;
} G_0062BC30;

extern u8 D_L39_004997E0[];
extern s32 func_L39_00631A20(void *, s32, f32 *);

/* Returns flags saying whether the hero's body animation layer idx is needed while the moby
   plays sequence k: 0 no; 0x40, 1 or 0x20 are the reasons, which func_L39_0062BF58 treats
   differently. */
s32 func_L39_0062BC30(G_0062BC30 *hero, s32 layer, s32 sequence) {
    s32 flags;
    f32 twist;
    Obj_0062BC30 *weapon_layer;
    u8 mode;
    u8 mode_again;
    Buf_0062BC30 buf;
    u8 *handle;
    u32 key;
    u32 word;
    s32 slot;
    s32 rotation;
    s32 column;
    s32 i1;
    u8 *out;
    u8 *handle_2;
    u32 key_2;
    u32 word_2;
    s32 slot_2;
    s32 rotation_2;
    s32 column_2;
    s32 i2;
    u8 *out_2;

    flags = 0;
    handle = &hero->b1A17;
    if (*handle == 0) {
        mode = 0;
    } else {
        slot = *handle;
        rotation = ((u32)handle - slot) & 7;
        column = slot + 1;
        out = buf.b;
        for (i1 = 0; i1 < 24; i1 += 3) {
            *out++ = D_L39_004997E0[column + ((rotation + i1) & 7) * 255];
        }
        key = buf.w[0] ^ (u32)handle;
        word = buf.w[1] ^ key;
        buf.w[0] = key;
        buf.w[1] = (word >> 16) / (((word ^ (word >> 16)) << 16) + 1);
        mode = buf.b[4];
    }
    if (mode != 0 && hero->b1A0B == 0) {
        if (layer == 0) {
            goto done;
        }
        handle_2 = &hero->b1A17;
        if (*handle_2 == 0) {
            mode_again = 0;
        } else {
            slot_2 = *handle_2;
            rotation_2 = ((u32)handle_2 - slot_2) & 7;
            column_2 = slot_2 + 1;
            out_2 = buf.b;
            for (i2 = 0; i2 < 24; i2 += 3) {
                *out_2++ = D_L39_004997E0[column_2 + ((rotation_2 + i2) & 7) * 255];
            }
            key_2 = buf.w[0] ^ (u32)handle_2;
            word_2 = buf.w[1] ^ key_2;
            buf.w[0] = key_2;
            buf.w[1] = (word_2 >> 16) / (((word_2 ^ (word_2 >> 16)) << 16) + 1);
            mode_again = buf.b[4];
        }
        if ((mode_again ^ 2) == 0) {
            goto done;
        }
    }
    if (sequence != 0x28) {
        weapon_layer = hero->objs[layer];
        if (weapon_layer == 0 || weapon_layer->b23 != 0x32 || hero->w754 != 0) {
            flags = 0x40;
        }
    }
done:
    if (flags != 0 && sequence >= 0x17) {
        flags = 1;
    }
    twist = 0.0f;
    if (func_L39_00631A20(hero, sequence, &twist) != 0 && flags == 0) {
        flags = 0x20;
    }
    return flags;
}
/* localdecomp:end func_L39_0062BC30 */
