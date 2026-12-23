#include "common.h"

/* declared by functions of L39_00656DB0.c, which this file was cut from */
typedef struct {
    u8 p0[0xA0];
    u8 aA0[0x1A14 - 0xA0];
    u8 b1A14;
    u8 p1A15[0x24C9 - 0x1A15];
    u8 b24C9;
    u8 p24CA[0x2548 - 0x24CA];
    s32 w2548;
} O_00656DB0;

/* localdecomp:start func_L39_00656F28 */
typedef int u128_t __attribute__((mode(TI)));

typedef union Buf_00656F28 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[2];
} Buf_00656F28;

typedef struct VT_00656F28 {
    u8 pad0[0x34];
    s32 (*f34)(void *, s32, s32, s32, s32);
    u8 pad38[0x44 - 0x38];
    s32 (*f44)(void *);
} VT_00656F28;

extern u8 D_L39_004997E0[];
extern u8 D_L39_004997E1[];
extern u8 D_L39_00483A00[];
extern u8 D_L39_00480760[];
extern u8 D_L39_00480761[];
extern u32 D_L39_0024B9C8;
extern f32 D_L39_0024BC30;
extern u8 D_L39_004840A0[];
typedef struct T_00656F28 {
    u8 pad0[0xC];
    s16 hC;
    u8 padE[0x21 - 0xE];
    s8 b21;
    u8 pad22[0x80 - 0x22];
} T_00656F28;
extern T_00656F28 D_L39_0049C890[];
typedef struct G_00656F28 {
    u8 pad0[0xA4];
    u8 bA4[4];
} G_00656F28;
extern G_00656F28 D_001A5810;
extern s32 D_L39_002429C0;

extern s32 func_00393348(s32, s32, void *, void *, void *, s32, s32);
extern void func_L39_00675830(void);
extern void func_L39_00675908(void);
extern void func_L39_006761D0(void);
extern s32 func_L39_00626D38(void *, s32);
extern void func_L32_004F8B00_00656F28(void *);
extern s32 func_L39_0065D0A0(void *);
extern s32 func_L39_0065F1A8(void *);
extern void func_L39_0063D0F8(void *);
extern void func_L39_0063D2A8(void *);
extern void func_L39_0063A0F0(void *);
extern s32 func_L39_005C42E8(s32, s32);
extern void func_L39_0062B718(void *);
extern s32 func_L39_0063D0F0(void *, s32);
extern s32 func_L39_006223B0(void *, s32);
extern void func_L39_0062B4A8(void *, s32, s32, s32, f32);
extern void func_L39_00622288(void *);
extern s32 func_L39_00648AE0(void *, s32);
extern void func_L39_00632D78(void *, s32, f32);
extern s32 func_L39_0062D7C8(void *, s32, s32);
extern u32 func_L01_004606E8(u32, s32, s32 *, void *);
extern s32 func_L39_005C2F50(void *);
extern s32 func_L39_0063BE00(void *, f32);
extern void func_L39_0063A4E0(void *, s32, s32, s32, s32);
extern s32 func_0038CB00(void *);
extern void func_L39_00628038(void *, s32);

/* Reads the protected 32-bit value that the one-byte handle refers to: gathers eight bytes from
   the table pool and removes the XOR mask made from the handle's address. Returns 0 for an empty
   handle. */
static __inline__ u32 Dec_00656F28(u8 *handle) {
    Buf_00656F28 work;
    u32 low;
    u32 high;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    d = work.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    low = work.w[0] ^ (u32)handle;
    high = work.w[1] ^ low;
    work.w[0] = low;
    work.w[1] = high;
    return high;
}

/* Returns 1 when the protected value at handle equals value. */
static __inline__ s32 DecEq_00656F28(u8 *handle, s32 value) {
    return Dec_00656F28(handle) == value;
}

/* Reads a protected float: the same scheme as Dec_00656F28, returning the second word as a
   float. Returns 0 for an empty handle. */
static __inline__ f32 DecF_00656F28(u8 *handle) {
    Buf_00656F28 work;
    u32 low;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*handle == 0) {
        return 0.0f;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    d = work.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    low = work.w[0] ^ (u32)handle;
    work.w[0] = low;
    work.w[1] ^= low;
    return work.f[1];
}

/* s16 value: step 3 over the 255-stride table, the high half divides the low one */
static __inline__ s16 Dec16_00656F28(u8 *handle) {
    Buf_00656F28 work;
    u32 low;
    u32 high;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    d = work.b;
    for (i = 0; i < 24; i += 3) {
        *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    low = work.w[0] ^ (u32)handle;
    high = work.w[1] ^ low;
    work.w[0] = low;
    work.w[1] = (high >> 16) / (((high ^ (high >> 16)) << 16) + 1);
    return work.h[2];
}

/* Picks the slot for the next write of a protected value: an empty handle takes a new number
   from the pool's counter, a used one is exchanged with the pool's spare slot. */
static __inline__ void Prep_00656F28(u8 *handle) {
    s32 old_handle;
    if (*handle == 0) {
        *handle = ++D_L39_004997E0[0];
    } else {
        old_handle = *handle;
        *handle = D_L39_004997E1[0];
        D_L39_004997E1[0] = old_handle;
    }
}

/* Writes a protected 16-bit value to the main pool, in a fresh slot. */
static __inline__ void Set16_00656F28(u8 *handle, s16 value) {
    u8 *handle_copy = handle;
    Buf_00656F28 work;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep_00656F28(handle);
    work.h[2] = value;
    key = ((u32 *)D_L39_004997E0)[((u32)handle_copy * D_L39_0024B9C8) % 510];
    k = ((u32)handle - *handle) & 7;
    work.w[1] = ((work.w[1] & 0xFFFF) | (work.w[1] << 16)) ^ key;
    work.w[0] = (u32)handle ^ key;
    m = *handle + 1;
    d = work.b;
    for (i = 0; i < 24; i += 3) {
        D_L39_004997E0[m + ((k + i) & 7) * 255] = *d++;
    }
}

/* Returns 1 when the protected float at handle is at most limit. */
static __inline__ s32 LeF_00656F28(u8 *handle, f32 limit) {
    return DecF_00656F28(handle) <= limit;
}

/* Returns 1 when the hero is in state 1 or 0x1D, or has either of the bytes at +0x24FE and
   +0x2500 set. */
static __inline__ s32 Busy_00656F28(u8 *hero) {
    return DecEq_00656F28(hero + 0x19E4, 1) || DecEq_00656F28(hero + 0x19E4, 0x1D) ||
           hero[0x24FE] != 0 || hero[0x2500] != 0;
}

/* Changes the hero to the given state through his virtual change-state method, with arguments 1,
   0, 1. */
static __inline__ void SetState_00656F28(u8 *hero, s32 state) {
    (*(VT_00656F28 **)(hero + 0x14))->f34(hero, state, 1, 0, 1);
}

#include "vu0.h"

typedef struct V4_00656F28 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} __attribute__((aligned(16))) V4_00656F28;

__asm__(".extern D_001D5F30_sda, 4");
__asm__(".extern D_001D5BCC_sda, 4");
__asm__(".extern D_001D6D98_sda, 1");
__asm__(".extern D_L39_0024BB44, 4");
__asm__(".extern D_001DAA80_sda, 8");
__asm__(".extern D_001DAA90_sda, 8");
extern u8 *D_001D5F30_sda;
extern s32 D_001D5BCC_sda;
extern s8 D_001D6D98_sda;
extern s32 D_L39_0024BB44 __attribute__((section(".sdata")));
extern u8 D_001DAA80_sda[8];
extern u8 D_001DAA90_sda[8];
typedef struct R_00656F28 {
    u8 pad0[0xC];
    s32 fC;
    u8 pad10[0x14 - 0x10];
    s32 f14;
    s32 f18;
    u8 pad1C[0x2C - 0x1C];
} R_00656F28;
extern R_00656F28 D_L39_0047A8A8[];
/* lit.data 0x246000: tuning floats, then the s32 pair at 0x246018 */
typedef struct Tune_00656F28 {
    f32 f0;
    f32 f4[3];
    f32 f10[2];
    s32 t18[2];
} Tune_00656F28;
extern Tune_00656F28 D_L39_00246000 __attribute__((section(".sdata")));

extern s32 func_L39_00648840(void *, s32);
extern void func_L39_00648960(void *, s32);
extern void func_L39_006475C0(void *);
extern void func_L39_00628428(void *);
extern f32 func_L39_0063C000(void *, f32, f32, f32);
extern void func_L39_0062B740(void *, f32, f32, f32, f32);
extern s32 func_L39_00638C28(void *);
extern void func_L39_0062B728(void *, s32);
extern s32 func_L39_00638F50(void *);
extern s32 func_L39_006212E8(void *);
extern s32 func_L39_00638DF0(void *);
extern void func_003C4BB0(void *, f32);
extern void func_L39_0062DA30(void *);
extern f32 func_0038CEA8(void *);
extern s32 func_L39_00634E58(void *, f32, f32, f32 *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00412FE0(void *, void *, f32, f32);
extern void func_003C2F58(void *, s32, void *);
extern void *func_L39_005CF720(void *, void *, void *, void *, s32);
extern void func_L39_0063A030(void *, s32, s32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_L39_006233A8(void *, void *, void *, s32);
extern void func_L39_0063B5E0(void *, s32);
extern void func_0019D500(s32);
extern f32 func_L39_005B44C8(void);
extern void func_0038D890(void *, void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, s32, s32);
extern void func_0038CE20(void *, void *, f32);
extern void func_L39_0063A2E8(void *);
extern void func_L32_004FD190_00656F28(void *, s32, s32, s32, s32, f32, f32);
extern void func_L39_00632558(void *, void *, void *, f32);
extern s32 func_L01_004FF5D8(void *);
extern f32 func_L39_00632458(void *, void *, void *, s32 *, f32);
extern void func_L39_00647FE0(void *, s32, s32, s32);
extern f32 func_003C4138(void *, f32, f32);
extern s32 func_L39_00629DE0(void *);
extern void func_L39_00638848(void *);
extern f32 func_L39_00632678(void *, void *);
extern void func_L39_00656DB0(O_00656DB0 *o);
extern s32 func_L39_00632C48(void *, f32);
extern void func_L39_0063BA40(void *);
extern void func_L39_0063D240(void *, s32);

/* Writes a protected 32-bit value: moves the handle to a fresh slot, masks the value and
   scatters the bytes over the pool. */
static __inline__ void Set_00656F28(u8 *handle, u32 value) {
    u8 *handle_copy = handle;
    Buf_00656F28 work;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep_00656F28(handle);
    key = ((u32 *)D_L39_004997E0)[((u32)handle_copy * D_L39_0024B9C8) % 510];
    k = ((u32)handle - *handle) & 7;
    work.w[0] = (u32)handle ^ key;
    work.w[1] = value ^ key;
    m = *handle + 1;
    d = work.b;
    for (i = 0; i < 40; i += 5) {
        D_L39_004997E0[m + ((k + i) & 7) * 255] = *d++;
    }
}

/* 16-bit flag in the 193-stride table, tested as a word */
static __inline__ s32 Dec3_00656F28(u8 *handle) {
    Buf_00656F28 work;
    u32 low;
    u32 high;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    d = work.b;
    for (i = 0; i < 24; i += 3) {
        *d++ = D_L39_00480760[((k + i) & 7) * 193 + m];
    }
    low = work.w[0] ^ (u32)handle;
    high = work.w[1] ^ low;
    work.w[0] = low;
    work.w[1] = (high >> 16) / (((high ^ (high >> 16)) << 16) + 1);
    return work.w[1];
}

/* Like Prep_00656F28, for the second pool (stride 193). */
static __inline__ void Prep3_00656F28(u8 *handle) {
    s32 old_handle;
    if (*handle == 0) {
        *handle = ++D_L39_00480760[0];
    } else {
        old_handle = *handle;
        *handle = D_L39_00480761[0];
        D_L39_00480761[0] = old_handle;
    }
}

/* Writes a protected 16-bit value to the second pool (stride 193), in a fresh slot. */
static __inline__ void Set3_00656F28(u8 *handle, u32 value) {
    u8 *handle_copy = handle;
    Buf_00656F28 work;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep3_00656F28(handle);
    key = ((u32 *)D_L39_00480760)[((u32)handle_copy * D_L39_0024B9C8) % 386];
    k = ((u32)handle - *handle) & 7;
    work.w[1] = ((value << 16) | value) ^ key;
    work.w[0] = (u32)handle ^ key;
    m = *handle + 1;
    d = work.b;
    for (i = 0; i < 24; i += 3) {
        D_L39_00480760[((k + i) & 7) * 193 + m] = *d++;
    }
}

/* 16-bit flag in the 255-stride table, tested as a word */
static __inline__ s32 DecB_00656F28(u8 *handle) {
    Buf_00656F28 work;
    u32 low;
    u32 high;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    d = work.b;
    for (i = 0; i < 24; i += 3) {
        *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    low = work.w[0] ^ (u32)handle;
    high = work.w[1] ^ low;
    work.w[0] = low;
    work.w[1] = (high >> 16) / (((high ^ (high >> 16)) << 16) + 1);
    return work.w[1];
}


/* Resets the first-person camera at a point ahead of the hero, at the distance held at +0x132C,
   facing his yaw. */
static __inline__ void Push_00656F28(u8 *hero) {
    V4_00656F28 point;

    func_0038CF68(&point, hero + 0x40, *(f32 *)(hero + 0x132C));
    vec_add_ab(&point, &point, hero + 0xA0);
    func_L01_00412FE0(hero + 0x11A0, &point, *(f32 *)(hero + 0xB8), 0.0f);
}

/* Tests the ledge 0.3 units to the side of the hero, in the direction of his yaw plus
   side_angle; non-zero when the test there succeeds. */
static __inline__ s32 Step_00656F28(u8 *hero, f32 side_angle) {
    V4_00656F28 probe_pos;

    *(u128_t *)&probe_pos = *(u128_t *)(hero + 0xA0);
    probe_pos.x += func_0038D098(func_0038DAB8(*(f32 *)(hero + 0xB8), side_angle)) * 0.3f;
    probe_pos.y += func_0038D0B0(func_0038DAB8(*(f32 *)(hero + 0xB8), side_angle)) * 0.3f;
    return func_L39_006233A8(hero, &probe_pos, hero + 0xB0, 0);
}

/* Per-frame logic for states 0x19 and 0x1A (probably shimmying left and right along a ledge):
   returns to hanging (0x18) at the end of an animation loop if the stick is released or turned
   away or the ledge ends, drops (6) on a jump press with the stick pulled back, and otherwise
   climbs (0x1B) on a jump press. */
static __inline__ void St19_00656F28(u8 *hero) {
    V4_00656F28 probe_pos;
    f32 side_angle;

    side_angle = 1.5707964f;
    *(u128_t *)&probe_pos = *(u128_t *)(hero + 0xA0);
    if (DecEq_00656F28(hero + 0x19E4, 0x1A)) {
        side_angle = -1.5707964f;
    }
    probe_pos.x += func_0038D098(func_0038DAB8(*(f32 *)(hero + 0xB8), side_angle)) * 0.3f;
    probe_pos.y += func_0038D0B0(func_0038DAB8(*(f32 *)(hero + 0xB8), side_angle)) * 0.3f;
    func_L39_00632D78(hero, 0, 1.0f);
    if ((*(f32 *)(hero + 0x2468) < 0.5f ||
         func_0038DBA0(*(f32 *)(hero + 0xFD0), func_0038DAB8(*(f32 *)(hero + 0xB8), side_angle)) > 0.7853982f ||
         func_L39_006233A8(hero, &probe_pos, hero + 0xB0, 0) == 0) &&
        (*(s32 *)(hero + 0x618) & 2)) {
        SetState_00656F28(hero, 0x18);
        return;
    }
    if (*(f32 *)(hero + 0x2468) > 0.5f &&
        func_L01_004606E8(func_L39_005C42E8(0x40, *(s32 *)(hero + 0x2544)), 7, 0,
                          *(void **)(hero + 0x2534)) != 0 &&
        func_0038DBA0(*(f32 *)(hero + 0xFD0), *(f32 *)(hero + 0xB8)) > 2.3561945f) {
        SetState_00656F28(hero, 6);
        hero[0x1A0B] = 1;
        *(s16 *)(hero + 0x308) = 0x21;
        return;
    }
    if (func_L01_004606E8(func_L39_005C42E8(0x40, *(s32 *)(hero + 0x2544)), 7, 0,
                          *(void **)(hero + 0x2534)) != 0) {
        SetState_00656F28(hero, 0x1B);
    }
}

/* Per-frame state update of a multiplayer hero: handles death, falling below the level and
   opening the quick-select menu, then switches on the current state and changes it according to
   the pad, the time in the state and the surroundings. Finally clears per-state fields if the
   state type, substate or animation changed. */
void func_L39_00656F28(u8 *hero) {
    u32 old_state_type;
    u32 old_substate;
    u8 *moby;
    u8 old_anim;
    s32 fall_ticks;
    s32 press_age;

    moby = *(u8 **)(hero + 0x2524);
    old_state_type = Dec_00656F28(hero + 0x19E6);
    old_substate = Dec_00656F28(hero + 0x19E5);
    old_anim = moby[0x43];
    if (func_L39_00626D38(hero, 1) == 0) {
        func_L32_004F8B00_00656F28(hero);
        if ((u8)LeF_00656F28(hero + 0x2476, 0.0f) &&
            (Dec_00656F28(hero + 0x19E4) == 0 || DecEq_00656F28(hero + 0x19E4, 2) ||
             DecEq_00656F28(hero + 0x19E4, 0x7D))) {
            SetState_00656F28(hero, 0x39);
        } else if (func_L39_0065D0A0(hero) == 0 && func_L39_0065F1A8(hero) == 0) {
            if ((*(s32 *)(*(u8 **)(hero + 0x2534) + 0x1A4) & 0x10) || (*(s32 *)(*(u8 **)(hero + 0x2534) + 0x1C4) & 0x10)) {
                if (hero[0x46C] != 2 && *(s32 *)(D_L39_004840A0 + *(s32 *)(hero + 0x2544) * 0x1C) == 0 &&
                    D_L39_0024BB44 >= 8) {
                    u8 f = Busy_00656F28(hero);
                    if (f == 0) {
                        if (!DecEq_00656F28(hero + 0x19E6, 0x14) && hero[0x1A13] == 0 &&
                            !(hero[0x1A0C] != 0 && *(s16 *)(hero + 0x30A) == 0) &&
                            !(hero[0x1A0E] != 0 && *(s16 *)(hero + 0x30A) == 0)) {
                            if (*(s16 *)(hero + 0x24A8) != 0) {
                                *(s16 *)(hero + 0x24A4) = 0x16;
                            } else {
                                *(s16 *)(hero + 0x24A4) = 0xC;
                            }
                            func_00393348((hero[0x24C9] + 8) | 0x20, 0, func_L39_00675830,
                                          func_L39_00675908, func_L39_006761D0, 0, 0);
                            *(s32 *)(hero + 0x2514) = 300;
                        }
                    }
                }
            }
            func_L39_0063D0F8(hero);
            func_L39_0063D2A8(hero);
            if (*(f32 *)(hero + 0xA8) < D_L39_0024BC30 && *(f32 *)(hero + 0x2AC) > 2.0f && hero[0x1A15] == 0 &&
                !DecEq_00656F28(hero + 0x19E4, 0x76) && !DecEq_00656F28(hero + 0x19E4, 0x90)) {
                SetState_00656F28(hero, 0x76);
            } else {
                switch (Dec_00656F28(hero + 0x19E4)) {
                case 0x0: {
                    u8 f;
                    s32 v;
                    s32 t;
                    s16 h;
                    if ((*(s32 *)(*(u8 **)(hero + 0x2534) + 0x1A0) & func_L39_005C42E8(4, *(s32 *)(hero + 0x2544))) &&
                        *(s32 *)(hero + 0x2F0) > 0 &&
                        (D_001A5810.bA4[*(s32 *)(hero + 0x2544)] != 2 || *(s32 *)(hero + 0x478) == 3)) {
                        if (!DecEq_00656F28(hero + 0x19E6, 0x14) &&
                            (*(VT_00656F28 **)(hero + 0x14))->f44(hero) == 0) {
                            SetState_00656F28(hero, 1);
                            break;
                        }
                    }
                    func_L39_0062B718(hero);
                    hero[0x3E6] = 0;
                    if (func_L39_0063D0F0(hero, moby[0x43]) != func_L39_006223B0(hero, 0)) {
                        if (*(s32 *)(hero + 0x618) & 2) {
                            u8 k = 0;

                            if (hero[0x1A07] != 0 && hero[0x1A05] != 0 &&
                                ((*(u8 **)(hero + 0x2524))[0x43] == *(s32 *)(hero + 0x2448) ||
                                 *(s32 *)(hero + 0x748) != 0)) {
                                k = 1;
                            }
                            if (k == 0) {
                                hero[0x1A07] = 0;
                                func_L39_0062B4A8(hero, func_L39_006223B0(hero, 0), 0, 0, -2.0f);
                            }
                        }
                    }
                    if (hero[0x1A07] != 0 && *(s32 *)(hero + 0x61C) == 0 && hero[0x1A05] != 0 && hero[0x1A08] == 0) {
                        t = -1;
                        if (*(s32 *)(hero + 0x474) == 2) {
                            t = *(s32 *)(hero + 0x478);
                        }
                        if (t != *(s32 *)(hero + 0x244C)) {
                            func_L39_00622288(hero);
                        } else {
                            T_00656F28 *e;

                            if (func_L39_00648AE0(hero, t) != 0) {
                                e = &D_L39_0049C890[D_L39_0049C890[t].b21];
                            } else {
                                e = &D_L39_0049C890[t];
                            }
                            h = e->hC;
                            if ((*(u8 **)(hero + 0x2524))[0x43] != h) {
                                if (*(s32 *)(hero + 0x748) != 0) {
                                    *(s32 *)(hero + 0x754) = 1;
                                }
                                *(s32 *)(hero + 0x2448) = h;
                                func_L39_0062B4A8(hero, h, 0, 0, -4.0f);
                            }
                        }
                    }
                    func_L39_00632D78(hero, 0, 1.0f);
                    if (hero[0x378] != 0 && *(s16 *)(hero + 0x2DC) == 0) {
                        SetState_00656F28(hero, 0x78);
                    } else if (*(s16 *)(hero + 0x2DE) >= 4 && *(f32 *)(hero + 0x2AC) > 0.4f) {
                        if (!DecEq_00656F28(hero + 0x19E7, 8) || *(s32 *)(hero + 0x2F0) >= 0xC) {
                            SetState_00656F28(hero, 6);
                        }
                    } else if (*(s16 *)(hero + 0x320) == 0) {
                        v = 1;
                        if (DecEq_00656F28(hero + 0x19E7, 1) || DecEq_00656F28(hero + 0x19E7, 0x1D)) {
                            if (!(*(s32 *)(hero + 0x2F0) > 3)) {
                                v = 0;
                            }
                        }
                        if (v != 0 && *(s16 *)(hero + 0x2D8) != 1) {
                            if (func_L39_0062D7C8(hero, *(s16 *)(hero + 0x32C) ? 1 : 6, 0) != 0) {
                                break;
                            }
                        }
                        if (*(s16 *)(hero + 0x2D8) == 1 && D_L39_002429C0 == 0 &&
                            func_L01_004606E8(func_L39_005C42E8(0x40, *(s32 *)(hero + 0x2544)), 6, 0,
                                              *(void **)(hero + 0x2534)) != 0) {
                            SetState_00656F28(hero, 0x70);
                            break;
                        }
                        if ((*(s32 *)(*(u8 **)(hero + 0x2534) + 0x1A0) & func_L39_005C42E8(8, *(s32 *)(hero + 0x2544))) &&
                            !(func_L39_005C2F50(*(u8 **)(hero + 0x2534)) & 0x10) && *(s32 *)(hero + 0x2D0) != 0 &&
                            ((*(u8 **)(hero + 0x2524))[0x43] != 0x1A || !(*(f32 *)(hero + 0x628) < 108.0f))) {
                            SetState_00656F28(hero, 4);
                            break;
                        }
                        if (DecEq_00656F28(hero + 0x19E7, 1) || DecEq_00656F28(hero + 0x19E7, 0x1D)) {
                            if (*(s32 *)(hero + 0x2F0) < 0x14 && *(s16 *)(hero + 0x2D8) != 1) {
                                func_L39_00632D78(hero, 0, 1.0f);
                            }
                        }
                        if (func_L39_0063BE00(hero, 0.17453292f) != 0 || *(f32 *)(hero + 0x2468) > 0.22f) {
                            f = hero[0x37B];
                            func_L39_0063A4E0(hero, f, 0, 0, 0x1E);
                            func_L39_0063A4E0(hero, f, 1, 0, 0x1E);
                            SetState_00656F28(hero, 2);
                        }
                    }
                }
                    break;
                case 0x39:
                case 0x69:
                case 0x7F:
                case 0x81:
                    if ((*(s32 *)(hero + 0x618) & 2) || hero[0x1A0F] != 0) {
                        if (*(s16 *)(hero + 0x344) != 0) {
                            *(f32 *)(hero + 0x610) = 0.0f;
                            hero[0x1A0F] = 1;
                            func_0038CB00(hero + 0x344);
                        } else {
                            func_L39_00628038(hero, 0);
                        }
                        return;
                    }
                    break;
                case 0x7E:
                    if (*(s32 *)(hero + 0x2F0) >= 0xB8) {
                        func_L39_00628038(hero, 1);
                        return;
                    }
                    break;
                /* Probably waiting to respawn after death. */
                case 0x90: {
                    if (hero[0x1A14] != 0) {
                        if (D_001D5F30_sda != 0 && *(s8 *)(D_001D5F30_sda + 0x18F) != 0 && D_001D5BCC_sda % 10 < 6) {
                            if (func_L39_00648840(hero, 0x24) == 0) {
                                func_L39_00648960(hero, 0x24);
                            }
                        }
                        if (Dec16_00656F28(hero + 0x31C) != 0) {
                            if (Dec16_00656F28(hero + 0x31C) > 0) {
                                u8 *q = hero + 0x31C;

                                s16 c = Dec16_00656F28(q);

                                Set16_00656F28(q, c - 1);
                            } else {
                                Set16_00656F28(hero + 0x31C, 0);
                            }
                        } else if (*(s32 *)(*(u8 **)(hero + 0x2534) + 0x1A4) & 0x40) {
                            func_L39_006475C0(hero);
                            func_L39_00628428(hero);
                        }
                    }
                }
                    return;
                case 0x14: {
                    s32 t;
                    u8 *r;
                    s32 k;
                    if (DecEq_00656F28(hero + 0x19E4, 0x14)) {
                        s32 n = func_L39_0063C000(hero, 60.0f, 0.052f, -1.0f);

                        k = 0x1A;
                        if (*(s16 *)(hero + 0x2DE) != 0 && n >= 0x10) {
                            *(f32 *)(hero + 0x610) = 0.01f;
                        } else {
                            if (*(f32 *)(hero + 0x1080) == 0.0f) {
                                *(f32 *)(hero + 0x610) = 0.33f;
                            } else if (*(f32 *)(hero + 0x1080) != 0.0f && *(s16 *)(hero + 0x2DE) != 0 && n != 0 &&
                                       (f32)k - *(f32 *)(hero + 0x628) > 1.0f) {
                                func_L39_0062B740(hero, (f32)k, (f32)n, 0.5f, -1.0f);
                                if (*(f32 *)(hero + 0x2AC) < 0.7f && *(f32 *)(hero + 0x610) < 0.75f) {
                                    *(f32 *)(hero + 0x610) = 0.75f;
                                }
                            } else if (*(s16 *)(hero + 0x2DE) == 0 && *(f32 *)(hero + 0x628) < (f32)k) {
                                *(f32 *)(hero + 0x610) = 2.0f;
                            } else {
                                *(f32 *)(hero + 0x610) = 1.0f;
                            }
                        }
                    }
                    r = (u8 *)&D_L39_0047A8A8[*(s16 *)(hero + 0x107C)];
                    t = ((s32)*(f32 *)(hero + 0x628) - *(s32 *)(r + 0xC)) * 2;
                    if ((f32)*(s32 *)(r + 0x14) < *(f32 *)(hero + 0x628)) {
                        if (*(s32 *)(hero + 0x61C) != 0) {
                            break;
                        }
                        if (func_L01_004606E8(func_L39_005C42E8(0x40, *(s32 *)(hero + 0x2544)), t, 0,
                                              *(void **)(hero + 0x2534)) != 0) {
                            if (!(*(s32 *)(*(u8 **)(hero + 0x2534) + 0x1A0) &
                                  func_L39_005C42E8(8, *(s32 *)(hero + 0x2544)))) {
                                SetState_00656F28(hero, 7);
                                break;
                            }
                            if (func_L39_00638C28(hero) != 0) {
                                break;
                            }
                        }
                    }
                    if (*(s32 *)(hero + 0x61C) == 0 && (f32)*(s32 *)(r + 0x18) < *(f32 *)(hero + 0x628)) {
                        (*(VT_00656F28 **)(hero + 0x14))->f34(hero, 0, 0, 0, 1);
                    }
                }
                    break;
                case 0x13:
                case 0x15: {
                    s32 t;
                    u8 *r;
                    r = (u8 *)&D_L39_0047A8A8[*(s16 *)(hero + 0x107C)];
                    t = ((s32)*(f32 *)(hero + 0x628) - *(s32 *)(r + 0xC)) * 2;
                    if (DecEq_00656F28(hero + 0x19E4, 0x15)) {
                        t = 7;
                    }
                    if (hero[0x24FE] == 0 && (f32)*(s32 *)(r + 0x14) < *(f32 *)(hero + 0x628) &&
                        *(s32 *)(hero + 0x61C) == 0) {
                        if ((!DecEq_00656F28(hero + 0x19E4, 0x15) || *(s16 *)(hero + 0x2D8) != 1) &&
                            func_L01_004606E8(func_L39_005C42E8(0x40, *(s32 *)(hero + 0x2544)), t, 0,
                                              *(void **)(hero + 0x2534)) != 0) {
                            if (!(*(s32 *)(*(u8 **)(hero + 0x2534) + 0x1A0) &
                                  func_L39_005C42E8(8, *(s32 *)(hero + 0x2544)))) {
                                SetState_00656F28(hero, 7);
                                break;
                            }
                            if (func_L39_00638C28(hero) != 0) {
                                break;
                            }
                        }
                    }
                    if (*(s32 *)(hero + 0x61C) == 0 && *(f32 *)(hero + 0x628) > 34.0f) {
                        if (hero[0x24FE] != 0) {
                            SetState_00656F28(hero, 1);
                            break;
                        }
                        if (*(f32 *)(hero + 0x2468) > 0.9f) {
                            (*(VT_00656F28 **)(hero + 0x14))->f34(hero, 2, 0, 0, 1);
                            func_L39_0062B4A8(hero, 3, D_L39_00246000.t18[Dec_00656F28(hero + 0x19E5)], 0, 11.0f);
                            break;
                        }
                    }
                    if (*(s32 *)(hero + 0x61C) == 0 && (f32)*(s32 *)(r + 0x18) < *(f32 *)(hero + 0x628)) {
                        if (*(f32 *)(hero + 0x2468) > 0.8f) {
                            SetState_00656F28(hero, 2);
                            break;
                        }
                        if ((f32)(*(s32 *)(r + 0x18) + 5) < *(f32 *)(hero + 0x628) || (*(s32 *)(hero + 0x618) & 2)) {
                            (*(VT_00656F28 **)(hero + 0x14))->f34(hero, 0, 0, 0, 1);
                        }
                        break;
                    }
                    if (DecEq_00656F28(hero + 0x19E4, 0x15) && *(s32 *)(hero + 0x478) != 0xA) {
                        SetState_00656F28(hero, 0);
                        break;
                    }
                    if (DecEq_00656F28(hero + 0x19E4, 0x15) && *(s32 *)(hero + 0x2F0) >= 0x54 &&
                        *(s32 *)(hero + 0x634) < 0xD) {
                        func_L39_0062B728(hero, 2);
                        *(s32 *)(hero + 0x634) = 0xD;
                    }
                }
                    break;
                case 0x85:
                    if (*(f32 *)(hero + 0x628) > 37.0f && *(s32 *)(hero + 0x61C) == 0) {
                        if (func_L01_004606E8(func_L39_005C42E8(0x40, *(s32 *)(hero + 0x2544)), 6, 0,
                                              *(void **)(hero + 0x2534)) != 0) {
                            if (!(*(s32 *)(*(u8 **)(hero + 0x2534) + 0x1A0) &
                                  func_L39_005C42E8(8, *(s32 *)(hero + 0x2544)))) {
                                SetState_00656F28(hero, 7);
                                break;
                            }
                            if (func_L39_00638C28(hero) != 0) {
                                break;
                            }
                        }
                    }
                    if (*(s32 *)(hero + 0x61C) == 0 && *(f32 *)(hero + 0x628) > 37.0f) {
                        (*(VT_00656F28 **)(hero + 0x14))->f34(hero, 0, 0, 0, 1);
                        func_L39_0062B4A8(hero, func_L39_006223B0(hero, 0), 0, 0, 12.0f);
                        break;
                    }
                    if (DecEq_00656F28(hero + 0x19E4, 0x15) && *(s32 *)(hero + 0x2F0) >= 0x54 &&
                        *(s32 *)(hero + 0x634) < 0xD) {
                        func_L39_0062B728(hero, 2);
                        *(s32 *)(hero + 0x634) = 0xD;
                    }
                    break;
                case 0x79:
                    if (*(s32 *)(hero + 0x618) & 2) {
                        SetState_00656F28(hero, 0);
                    }
                    break;
                case 0x2:
                case 0x2E:
                case 0x72: {
                    s32 t;
                    if (hero[0x142E] != 0 && (*(f32 *)(moby + 0x44) > 0.9f || moby[0x42] != 0xFF)) {
                        hero[0x142E] = 0;
                    }
                    if (hero[0x378] != 0 && *(s16 *)(hero + 0x2DC) == 0) {
                        SetState_00656F28(hero, 0x78);
                        break;
                    }
                    if (*(s16 *)(hero + 0x2DE) >= 6) {
                        if ((!DecEq_00656F28(hero + 0x19E8, 0x12) || hero[0x1A09] == 0) &&
                            *(f32 *)(hero + 0x2AC) > 1.35f && func_L39_00638F50(hero) == 0) {
                            SetState_00656F28(hero, 6);
                            break;
                        }
                    }
                    t = *(s16 *)(hero + 0x32C) ? 1 : 7;
                    if (func_L01_004606E8(func_L39_005C42E8(0x40, *(s32 *)(hero + 0x2544)), t, 0,
                                          *(void **)(hero + 0x2534)) != 0 &&
                        !(*(s16 *)(hero + 0x2DE) >= 7 && *(s16 *)(hero + 0x330) == 0)) {
                        func_L39_00632D78(hero, 0, 1.0f);
                        if (func_L39_0062D7C8(hero, t, 1) == 0) {
                            if (*(f32 *)(hero + 0x2468) > 0.85f) {
                                if (*(s16 *)(hero + 0x3E4) != 0 ||
                                    (*(s32 *)(hero + 0x1310) == 1 &&
                                     func_L01_004606E8(0x28, 2, 0, *(void **)(hero + 0x2534)) != 0 &&
                                     func_L39_006212E8(hero) != 0xA)) {
                                    if (!DecEq_00656F28(hero + 0x19E4, 0x10)) {
                                        SetState_00656F28(hero, 7);
                                        break;
                                    }
                                }
                                SetState_00656F28(hero, 9);
                            } else {
                                SetState_00656F28(hero, 7);
                            }
                        }
                        break;
                    }
                    if (*(s16 *)(hero + 0x2DE) == 0) {
                        s32 n;

                        if (hero[0x372] == 0 ||
                            (*(f32 *)(hero + 0x1A4) < 0.040000003f && *(f32 *)(hero + 0x2B0) < 0.08726646f)) {
                            if ((*(s32 *)(*(u8 **)(hero + 0x2534) + 0x1A0) & func_L39_005C42E8(4, *(s32 *)(hero + 0x2544))) &&
                                *(s32 *)(hero + 0x2F0) > 0 &&
                                (D_001A5810.bA4[*(s32 *)(hero + 0x2544)] != 2 || *(s32 *)(hero + 0x478) == 3)) {
                                if (!DecEq_00656F28(hero + 0x19E6, 0x14) &&
                                    (*(VT_00656F28 **)(hero + 0x14))->f44(hero) == 0) {
                                    SetState_00656F28(hero, 1);
                                    break;
                                }
                            }
                        }
                        if ((*(s32 *)(*(u8 **)(hero + 0x2534) + 0x1A0) & func_L39_005C42E8(8, *(s32 *)(hero + 0x2544))) &&
                            !(func_L39_005C2F50(*(u8 **)(hero + 0x2534)) & 0x10)) {
                            SetState_00656F28(hero, 4);
                            break;
                        }
                        n = func_L39_0063BE00(hero, 0.034906585f);
                        if (DecEq_00656F28(hero + 0x19E4, 2)) {
                            if ((*(f32 *)(hero + 0x2468) < 0.17f || *(s16 *)(hero + 0x320) != 0) && n == 0 &&
                                (*(s32 *)(hero + 0x1430) == 0 || fabs_asm(*(f32 *)(hero + 0xFD8)) < 0.017453292f)) {
                                if (func_L39_00638DF0(hero) == 0) {
                                    if (hero[0x1A07] == 0 || *(s32 *)(hero + 0x3FC) >= 3) {
                                        if ((*(VT_00656F28 **)(hero + 0x14))->f34(hero, 0, 0, 0, 1) != 0) {
                                            func_003C4BB0(hero + 0x190, 0.030000001f);
                                            if (*(f32 *)(hero + 0xFB4) > 0.030000001f) {
                                                *(f32 *)(hero + 0xFB4) = 0.030000001f;
                                            }
                                            func_L39_0062B4A8(hero, func_L39_006223B0(hero, 1), 0, 0, -1.0f);
                                        }
                                    } else {
                                        func_L39_0062DA30(hero);
                                    }
                                }
                            } else {
                                func_L39_0062DA30(hero);
                            }
                        }
                    }
                }
                    break;
                /* Probably the charge boots dash: effects at two points of the model, ending in
                   a skid or a bounce off a wall. */
                case 0x7D: {
                    u8 f;
                    f32 x;
                    f = 0;
                    if (*(s16 *)(hero + 0x2D8) != 0) {
                        f = 1;
                    }
                    if (*(s32 *)(hero + 0x2F0) >= 0x33) {
                        f = 1;
                    }
                    if (hero[0x1A07] != 0) {
                        f = 1;
                    }
                    if (f != 0) {
                        if (Dec3_00656F28(hero + 0x1A26) != 0) {
                            s32 st = 1;

                            Set3_00656F28(hero + 0x1A2C, st);
                        }
                        if (D_001A5810.bA4[*(s32 *)(hero + 0x2544)] == 1) {
                            Push_00656F28(hero);
                        }
                        /* returns func_L39_005F33E0's s32 (a tail call); retail's registers after it show it */
                ((s32 (*)(void *, s32, s32))func_L39_0063A030)(hero, 9, 0);
                        *(s16 *)(hero + 0x320) = 0x19;
                        (*(VT_00656F28 **)(hero + 0x14))->f34(hero, 3, 0, 0, 1);
                        func_L39_0062B4A8(hero, 6, 4, 0, 9.0f);
                    } else {
                        V4_00656F28 point_a;
                        V4_00656F28 point_b;
                        V4_00656F28 c;

                        if (hero[0x216] != 0) {
                            x = func_0038CEA8(hero + 0x140);
                            if (x < func_0038CEA8(hero + 0x120) * 0.75f || func_L39_00634E58(hero, 1.0f, 1.25f, 0) != 0) {
                                if (D_001A5810.bA4[*(s32 *)(hero + 0x2544)] == 1) {
                                    func_0038CF68(&point_a, hero + 0x40, *(f32 *)(hero + 0x132C));
                                    vec_add_ab(&point_a, &point_a, hero + 0xA0);
                                    func_L01_00412FE0(hero + 0x11A0, &point_a, *(f32 *)(hero + 0xB8), 0.0f);
                                }
                                SetState_00656F28(hero, 0x79);
                                break;
                            }
                        }
                        *(u128_t *)&c = 0;
                        c.x = -0.10000001f;
                        func_003C2F58(*(void **)(hero + 0x2524), 0x16, &point_a);
                        func_003C2F58(*(void **)(hero + 0x2524), 0x17, &point_b);
                        func_L39_005CF720(*(void **)(hero + 0x2524), &point_a, &c, &D_001DAA80_sda, 1);
                        func_L39_005CF720(*(void **)(hero + 0x2524), &point_a, &c, &D_001DAA90_sda, 1);
                        func_L39_005CF720(*(void **)(hero + 0x2524), &point_b, &c, &D_001DAA80_sda, 1);
                        func_L39_005CF720(*(void **)(hero + 0x2524), &point_b, &c, &D_001DAA90_sda, 1);
                    }
                    }
                    break;
                case 0x64:
                    if (func_0038CF38(hero + 0xA0, hero + 0x13C0) < 0.2f) {
                        if (*(f32 *)(hero + 0x1A0) < 0.054000005f &&
                            func_0038DBA0(*(f32 *)(hero + 0xB8), *(f32 *)(hero + 0x13CC)) < 0.034906585f) {
                            SetState_00656F28(hero, 0x66);
                        }
                    } else {
                        func_L39_0062DA30(hero);
                    }
                    break;
                case 0x65:
                    if (*(s32 *)(hero + 0x618) & 2) {
                        SetState_00656F28(hero, 0x64);
                    }
                    break;
                case 0x66:
                    if (*(s32 *)(hero + 0x13D4) == 0) {
                        if ((*(s32 *)(hero + 0x618) & 2) || *(s32 *)(hero + 0x13D0) != 0) {
                            (*(VT_00656F28 **)(hero + 0x14))->f34(hero, 0, 1, 0, 1);
                        }
                        if (*(s32 *)(hero + 0x13D4) == 0 && func_0038CF38(hero + 0xA0, hero + 0x13C0) > 0.2f) {
                            SetState_00656F28(hero, 0x64);
                        }
                    }
                    break;
                case 0x7A:
                    if (*(f32 *)(hero + 0xA8) < *(f32 *)(hero + 0x2C4) - 1.2f || *(s32 *)(hero + 0x2F0) >= 0x7E) {
                        func_L39_00628038(hero, 1);
                        return;
                    }
                    break;
                case 0x6F:
                    if ((f32)D_L39_0047A8A8[*(s16 *)(hero + 0x107C)].f18 < *(f32 *)(hero + 0x628)) {
                        SetState_00656F28(hero, 0);
                    }
                    break;
                case 0x3: {
                    f32 x;
                    if ((*(s32 *)(*(u8 **)(hero + 0x2534) + 0x1A0) & func_L39_005C42E8(4, *(s32 *)(hero + 0x2544))) &&
                        *(s32 *)(hero + 0x2F0) > 0 &&
                        (D_001A5810.bA4[*(s32 *)(hero + 0x2544)] != 2 || *(s32 *)(hero + 0x478) == 3)) {
                        if (!DecEq_00656F28(hero + 0x19E6, 0x14) &&
                            (*(VT_00656F28 **)(hero + 0x14))->f44(hero) == 0) {
                            SetState_00656F28(hero, 1);
                            break;
                        }
                    }
                    if (*(s16 *)(hero + 0x320) == 0 &&
                        (*(s32 *)(*(u8 **)(hero + 0x2534) + 0x1A4) & func_L39_005C42E8(0x40, *(s32 *)(hero + 0x2544)))) {
                        SetState_00656F28(hero, 7);
                        break;
                    }
                    if (*(s16 *)(hero + 0x320) == 0 && (*(s32 *)(*(u8 **)(hero + 0x2534) + 0x1A0) & func_L39_005C42E8(8, *(s32 *)(hero + 0x2544))) &&
                        !(func_L39_005C2F50(*(u8 **)(hero + 0x2534)) & 0x10)) {
                        SetState_00656F28(hero, 4);
                        break;
                    }
                    if (*(s16 *)(hero + 0x2DE) >= 8 && *(f32 *)(hero + 0x2AC) > 0.3f) {
                        SetState_00656F28(hero, 6);
                        break;
                    }
                    if (*(s32 *)(hero + 0x618) & 2) {
                        SetState_00656F28(hero, 0);
                        break;
                    }
                    x = *(f32 *)(hero + 0x2468);
                    if (x > 0.2f && *(s16 *)(hero + 0x320) == 0) {
                        if (*(f32 *)(hero + 0xFB4) == 0.0f) {
                            (*(VT_00656F28 **)(hero + 0x14))->f34(hero, 0, 0, 0, 1);
                        } else if (x > 0.5f) {
                            SetState_00656F28(hero, 2);
                        }
                    }
                }
                    break;
                case 0x4: {
                    if ((*(s32 *)(*(u8 **)(hero + 0x2534) + 0x1A0) & func_L39_005C42E8(4, *(s32 *)(hero + 0x2544))) &&
                        *(s32 *)(hero + 0x2F0) > 0 &&
                        (D_001A5810.bA4[*(s32 *)(hero + 0x2544)] != 2 || *(s32 *)(hero + 0x478) == 3)) {
                        if (!DecEq_00656F28(hero + 0x19E6, 0x14) &&
                            (*(VT_00656F28 **)(hero + 0x14))->f44(hero) == 0) {
                            (*(VT_00656F28 **)(hero + 0x14))->f34(hero, 1, 0, 0, 1);
                            break;
                        }
                    }
                    if (*(s32 *)(hero + 0x2F0) >= 0xA &&
                        (!(*(s32 *)(*(u8 **)(hero + 0x2534) + 0x1A0) & func_L39_005C42E8(8, *(s32 *)(hero + 0x2544))) ||
                         *(s16 *)(hero + 0x320) != 0)) {
                        (*(VT_00656F28 **)(hero + 0x14))->f34(hero, 0, 0, 0, 1);
                        func_L39_0062B4A8(hero, func_L39_006223B0(hero, 0), 0, 0, -2.0f);
                    } else {
                        if (hero[0x378] != 0 && *(s16 *)(hero + 0x2DC) == 0) {
                            SetState_00656F28(hero, 0x78);
                            break;
                        }
                        if (func_L39_00638C28(hero) == 0) {
                            if (func_L01_004606E8(0x80, 0xC, 0, *(void **)(hero + 0x2534)) != 0 && hero[0x46A] == 0 &&
                                *(s32 *)(hero + 0x478) == 0xA) {
                                if (*(s32 *)(hero + 0x251C) != 0) {
                                    func_L39_0063D240(hero, 0);
                                } else {
                                    SetState_00656F28(hero, 0x15);
                                }
                            }
                            if (*(s16 *)(hero + 0x2DE) >= 8 &&
                                (!DecEq_00656F28(hero + 0x19E7, 8) || *(s32 *)(hero + 0x2F0) >= 0xC)) {
                                SetState_00656F28(hero, 6);
                            }
                        }
                    }
                }
                    break;
                case 0x2B:
                    if (!(*(s32 *)(*(u8 **)(hero + 0x2534) + 0x1A0) & *(s32 *)(hero + 0x460)) &&
                        *(s32 *)(hero + 0x2F0) >= 9) {
                        SetState_00656F28(hero, 0x2C);
                        *(f32 *)(hero + 0x15C4) = 0.0028000001f;
                        *(f32 *)(hero + 0x15C0) = 0.0108f;
                    }
                    break;
                case 0x17:
                    if (*(f32 *)(hero + 0x628) > 13.5f) {
                        (*(VT_00656F28 **)(hero + 0x14))->f34(hero, 0x18, 0, 0, 1);
                    }
                    break;
                case 0x18:
                    if ((*(s32 *)(hero + 0x618) & 2) && (*(u8 **)(hero + 0x2524))[0x43] == 0x20) {
                        func_L39_0062B4A8(hero, 0x21, 0, 0, 5.0f);
                    }
                    func_L39_00632D78(hero, 0, 1.0f);
                    if (func_L39_006233A8(hero, hero + 0xA0, hero + 0xB0, 0) == 0) {
                        SetState_00656F28(hero, 6);
                        *(s16 *)(hero + 0x308) = 8;
                        break;
                    }
                    if ((*(f32 *)(hero + 0x2468) > 0.5f &&
                         func_L01_004606E8(func_L39_005C42E8(0x40, *(s32 *)(hero + 0x2544)), 7, 0,
                                           *(void **)(hero + 0x2534)) != 0 &&
                         func_0038DBA0(*(f32 *)(hero + 0xFD0), *(f32 *)(hero + 0xB8)) > 2.3561945f) ||
                        (*(s32 *)(*(u8 **)(hero + 0x2534) + 0x1A4) & func_L39_005C42E8(8, *(s32 *)(hero + 0x2544)))) {
                        SetState_00656F28(hero, 6);
                        hero[0x1A0B] = 1;
                        *(s16 *)(hero + 0x308) = 8;
                        break;
                    }
                    if (func_L01_004606E8(func_L39_005C42E8(0x40, *(s32 *)(hero + 0x2544)), 0xE, 0,
                                          *(void **)(hero + 0x2534)) != 0) {
                        SetState_00656F28(hero, 0x1B);
                        break;
                    }
                    if (*(f32 *)(hero + 0x2468) > 0.5f &&
                        func_0038DBA0(*(f32 *)(hero + 0xFD0),
                                      func_0038DAB8(*(f32 *)(hero + 0xB8), 1.5707964f)) < 0.7853982f) {
                        if (Step_00656F28(hero, 1.5707964f) != 0) {
                            SetState_00656F28(hero, 0x19);
                            break;
                        }
                    } else if (*(f32 *)(hero + 0x2468) > 0.5f &&
                               func_0038DBA0(*(f32 *)(hero + 0xFD0),
                                             func_0038DAB8(*(f32 *)(hero + 0xB8), -1.5707964f)) < 0.7853982f) {
                        if (Step_00656F28(hero, -1.5707964f) != 0) {
                            SetState_00656F28(hero, 0x1A);
                            break;
                        }
                    }
                    break;
                case 0x19:
                case 0x1A:
                    St19_00656F28(hero);
                    break;
                case 0x78:
                    if (hero[0x1A14] != 0 && *(s32 *)(hero + 0x2F0) >= 0xFB) {
                        func_L39_0063B5E0(hero, 0xF);
                        (*(VT_00656F28 **)(hero + 0x14))->f34(hero, 0x76, 0, 0, 0);
                        func_L39_00628038(hero, 1);
                    }
                    if (hero[0x378] == 0) {
                        if (*(s16 *)(hero + 0x2DE) != 0) {
                            SetState_00656F28(hero, 6);
                        } else {
                            SetState_00656F28(hero, 0);
                        }
                    }
                    break;
                case 0x6:
                case 0x2C: {
                    s32 v;
                    if (Dec_00656F28(hero + 0x19E5) == 0 &&
                        (*(s32 *)(hero + 0x2F0) >= 0xF || *(f32 *)(hero + 0x2AC) > 1.75f)) {
                        func_L39_0062B4A8(hero, 0xB, 0, 0, 13.0f);
                        Set_00656F28(hero + 0x19E5, 1);
                        if (DecEq_00656F28(hero + 0x19E4, 0x2C)) {
                            *(s32 *)(hero + 0x2450) = 7;
                        } else {
                            *(s32 *)(hero + 0x2450) = 0;
                        }
                    }
                    if (*(s16 *)(hero + 0x2DE) == 0) {
                        func_L39_0063A2E8(hero);
                        if (*(f32 *)(hero + 0x148) < -0.18f) {
                            *(f32 *)(hero + 0x148) = -0.18f;
                        }
                        if (*(f32 *)(hero + 0x128) < -0.18f) {
                            *(f32 *)(hero + 0x128) = -0.18f;
                        }
                        if ((u8)LeF_00656F28(hero + 0x2476, 0.0f)) {
                            SetState_00656F28(hero, 0x39);
                            break;
                        }
                        v = *(s32 *)(hero + 0x2CC) == 0;
                        if (*(s32 *)(hero + 0x2F0) >= 0x4B) {
                            if ((*(VT_00656F28 **)(hero + 0x14))->f34(hero, 0, 0, 0, 1) != 0) {
                                func_L39_0062B4A8(hero, 0xC, 4, 0, 5.0f);
                            }
                            if (v != 0) {
                                *(s16 *)(hero + 0x320) = 0x12;
                            }
                            func_L32_004FD190_00656F28(hero, 0xA, 4, 0, 1, 0.022f, 0.004f);
                        } else if (DecEq_00656F28(hero + 0x19E5, 1)) {
                            if ((*(VT_00656F28 **)(hero + 0x14))->f34(hero, 0, 0, 0, 1) != 0) {
                                func_L39_0062B4A8(hero, 0xC, 9, 0, -1.0f);
                            }
                            func_L39_00632558(hero, hero + 0x190, hero + 0x190, 0.0f);
                            func_003C4BB0(hero + 0x190, 0.14000002f);
                            *(s16 *)(hero + 0x320) = 6;
                            if (DecEq_00656F28(hero + 0x19E7, 0x2C)) {
                                *(s16 *)(hero + 0x320) = 8;
                            }
                            if (v != 0 && *(s32 *)(hero + 0x2F0) >= 0x2B) {
                                *(s16 *)(hero + 0x320) = 0xF;
                            }
                            func_L32_004FD190_00656F28(hero, 0xA, 2, 0, 1, 0.019f, 0.002f);
                        } else {
                            if (*(f32 *)(hero + 0x2468) > 0.5f && *(s16 *)(hero + 0x320) == 0) {
                                (*(VT_00656F28 **)(hero + 0x14))->f34(hero, 2, 1, 0, 1);
                                func_L32_004FD190_00656F28(hero, 7, 2, 0, 1, 0.016f, 0.002f);
                            } else if (*(f32 *)(hero + 0x1A4) > 0.060000002f) {
                                if ((*(VT_00656F28 **)(hero + 0x14))->f34(hero, 3, 0, 0, 1) != 0) {
                                    func_L39_0062B4A8(hero, 6, 0, 0, 10.0f);
                                    func_003C4BB0(hero + 0x190, 0.15400001f);
                                }
                            } else {
                                (*(VT_00656F28 **)(hero + 0x14))->f34(hero, 0, 1, 0, 1);
                                func_L32_004FD190_00656F28(hero, 5, 2, 0, 1, 0.016f, 0.002f);
                            }
                        }
                    } else {
                        if (!(u8)LeF_00656F28(hero + 0x2476, 0.0f)) {
                            if (*(s16 *)(hero + 0x330) >= 0x12) {
                                if (func_L39_0062D7C8(hero, *(s16 *)(hero + 0x32C) ? 1 : 5, 0) != 0) {
                                    break;
                                }
                                if (hero[0x1A14] != 0) {
                                    V4_00656F28 dir;
                                    V4_00656F28 probe_end;
                                    s32 i;
                                    f32 x;

                                    for (i = 0; i < 10; i++) {
                                        func_0019D500(hero[0x44ED]);
                                        if (i < 4) {
                                            x = (f32)i * 1.5707964f;
                                        } else {
                                            x = func_L39_005B44C8();
                                        }
                                        func_0038D890(&dir, hero + 0x20, hero + 0x40, x);
                                        func_0038CF68(&dir, &dir, 0.3f);
                                        func_0038CF68(&probe_end, &dir, 0.75f);
                                        vec_add_ab(&probe_end, &probe_end, hero + 0xE0);
                                        if (func_003D3CB0(hero + 0xE0, &probe_end, 2, 0, 0) == 0) {
                                            func_0038CE20(&dir, &dir, -1.0f);
                                            *(u128_t *)(hero + 0x15A0) = *(u128_t *)&dir;
                                            break;
                                        }
                                    }
                                }
                            }
                            if (*(s32 *)(hero + 0x1568) != 0) {
                                SetState_00656F28(hero, 0x17);
                            }
                        }
                    }
                }
                    break;
                case 0x76:
                    if (*(s32 *)(hero + 0x2F0) >= 0x65) {
                        func_L39_00628038(hero, 1);
                        return;
                    }
                    break;
                case 0x7:
                case 0x9:
                case 0xA:
                case 0xB:
                case 0xC:
                case 0xD:
                case 0xE:
                case 0xF:
                case 0x10:
                case 0x11:
                case 0x12:
                case 0x1B:
                case 0x38:
                case 0x68:
                case 0x70:
                case 0x83: {
                    s32 v;
                    s32 t;
                    s16 h;
                    s32 u;
                    s32 c;
                    s32 e;
                    s32 w;
                    if (hero[0x153E] != 0) {
                        s32 n = func_L01_004FF5D8(hero);

                        if (n > 0 && (*(s32 *)(hero + 0x2F0) < n || hero[0x14AC] != 0) && *(s32 *)(hero + 0x2D0) != 0) {
                            if (!DecEq_00656F28(hero + 0x19E4, 0xB) ||
                                func_L01_004606E8(func_L39_005C42E8(0x40, *(s32 *)(hero + 0x2544)), 6, 0,
                                                  *(void **)(hero + 0x2534)) != 0) {
                                v = 1;
                                if (DecEq_00656F28(hero + 0x19E4, 0x1B) || hero[0x14AC] != 0) {
                                    if (func_L01_004606E8(func_L39_005C42E8(0x40, *(s32 *)(hero + 0x2544)), 6, 0,
                                                          *(void **)(hero + 0x2534)) == 0) {
                                        v = 0;
                                    }
                                }
                                if (D_001A5810.bA4[*(s32 *)(hero + 0x2544)] == 2) {
                                    if (hero[0x3E7] == 3) {
                                        v = 0;
                                    }
                                }
                                if (DecEq_00656F28(hero + 0x19E4, 0xB)) {
                                    if (hero[0x14AC] == 0) {
                                        v = 0;
                                    }
                                }
                                if (v != 0 && func_L01_004606E8(0x1F000, 4, 0, *(void **)(hero + 0x2534)) != 0 &&
                                    (*(s32 *)(*(u8 **)(hero + 0x2534) + 0x1A0) & func_L39_005C42E8(8, *(s32 *)(hero + 0x2544)))) {
                                    SetState_00656F28(hero, 0xB);
                                    break;
                                }
                            }
                        }
                    }
                    if (DecEq_00656F28(hero + 0x19E4, 0x1B) && *(s32 *)(hero + 0x2F0) >= 0x12 && *(f32 *)(hero + 0x208) > 0.7f) {
                        hero[0x1A0B] = 0;
                        hero[0x1A0C] = 0;
                    }
                    if (*(s16 *)(hero + 0x152A) < *(s32 *)(hero + 0x2F0)) {
                        if (hero[0x14AC] == 0) {
                            SetState_00656F28(hero, 6);
                            break;
                        }
                    } else if (hero[0x14AC] == 0 && (DecEq_00656F28(hero + 0x19E4, 0xA) || DecEq_00656F28(hero + 0x19E4, 0x10))) {
                        if (*(f32 *)(hero + 0x208) < 0.9f && hero[0x216] != 0 && func_0038CEA8(hero + 0x120) > 0.14000002f) {
                            f32 x = func_0038CEA8(hero + 0x140);

                            if (x < func_0038CEA8(hero + 0x120) * 0.5f && *(s32 *)(hero + 0x1568) == 0 &&
                                *(f32 *)(hero + 0x2AC) < 2.0f) {
                                SetState_00656F28(hero, 0x79);
                                break;
                            }
                        }
                    }
                    w = 0;
                    if (DecEq_00656F28(hero + 0x19E4, 0xE) && *(f32 *)(hero + 0x628) < 35.0f) {
                        w = 1;
                    }
                    h = *(s16 *)(hero + 0x14BC);
                    t = *(s32 *)(hero + 0x2F0);
                    if (h < t) {
                        if (t == h + 1) {
                            if (hero[0x14AD] != 0) {
                                f32 x = (f32)(*(s32 *)(hero + 0x1440) - t);

                                if (x > 0.0f) {
                                    func_L39_0062B740(hero, *(f32 *)(hero + 0x1448), x, *(f32 *)(hero + 0x1524), -1.0f);
                                }
                            } else if (!DecEq_00656F28(hero + 0x19E4, 0xE)) {
                                func_L39_00632458(hero, hero + 0xA0, hero + 0x120, &fall_ticks, *(f32 *)(hero + 0x1530));
                                func_L39_0062B740(hero, *(f32 *)(hero + 0x14D8), (f32)fall_ticks, *(f32 *)(hero + 0x1524), -1.0f);
                                if (*(f32 *)(hero + 0x610) > 1.5f) {
                                    *(f32 *)(hero + 0x610) = 1.5f;
                                }
                            }
                            break;
                        }
                        if (hero[0x14AD] != 0 && t >= *(s32 *)(hero + 0x1440) && t < *(s32 *)(hero + 0x1444)) {
                            f32 x = (f32)(*(s32 *)(hero + 0x1450) - *(s32 *)(hero + 0x1440));
                            if (x > 0.0f) {
                                func_L39_0062B740(hero, *(f32 *)(hero + 0x14D8), x, *(f32 *)(hero + 0x1524), -1.0f);
                            }
                            break;
                        }
                        if (*(s32 *)(hero + 0x2C8) == 1) {
                            func_L39_00647FE0(hero, 3, 0x18, 1);
                        }
                        if (hero[0x14AC] != 0) {
                            hero[0x14AC]++;
                        } else if (*(s16 *)(hero + 0x2DE) == 0 && hero[0x14AE] != 0 && w == 0) {
                            func_L39_0063A2E8(hero);
                            hero[0x14AC] = 1;
                            if (*(f32 *)(hero + 0x2468) < 0.2f && *(f32 *)(hero + 0xFB4) > 0.050000004f) {
                                *(f32 *)(hero + 0xFB4) = 0.050000004f;
                            }
                            func_L32_004FD190_00656F28(hero, 5, 2, 0, 1, 0.016f, 0.002f);
                            if (w == 0) {
                                s32 k = (s32)*(f32 *)(hero + 0x14E0) + 2;

                                if (*(f32 *)(hero + 0x628) < *(f32 *)(hero + 0x14DC) - 1.5f) {
                                    func_L39_0062B4A8(hero, func_L39_0063D0F0(hero, moby[0x43]), k, 0, 6.0f);
                                }
                            }
                        }
                        if (hero[0x14AC] != 0) {
                            *(f32 *)(hero + 0x610) = 1.0f;
                        } else if (hero[0x14AE] != 0) {
                            if (moby[0x41] < (s32)*(f32 *)(hero + 0x14E0)) {
                                if (DecEq_00656F28(hero + 0x19E4, 0xE) && *(f32 *)(hero + 0x628) < 37.0f) {
                                    func_003C4138(hero + 0x610, 1.0f, 0.21600002f);
                                } else {
                                    *(s16 *)(hero + 0x14BE) = func_L39_0063C000(hero, 60.0f, *(f32 *)(hero + 0x1530), -1.0f);
                                    func_L39_0062B740(hero, *(f32 *)(hero + 0x14DC), (f32)*(s16 *)(hero + 0x14BE),
                                                      *(f32 *)(hero + 0x1524), 0.28800002f);
                                }
                                if (w == 0) {
                                    s32 k = (s32)*(f32 *)(hero + 0x14E0) + 2;

                                    if (*(f32 *)(hero + 0x610) > 1.8f) {
                                        func_L39_0062B4A8(hero, func_L39_0063D0F0(hero, moby[0x43]), k, 0,
                                                          (f32)(*(s16 *)(hero + 0x14BE) + 3));
                                    }
                                }
                                if (*(f32 *)(hero + 0x610) < 0.2f) {
                                    *(f32 *)(hero + 0x610) = 0.2f;
                                }
                                if (*(f32 *)(hero + 0x610) > 2.7f) {
                                    *(f32 *)(hero + 0x610) = 2.7f;
                                }
                            }
                            if (DecEq_00656F28(hero + 0x19E4, 9) && *(f32 *)(hero + 0x14DC) - *(f32 *)(hero + 0x628) > 6.0f &&
                                (func_L39_0063D0F0(hero, moby[0x42]) == 8 || func_L39_0063D0F0(hero, moby[0x42]) == 9) &&
                                moby[0x42] == moby[0x43] &&
                                *(f32 *)(hero + 0xFB0) < D_L39_00246000.f10[0] * 0.020000001f * 0.1f &&
                                *(f32 *)(hero + 0x1A4) < 0.050000004f) {
                                f32 x = 7.0f / *(f32 *)(hero + 0x610);

                                if (x > 8.0f) {
                                    x = 8.0f;
                                }
                                func_L39_0062B4A8(hero, 7, ((s32)*(f32 *)(hero + 0x628) + 4) / 2, 0, x);
                                Set_00656F28(hero + 0x19E4, 7);
                            }
                            if ((s32)*(f32 *)(hero + 0x628) == (s32)*(f32 *)(hero + 0x14DC)) {
                                *(f32 *)(hero + 0x610) = 0.0f;
                            }
                        }
                        if (hero[0x14AC] != 0 && DecEq_00656F28(hero + 0x19E4, 0xA)) {
                            if ((*(VT_00656F28 **)(hero + 0x14))->f34(hero, 3, 0, 0, 1) != 0) {
                                func_L39_0062B4A8(hero, 5, 0, 0, -2.0f);
                                func_0038CE20(hero + 0x190, hero + 0x190, 0.8f);
                            }
                        } else if (hero[0x14AC] != 0 && hero[0x378] == 0 && *(s16 *)(hero + 0x320) == 0 &&
                                   func_L01_004606E8(func_L39_005C42E8(0x40, *(s32 *)(hero + 0x2544)), 7, 0,
                                                     *(void **)(hero + 0x2534)) != 0 &&
                                   *(s16 *)(hero + 0x2DE) < 3) {
                            if (*(s16 *)(hero + 0x3E4) != 0 ||
                                (*(s32 *)(hero + 0x1310) == 1 && func_L01_004606E8(0x28, 2, 0, *(void **)(hero + 0x2534)) != 0 &&
                                 func_L39_006212E8(hero) != 0xA)) {
                                if (!DecEq_00656F28(hero + 0x19E4, 0x10) && *(f32 *)(hero + 0x2468) > 0.9f &&
                                    func_L39_00629DE0(hero) != 2 &&
                                    (D_001A5810.bA4[*(s32 *)(hero + 0x2544)] != 2 || hero[0x3E7] != 3)) {
                                    SetState_00656F28(hero, 0xB);
                                    break;
                                }
                            }
                            if (*(f32 *)(hero + 0xFB0) > D_L39_00246000.f4[0] &&
                                func_0038DBA0(*(f32 *)(hero + 0xFD0), *(f32 *)(hero + 0xB8)) < 1.0471976f &&
                                D_L39_00246000.f10[0] * 0.020000001f * 0.85f < *(f32 *)(hero + 0x1A4)) {
                                SetState_00656F28(hero, 9);
                            } else {
                                SetState_00656F28(hero, 7);
                            }
                        } else {
                            if (hero[0x14AC] >= 2 && !DecEq_00656F28(hero + 0x19E4, 0xA)) {
                                func_L39_00638848(hero);
                            } else if (hero[0x14AE] != 0 && *(s32 *)(hero + 0x2F0) >= *(s16 *)(hero + 0x153A) &&
                                       *(f32 *)(hero + 0x2AC) > *(f32 *)(hero + 0x1520)) {
                                SetState_00656F28(hero, 6);
                            }
                            if (DecEq_00656F28(hero + 0x19E4, 0x10) && *(s32 *)(hero + 0x2F0) >= 0x33 &&
                                *(f32 *)(hero + 0x2AC) > 1.5f) {
                                SetState_00656F28(hero, 6);
                                break;
                            }
                            e = 0;
                            if (DecEq_00656F28(hero + 0x19E4, 7) || DecEq_00656F28(hero + 0x19E4, 9) ||
                                DecEq_00656F28(hero + 0x19E4, 0x11)) {
                                e = 1;
                            }
                            if (DecB_00656F28(hero + 0x310) && hero[0x14AC] == 0 && e != 0 &&
                                (!DecEq_00656F28(hero + 0x19E4, 0x11) || *(s32 *)(hero + 0x2F0) >= 0x16)) {
                                u = 6;
                                /* the same value in both cases, on both discs (retail's movz) */
                                if (DecEq_00656F28(hero + 0x19E4, 0x11)) {
                                    u = 6;
                                }
                                if (func_L01_004606E8(func_L39_005C42E8(0x40, *(s32 *)(hero + 0x2544)), u, &press_age,
                                                      *(void **)(hero + 0x2534)) != 0 &&
                                    press_age < *(s32 *)(hero + 0x2F0)) {
                                    SetState_00656F28(hero, 0x11);
                                    break;
                                }
                            }
                            if (DecEq_00656F28(hero + 0x19E4, 0xA) || DecEq_00656F28(hero + 0x19E4, 0x10)) {
                                if (*(s32 *)(hero + 0x2F0) >= 0x16 && *(s16 *)(hero + 0x2DA) != 0) {
                                    *(s16 *)(hero + 0x1536) = 0x11;
                                }
                            }
                            /* retail evaluates a state test here whose body has no effect */
                            if (DecEq_00656F28(hero + 0x19E4, 0xD)) {
                                c = 0;
                            }
                            if (DecEq_00656F28(hero + 0x19E4, 0xE) && *(f32 *)(hero + 0x2AC) > 4.0f) {
                                if (hero[0x14AE] == 0 && *(f32 *)(hero + 0x610) < 1.3f) {
                                    func_003C4138(hero + 0x610, 1.3f, 0.120000005f);
                                }
                                *(s16 *)(hero + 0x1536) = 0xE;
                            }
                            c = *(s32 *)(hero + 0x2F0) - 4;
                            if (c <= 1) {
                                c = 2;
                            }
                            if (c >= 0x1A) {
                                c = 0x19;
                            }
                            if (!(*(unsigned long *)(hero + 0x14A8) & ((unsigned long)0xFF0000FF << 32))) {
                                if (func_L01_004606E8(func_L39_005C42E8(0x40, *(s32 *)(hero + 0x2544)), c, 0,
                                                      *(void **)(hero + 0x2534)) != 0 ||
                                    DecEq_00656F28(hero + 0x19E4, 0xE) || DecEq_00656F28(hero + 0x19E4, 0xF) ||
                                    DecEq_00656F28(hero + 0x19E4, 0xD)) {
                                    if (!DecEq_00656F28(hero + 0x19E4, 0xE) && hero[0x1A07] == 0 &&
                                        (hero[0x378] == 0 || !(*(f32 *)(hero + 0x2AC) < 0.4f)) && hero[0x153F] != 0 &&
                                        *(s32 *)(hero + 0x2F0) >= 0xD &&
                                        (hero[0x14AE] == 0 ||
                                         (*(f32 *)(hero + 0x2AC) > 0.7f &&
                                          fabs_asm(func_L39_00632678(hero, hero + 0x120)) < 0.11600001f))) {
                                        SetState_00656F28(hero, 0xE);
                                    }
                                }
                            }
                            if (*(s32 *)(hero + 0x1568) != 0 && !DecEq_00656F28(hero + 0x19E4, 0xB)) {
                                SetState_00656F28(hero, 0x17);
                            }
                        }
                    }
                }
                    break;
                case 0x16:
                    if (*(f32 *)(hero + 0x628) > 12.5f && *(s16 *)(hero + 0x2DE) != 0 && *(f32 *)(hero + 0x2AC) > 1.0f) {
                        SetState_00656F28(hero, 6);
                        break;
                    }
                    if (*(s32 *)(hero + 0x2F0) >= 0x17) {
                        if ((u8)LeF_00656F28(hero + 0x2476, 0.0f)) {
                            SetState_00656F28(hero, 0x39);
                        } else if (hero[0x2500] != 0) {
                            SetState_00656F28(hero, 0x1D);
                        } else {
                            (*(VT_00656F28 **)(hero + 0x14))->f34(hero, 0, 0, 0, 1);
                        }
                    }
                    break;
                case 0x8E:
                    if (*(s32 *)(hero + 0x618) & 2) {
                        func_L39_0062B4A8(hero, 0x41, 0, 0, 2.0f);
                    }
                    if (*(s32 *)(hero + 0x2F0) >= 0x33) {
                        func_L39_00628038(hero, 0);
                    }
                    break;
                case 0x1:
                case 0x1D: {
                    u8 f;
                    u8 g;
                    u8 h;
                    s32 t;
                    if (hero[0x24FE] != 0) {
                        if (*(f32 *)(hero + 0x628) > 34.0f) {
                            hero[0x24FE] = 0;
                        }
                        if (hero[0x1A14] != 0 && func_L39_00632C48(hero, 32.0f) != 0) {
                            func_L39_0063BA40(hero);
                        }
                    } else {
                        if (func_L39_0063D0F0(hero, moby[0x43]) != func_L39_006223B0(hero, 0) && (*(s32 *)(hero + 0x618) & 2)) {
                            f = 0;
                            if (hero[0x1A07] != 0 && hero[0x1A05] != 0 &&
                                ((*(u8 **)(hero + 0x2524))[0x43] == *(s32 *)(hero + 0x2448) || *(s32 *)(hero + 0x748) != 0)) {
                                f = 1;
                            }
                            if (f == 0) {
                                hero[0x1A07] = 0;
                                if (hero[0x24FD] != 0) {
                                    func_L39_0062B4A8(hero, 0xD, 0, 0, 7.0f);
                                } else {
                                    func_L39_0062B4A8(hero, func_L39_006223B0(hero, 0), 0, 0, -2.0f);
                                }
                            }
                        }
                        if (hero[0x1A05] == 0 || hero[0x1A0A] != 0) {
                            if (hero[0x24FD] == 0 &&
                                (*(s32 *)(*(u8 **)(hero + 0x2534) + 0x1A0) & func_L39_005C42E8(8, *(s32 *)(hero + 0x2544))) &&
                                *(s16 *)(hero + 0x320) == 0) {
                                func_L39_0062B4A8(hero, 0xD, 0, 0, 7.0f);
                                hero[0x24FD] = 1;
                                func_L39_00656DB0((O_00656DB0 *)hero);
                            } else if (!(*(s32 *)(*(u8 **)(hero + 0x2534) + 0x1A0) &
                                         func_L39_005C42E8(8, *(s32 *)(hero + 0x2544)))) {
                                g = (*(u8 **)(hero + 0x2524))[0x43];
                                if (g != 0 && g != 3) {
                                    hero[0x24FD] = 0;
                                }
                            }
                        }
                        if (!(*(s32 *)(*(u8 **)(hero + 0x2534) + 0x1A0) & func_L39_005C42E8(4, *(s32 *)(hero + 0x2544)))) {
                            if ((*(s32 *)(*(u8 **)(hero + 0x2534) + 0x1A0) & func_L39_005C42E8(8, *(s32 *)(hero + 0x2544))) &&
                                !(func_L39_005C2F50(*(u8 **)(hero + 0x2534)) & 0x10) && *(s16 *)(hero + 0x320) == 0) {
                                SetState_00656F28(hero, 4);
                            } else {
                                (*(VT_00656F28 **)(hero + 0x14))->f34(hero, 0, 0, 0, 1);
                                if (hero[0x1A07] == 0 || (func_L39_006212E8(hero) != 6 && func_L39_006212E8(hero) != 0xC)) {
                                    s32 k;

                                    t = func_L39_006223B0(hero, 1);
                                    k = (*(u8 **)(hero + 0x2524))[0x43] == 0x1A ? 10 : 7;
                                    if ((*(u8 **)(hero + 0x2524))[0x43] != t) {
                                        func_L39_0062B4A8(hero, t, 0, 0, (f32)k);
                                    }
                                }
                            }
                            D_001D6D98_sda = 0;
                        }
                    }
                }
                    break;
                case 0x1F:
                    if (*(s32 *)(hero + 0x450) != 0 && *(s32 *)(hero + 0x61C) == 0 && *(f32 *)(hero + 0x628) > 20.0f) {
                        (*(VT_00656F28 **)(hero + 0x14))->f34(hero, 0, 0, 0, 1);
                    }
                    break;
                case 0x22:
                    if (*(f32 *)(hero + 0x628) > 19.0f &&
                        func_L01_004606E8(func_L39_005C42E8(0x40, *(s32 *)(hero + 0x2544)), 9, 0, *(void **)(hero + 0x2534)) != 0) {
                        if (*(s32 *)(*(u8 **)(hero + 0x2534) + 0x1A0) & func_L39_005C42E8(8, *(s32 *)(hero + 0x2544))) {
                            func_L39_00638C28(hero);
                        } else {
                            SetState_00656F28(hero, 7);
                        }
                    } else if (*(f32 *)(hero + 0x628) >= 21.0f) {
                        (*(VT_00656F28 **)(hero + 0x14))->f34(hero, 0, 0, 0, 1);
                    }
                    break;
                }
            }
        }
    }
    if (old_state_type != Dec_00656F28(hero + 0x19E6)) {
        func_L39_0063A0F0(hero);
    }
    if (old_substate != Dec_00656F28(hero + 0x19E5)) {
        *(s32 *)(hero + 0x2F8) = 0;
    }
    if (old_anim != moby[0x43]) {
        *(s32 *)(hero + 0x2FC) = 0;
    }
}
/* localdecomp:end func_L39_00656F28 */
