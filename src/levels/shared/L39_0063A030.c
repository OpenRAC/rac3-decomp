#include "common.h"

/* localdecomp:start func_L39_0063A030 */
extern void func_L39_005F33E0(s32, s32, s32);

/* Plays a sound on the multiplayer hero's moby with the given flags. */
void func_L39_0063A030(u8 *hero, s32 sound, s32 flags) {
    func_L39_005F33E0(sound, flags, *(s32 *)(hero + 9508));
}
/* localdecomp:end func_L39_0063A030 */

/* localdecomp:start func_L39_0063A058 */
extern void func_L39_005F33E0(s32, s32, s32);
typedef struct {
    u8 pad0[0xD0];
    u8 bD0;
    u8 padD1[0xB];
    s32 wDC;
} S_637810_Ent;

typedef struct {
    u8 pad0[0x80];
} S_637810_Slot;

typedef struct {
    u8 pad0[0x2400];
    s32 handles[9];
    s32 keys[9];
} S_637810;

extern S_637810_Slot D_L39_001FE020[];

/* Keeps looping sound slot loop of the hero playing on a moby: starts it unless the stored sound
   slot is still in use by that moby, and remembers the moby. */
void func_L39_0063A058(S_637810 *hero, s32 loop, s32 moby, s32 sound) {
    s32 handle = hero->handles[loop];
    if (handle != -1) {
        S_637810_Ent *slot = (S_637810_Ent *)&D_L39_001FE020[handle];
        if (slot->wDC == moby && slot->bD0 != 0) {
            goto done;
        }
    }
    hero->handles[loop] = ((s32 (*)(s32, s32, s32))func_L39_005F33E0)(sound, 4, moby);
done:
    hero->keys[loop] = moby;
}
/* localdecomp:end func_L39_0063A058 */

/* localdecomp:start func_L39_0063A0F0 */
extern void func_L39_005F3088(s32);

/* Stops all nine of the hero's looping sounds: each is stopped if its sound slot still belongs
   to the remembered moby (or the hero's own), and its handle cleared. */
void func_L39_0063A0F0(S_637810 *hero) {
    s32 loop;
    for (loop = 0; loop < 9; loop++) {
        if (hero->keys[loop] != 0) {
            if (hero->handles[loop] != -1) {
                S_637810_Ent *slot = (S_637810_Ent *)&D_L39_001FE020[hero->handles[loop]];
                if (slot->wDC == hero->keys[loop] && slot->bD0 != 0) {
                    func_L39_005F3088(hero->handles[loop]);
                }
            }
            hero->handles[loop] = -1;
        } else {
            if (hero->handles[loop] != -1) {
                S_637810_Ent *slot = (S_637810_Ent *)&D_L39_001FE020[hero->handles[loop]];
                if (slot->wDC == *(s32 *)((u8 *)hero + 0x2524) && slot->bD0 != 0) {
                    func_L39_005F3088(hero->handles[loop]);
                }
            }
            hero->handles[loop] = -1;
        }
    }
}
/* localdecomp:end func_L39_0063A0F0 */

/* localdecomp:start func_L39_0063A1E8 */
typedef struct {
    s16 f0;
    s16 f2;
    s16 f4;
    s16 f6;
} Type1;
/* from rac4-decomp's func_0051FD70 */
void func_L39_0063A1E8(char *hero, s32 sound, s32 delay, s32 flags)
{
    Type1 *slot = (Type1 *)(hero + 0x23F0);
    s32 i = 0;
    do {
        i++;
        if (!slot->f0) {
            slot->f0 = 1;
            slot->f6 = flags;
            slot->f4 = delay;
            slot->f2 = sound;
            return;
        }
        slot++;
    } while (i < 2);
}
/* localdecomp:end func_L39_0063A1E8 */

/* localdecomp:start func_L39_0063A230 */
extern void func_L39_0063A4E0(u8 *p, s32 a, s32 b, s32 en, s32 t);
extern void func_L39_0063A030(u8 *a0, s32 a1, s32 a2);
typedef struct {
    s16 active;
    s16 type;
    s16 timer;
    s16 arg;
} Slot_6379E8;

typedef struct {
    u8 pad0[891];
    u8 b891;
    u8 pad1[9200 - 892];
    Slot_6379E8 slots[2];
} Self_6379E8;

extern s32 func_0038CB00(s16 *timer);

/* Ticks the two queued sounds and plays each when its delay runs out; sound 0x1C plays a
   footstep (func_L39_0063A4E0) instead. */
void func_L39_0063A230(Self_6379E8 *hero) {
    s32 i;
    for (i = 0; i < 2; i++) {
        if (func_0038CB00(&hero->slots[i].timer) == 2) {
            hero->slots[i].active = 0;
            if (hero->slots[i].type == 28) {
                ((void (*)(Self_6379E8 *hero, s32 a, s32 b, s32 c, s32 d))func_L39_0063A4E0)(hero, hero->b891, 1, 1, 50);
            } else {
                ((void (*)(Self_6379E8 *hero, s32 type, s32 arg))func_L39_0063A030)(hero, hero->slots[i].type, hero->slots[i].arg);
            }
        }
    }
}
/* localdecomp:end func_L39_0063A230 */

/* localdecomp:start func_L39_0063A2E8 */
/* Plays a footstep for one foot and queues another 6 frames later, probably the landing sound. */
void func_L39_0063A2E8(u8 *hero) {
    func_L39_0063A4E0(hero, hero[0x37B], 0, 1, 50);
    func_L39_0063A1E8((char *)hero, 0x1C, 6, 0);
}
/* localdecomp:end func_L39_0063A2E8 */

/* localdecomp:start func_L39_0063A330 */
extern void func_L39_005F33E0(s32, s32, s32);

/* Plays a sound on the hero's moby chosen by that moby's class (+0xAA), probably a per-skin
   sound; unlisted classes get sound 0x13. */
void func_L39_0063A330(u8 *hero) {
    s32 sound;

    switch (*(s16 *)(*(u8 **)(hero + 0x2524) + 0xAA)) {
    case 0x1E69:
        sound = 0x1B;
        break;
    case 0x18CB:
    case 0x1ADC:
    case 0x1CFD:
    case 0x1E59:
    case 0x1E7A:
        sound = 0x1C;
        break;
    case 0x1CFB:
    case 0x1CFC:
        sound = 0x1D;
        break;
    case 0x1E68:
        sound = 0x1E;
        break;
    case 0x1E07:
        sound = 0x1F;
        break;
    case 0x16DB:
        sound = 0x20;
        break;
    case 0x18CD:
    case 0x1CFE:
    case 0x1E4C:
    case 0x1E4D:
    case 0x1E83:
        sound = 0x21;
        break;
    case 0x1E65:
        sound = 0x22;
        break;
    case 0x18CC:
        sound = 0x23;
        break;
    case 0x18CF:
        sound = 0x24;
        break;
    case 0x171C:
    default:
        sound = 0x13;
        break;
    }
    func_L39_005F33E0(sound, 0, *(s32 *)(hero + 0x2524));
}
/* localdecomp:end func_L39_0063A330 */

/* localdecomp:start func_L39_0063A4E0 */
extern void func_L39_005F3668(s32, s32, s32, s32, s32, s32);
/* If enabled, starts a footstep sound (func_L39_005F3668) on the hero's moby for the given
   surface and foot, with volume in thirtieths; the worn item 14 (+0x4C8) selects a variant. */
void func_L39_0063A4E0(u8 *hero, s32 surface, s32 foot, s32 enabled, s32 volume) {
    s32 boots;
    if (enabled) {
        boots = 0;
        if (*(s32 *)(hero + 0x4A0)) {
            boots = *(s32 *)(hero + 0x4C8) == 14;
        }
        volume = (volume << 10) / 30;
        func_L39_005F3668(surface, foot, boots, 0, *(s32 *)(hero + 0x2524), volume);
    }
}
/* localdecomp:end func_L39_0063A4E0 */

/* localdecomp:start func_L39_0063A540 */
typedef union Buf_0063A540 {
    u8 b[8];
    u32 w[2];
} Buf_0063A540;

extern u8 D_L39_004997E0[];
extern s32 func_L39_00632C48(void *, f32);
extern void func_L39_0063A4E0(u8 *p, s32 a, s32 b, s32 en, s32 t);

/* Reads the protected state word whose one-byte handle is given (0 for an empty handle). */
static __inline__ s32 get_state_0063A540(u8 *handle) {
    Buf_0063A540 buf;
    u8 *dst;
    s32 m;
    s32 k;
    s32 n;
    s32 i;
    long t;

    t = *handle;
    if (t == 0) {
        return 0;
    }
    n = *handle;
    m = n + 1;
    k = ((s32)handle - n) & 7;
    dst = buf.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)handle;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/* Plays the multiplayer hero's footsteps: in state type 1, fires a footstep on each foot's frame
   of the walking animations (sequences 3, 4 and 20), plus one at frame 18 of state 2. */
void func_L39_0063A540(u8 *hero) {
    s32 surface;

    if ((get_state_0063A540(hero + 0x19E6) ^ 1) != 0) {
        return;
    }
    if ((get_state_0063A540(hero + 0x19E4) ^ 2) == 0 && *(s32 *)(hero + 0x2F0) < 12) {
        return;
    }
    surface = hero[0x37B];
    if ((get_state_0063A540(hero + 0x19E4) ^ 2) == 0 && *(s32 *)(hero + 0x2F0) == 18) {
        func_L39_0063A4E0(hero, surface, 0, 1, 30);
    }
    switch (*(u8 *)(*(u8 **)(hero + 0x2524) + 0x43)) {
    case 3:
        if (*(s32 *)(hero + 0x61C) != 0) {
            return;
        }
        if (func_L39_00632C48(hero, 49.5f)) {
            func_L39_0063A4E0(hero, surface, 0, 1, 30);
        }
        if (func_L39_00632C48(hero, 17.0f)) {
            func_L39_0063A4E0(hero, surface, 1, 1, 30);
        }
        break;
    case 4:
        if (*(s32 *)(hero + 0x61C) != 0) {
            return;
        }
        if (func_L39_00632C48(hero, 12.5f)) {
            func_L39_0063A4E0(hero, surface, 0, 1, 30);
        }
        if (func_L39_00632C48(hero, 1.0f)) {
            func_L39_0063A4E0(hero, surface, 1, 1, 30);
        }
        break;
    case 20:
        if (*(s32 *)(hero + 0x61C) != 0) {
            return;
        }
        if (func_L39_00632C48(hero, 8.0f)) {
            func_L39_0063A4E0(hero, surface, 0, 1, 30);
        }
        if (func_L39_00632C48(hero, 21.0f)) {
            func_L39_0063A4E0(hero, surface, 1, 1, 30);
        }
        break;
    }
}
/* localdecomp:end func_L39_0063A540 */
