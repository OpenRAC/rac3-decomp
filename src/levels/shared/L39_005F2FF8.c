#include "common.h"

typedef struct {
    u8 pad0[0x1C];
    u8 *f1C;
    u8 pad20[0x38];
    s32 f58;
    u8 pad5C[0x24];
} E_005F2FF8;

/* localdecomp:start func_L39_005F2FF8 */
extern E_005F2FF8 D_L39_001FE0E0[];
extern void func_L39_005F3088(s32);

/* Stops the sounds attached to a moby; with only_flagged set, only those with flag 4. Also
   clears the moby's byte at +0x6D to 0xFF. */
void func_L39_005F2FF8(u8 *moby, s32 only_flagged) {
    E_005F2FF8 *sound;
    s32 i;

    if (moby != 0) {
        sound = D_L39_001FE0E0;
        for (i = 0; i < 52; i++) {
            if (moby == sound->f1C) {
                if (only_flagged == 0 || (sound->f58 & 4)) {
                    func_L39_005F3088(i);
                }
            }
            sound++;
        }
        moby[0x6D] = 0xFF;
    }
}
/* localdecomp:end func_L39_005F2FF8 */

/* localdecomp:start func_L39_005F3088 */
extern u8 D_L39_001FE020_005F3088[];

/* Stops a sound slot: one waiting to start (state 7) is freed at once, an active one is marked
   to be stopped (state 4). */
void func_L39_005F3088(s32 slot) {
    u8 *sound;
    s32 state;
    if ((u32)slot < 0x34) {
        sound = D_L39_001FE020_005F3088 + slot * 0x80;
        state = sound[0xD0];
        if (state == 7) {
            *(s32 *)(sound + 0xDC) = 0;
            *(s32 *)(sound + 0x100) = 0;
            sound[0xD0] = 0;
            return;
        }
        if (state != 0 && state != 6) {
            sound[0xD0] = 4;
        }
    }
}
/* localdecomp:end func_L39_005F3088 */

/* localdecomp:start func_L39_005F30E0 */
typedef struct {
    u8 pad0[80];
    u8 b;
    u8 pad51[47];
} E_5F09E0;
typedef struct {
    u8 pad0[128];
    E_5F09E0 e[52];
} T_5F09E0;
extern T_5F09E0 D_L39_001FE020;
/* Returns the first free sound slot, or -1; without a moby only slots 0 to 41 are searched. */
s32 func_L39_005F30E0(s32 moby) {
    s32 limit = moby == 0 ? 42 : 52;
    s32 i;
    for (i = 0; i < limit; i++) {
        if (D_L39_001FE020.e[i].b == 0) {
            break;
        }
    }
    return i == limit ? -1 : i;
}
/* localdecomp:end func_L39_005F30E0 */

/* localdecomp:start func_L39_005F3138 */
#include "vu0.h"

typedef struct {
    u32 f0;
    u8 *f4;
    s16 f8;
    s16 fA;
    s16 fC;
    s16 fE;
    u8 f10;
    u8 p11[2];
    u8 f13;
    s32 f14;
    s32 f18;
    s32 f1C;
    vu0_v4 f20;
    vu0_v4 f30;
    s32 f40;
    u8 p44[0xC];
    f32 f50;
    s32 f54;
    s32 f58;
    u8 p5C[0x24];
} Slot_005F3138;
typedef struct {
    u8 p0[0xC0];
    Slot_005F3138 s[52];
} G_005F3138;
typedef struct { u8 b[0x460]; } Cam_005F3138;

extern G_005F3138 D_L39_001FE020_005F3138;
extern Cam_005F3138 D_L39_0024DE80[];
extern s32 D_L39_00242914;
__asm__(".extern D_L39_00242914, 16");
extern s32 D_L39_002410E8;
__asm__(".extern D_L39_002410E8, 16");
extern u8 D_001D8704_sda;
extern f32 func_0038CF00(void *, void *);
extern s32 func_L39_005F1130(void *, s32, f32, f32, f32);
extern s32 func_003A3DC8(void *, void *, void *, void *);
extern s32 func_L39_005B4398(s32);
extern s32 func_L39_005F30E0(s32);

/* Starts a sound from its definition at a moby or position: fills a free slot and picks a random
   pitch in range. Returns the slot, or -1 if it cannot be heard or no slot is free. */
s32 func_L39_005F3138(void *def, s32 flags, void *moby, s32 position, s32 volume) {
    u8 *sound_def = def;
    u8 *owner = moby;
    s32 audible_volume = 0;
    s32 slot;
    s32 i;
    s32 v;
    s32 is_global = sound_def[0x18] == 0;

    if ((flags & 4) ? is_global : (is_global ^ 1) != 0) {
        return -1;
    }
    slot = func_L39_005F30E0((s32)owner);
    if (slot >= 0) {
        D_L39_001FE020_005F3138.s[slot].f54 = 0;
        D_L39_001FE020_005F3138.s[slot].f4 = sound_def;
        D_L39_001FE020_005F3138.s[slot].f8 = *(u16 *)(sound_def + 0x1A);
        D_L39_001FE020_005F3138.s[slot].fA = -1;
        D_L39_001FE020_005F3138.s[slot].f50 = -1.0f;
        D_L39_001FE020_005F3138.s[slot].fC = volume;
        D_L39_001FE020_005F3138.s[slot].f1C = 0;
        D_L39_001FE020_005F3138.s[slot].f40 = 0;
        qzero(&D_L39_001FE020_005F3138.s[slot].f30);
        if (position != 0 || owner != 0) {
            if (owner != 0) {
                *(vu0_v4 *)((u8 *)&D_L39_001FE020_005F3138 + slot * 128 + 0xE0) = *(vu0_v4 *)(owner + 0x10);
                D_L39_001FE020_005F3138.s[slot].f20.z += 1.0f;
            } else {
                *(vu0_v4 *)((u8 *)&D_L39_001FE020_005F3138 + slot * 128 + 0xE0) = *(vu0_v4 *)position;
            }
        } else {
            flags |= 0x11;
            qzero(&D_L39_001FE020_005F3138.s[slot].f20);
        }
        if (!(flags & 0x10)) {
            if (D_L39_00242914 != 0) {
                for (i = 0; i < D_L39_00242914 + 1; i++) {
                    f32 d = func_0038CF00(&D_L39_001FE020_005F3138.s[slot].f20, &D_L39_0024DE80[i]);
                    f32 *q = (f32 *)D_L39_001FE020_005F3138.s[slot].f4;
                    audible_volume += func_L39_005F1130(q, 1, d, q[0], q[1]);
                }
                {
                    s32 lim = 0x400 - D_L39_002410E8;
                    if (audible_volume >= lim) {
                        audible_volume = lim;
                    }
                }
            } else {
                audible_volume = func_003A3DC8(&D_L39_001FE020_005F3138.s[slot], &D_L39_001FE020_005F3138.s[slot].f20, 0, 0);
            }
        } else {
            audible_volume = volume;
        }
        if (audible_volume < 0x20) {
            return -1;
        }
        D_L39_001FE020_005F3138.s[slot].f58 = flags;
        D_L39_001FE020_005F3138.s[slot].f10 = 7;
        D_L39_001FE020_005F3138.s[slot].fE = 0;
        v = *(s32 *)(sound_def + 0x14) == *(s32 *)(sound_def + 0x10) ? *(s32 *)(sound_def + 0x14) : func_L39_005B4398(*(s32 *)(sound_def + 0x14) - *(s32 *)(sound_def + 0x10)) + *(s32 *)(sound_def + 0x10);
        D_L39_001FE020_005F3138.s[slot].f14 = v;
        D_L39_001FE020_005F3138.s[slot].f0 = -1;
        D_L39_001FE020_005F3138.s[slot].f18 = 0;
        D_L39_001FE020_005F3138.s[slot].f13 = D_001D8704_sda++;
    } else {
        slot = -1;
    }
    return slot;
}
/* localdecomp:end func_L39_005F3138 */

/* localdecomp:start func_L39_005F33E0 */
extern s32 func_L39_005F3138(void *, s32, void *, s32, s32);

/* Plays sound number index from a moby's class sound list on that moby. Returns the slot or -1. */
s32 func_L39_005F33E0(s32 index, s32 flags, u8 *moby) {
    s32 class_data;
    s32 sound_table;
    s32 slot;
    u8 *sound;

    if (moby == 0) {
        return -1;
    }
    class_data = *(s32 *)(moby + 0x24);
    if (class_data == 0) {
        return -1;
    }
    sound_table = *(s32 *)(class_data + 0x28);
    if (sound_table == 0) {
        return -1;
    }
    class_data = *(u8 *)(class_data + 0xD);
    if (index >= class_data) {
        return -1;
    }
    slot = func_L39_005F3138((u8 *)(sound_table + index * 32), flags, moby, 0, 1024);
    if (slot >= 0) {
        sound = (u8 *)&D_L39_001FE020 + slot * 128;
        *(s32 *)(sound + 0xDC) = (s32)moby;
        *(s16 *)(sound + 0xCA) = (s16)index;
        *(s32 *)(sound + 0x108) = -1;
    }
    return slot;
}
/* localdecomp:end func_L39_005F33E0 */

/* localdecomp:start func_L39_005F3488 */
extern u8 D_L39_00272590[];
extern char *D_L39_00271B40[];
extern s32 func_L39_005F3138(void *, s32, void *, s32, s32);

/* Plays sound number index from the sound list of class number kind at an object. Returns the
   slot or -1. */
s32 func_L39_005F3488(s32 index, s32 flags, char *moby, s32 class_id) {
    char *header = D_L39_00271B40[D_L39_00272590[class_id]];
    char *sound_table;
    s32 slot;
    u8 *sound;

    if (header == 0) {
        return -1;
    }
    sound_table = *(char **)(header + 0x28);
    if (sound_table == 0) {
        return -1;
    }
    if (index >= (u8)header[0xD]) {
        return -1;
    }
    slot = func_L39_005F3138(sound_table + index * 32, flags, moby, 0, 0x400);
    if (slot >= 0) {
        sound = (u8 *)&D_L39_001FE020 + slot * 128;
        *(char **)(sound + 0xDC) = moby;
        *(s16 *)(sound + 0xCA) = index;
        *(s32 *)(sound + 0x108) = class_id;
    }
    return slot;
}
/* localdecomp:end func_L39_005F3488 */

/* localdecomp:start func_L39_005F3548 */
extern u8 D_001FE020[];
extern u8 *D_L39_0024BB6C;
__asm__(".extern D_L39_0024BB6C, 16");
extern s32 D_L39_00242918;
__asm__(".extern D_L39_00242918, 16");


/* Plays sound number index from the level's sound list, optionally on an object. Returns the
   slot or -1. */
s32 func_L39_005F3548(s32 index, s32 flags, void *moby) {
    s32 slot;
    u8 *sound;
    if (D_L39_0024BB6C == 0) return -1;
    if (index >= D_L39_00242918) {
        return -1;
    }
    slot = func_L39_005F3138(D_L39_0024BB6C + index * 32, flags, moby, 0, 0x400);
    if (slot >= 0) {
        sound = D_001FE020 + slot * 0x80;
        *(void **)(sound + 0xDC) = moby;
        *(s16 *)(sound + 0xCA) = index;
    }
    return slot;
}
/* localdecomp:end func_L39_005F3548 */
