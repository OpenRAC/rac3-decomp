#include "common.h"

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 b0;
    u8 b1;
    u8 b2;
} S_00627EF8;

/* declared by functions of L39_00622990.c, which this file was cut from */
extern u8 D_L39_004997E0[];
extern void func_L39_00623FB8(void *);
extern void func_L39_006244E0(u8 *);

/* declared by functions of L39_00623FB8.c, which this file was cut from */
extern u8 D_L39_004997E0[];

/* localdecomp:start func_L39_00627EF8 */
extern void func_14AD08(s32, s32, s32, s32, s32, void *);
extern u8 D_001A5CD0[];

/* Sends a 16-byte network message holding the vector v, the hero's player index and two bytes of
   the record at +0x2558; with flag, bit 0x40 of the last byte is set. Nothing is sent while the
   network state's +0x170 word is set. */
void func_L39_00627EF8(u8 *hero, f32 *push, s32 set_bit_40) {
    S_00627EF8 message;
    u8 *record;
    u8 *network;

    message.b1 = hero[0x2544];
    record = *(u8 **)(hero + 0x2558);
    message.b0 = record[0xC34];
    message.b2 = record[0xC31];
    if (set_bit_40 != 0) {
        message.b2 |= 0x40;
    }
    network = D_001A5CD0;
    message.x = push[0];
    message.y = push[1];
    message.z = push[2];
    if (*(s32 *)(network + 0x170) == 0) {
        s32 net_id = *(s32 *)(network + 4);
        u8 client_index = network[0x7D4];
        func_14AD08(client_index | 0x80, net_id, -1, *(s32 *)0x2405E4, 16, &message);
    }
}
/* localdecomp:end func_L39_00627EF8 */

/* localdecomp:start func_L39_00627F88 */
typedef struct {
    f32 x;
    f32 y;
    f32 z;
    u8 pad0[2];
    u8 flags;
} Msg6257B0;

extern void func_0038CC88(void *, void *, s32);
extern void func_003C4A40(s32, void *);

/* Takes in the message func_L39_00627EF8 sends, for a hero on another console: the first one is
   copied to +0x24EC, later ones add their vector and flags to it. */
void func_L39_00627F88(u8 *hero, Msg6257B0 *message) {
    if (hero[6676] != 0) {
        return;
    }
    if (hero[9468] == 0) {
        hero[9468] = 1;
        func_0038CC88(hero + 9452, message, 16);
    } else {
        hero[9466] |= message->flags;
        *(f32 *)(hero + 9452) += message->x;
        *(f32 *)(hero + 9456) += message->y;
        *(f32 *)(hero + 9460) += message->z;
    }
    if ((*(s8 *)(hero + 9465) & 0xF0) == 0) {
        func_003C4A40(*(s32 *)(hero + 9508), hero + 9476);
    }
}
/* localdecomp:end func_L39_00627F88 */

/* localdecomp:start func_L39_00628038 */
typedef union Buf_00628038 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[2];
} Buf_00628038;

extern u8 D_L39_004997E1[];
extern u32 D_L39_0024B9C8;

/* Reads a protected 32-bit value: gathers its bytes from the pool column the handle selects and
   unmasks them with the handle's address. An unused handle reads as 0. */
static inline u32 Dec_00628038(u8 *handle) {
    Buf_00628038 buf;
    u32 key;
    u32 word;
    s32 slot;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *out;

    if (*handle == 0) {
        return 0;
    }
    slot = *handle;
    rotation = ((u32)handle - slot) & 7;
    column = slot + 1;
    out = buf.b;
    for (i = 0; i < 40; i += 5) {
        *out++ = D_L39_004997E0[column + ((rotation + i) & 7) * 255];
    }
    key = buf.w[0] ^ (u32)handle;
    word = buf.w[1] ^ key;
    buf.w[0] = key;
    buf.w[1] = word;
    return word;
}

/* Tests whether a protected 32-bit value equals v. */
static inline s32 DecEq_00628038(u8 *handle, s32 value) {
    return Dec_00628038(handle) == value;
}

/* Gives a protected value's handle a new slot before a write: an unused handle (0) takes the
   next number from byte 0 of the pool, otherwise it swaps with the pool's spare slot. */
static inline void Prep_00628038(u8 *handle) {
    s32 old_slot;
    if (*handle == 0) {
        *handle = ++D_L39_004997E0[0];
    } else {
        old_slot = *handle;
        *handle = D_L39_004997E1[0];
        D_L39_004997E1[0] = old_slot;
    }
}

/* Writes a protected 16-bit value: moves the handle to a new slot, then scatters the masked
   bytes over the pool. */
static inline void Set16_00628038(u8 *handle, s16 value) {
    u8 *hash_handle = handle;
    Buf_00628038 buf;
    u32 key;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *in;

    Prep_00628038(handle);
    key = ((u32 *)D_L39_004997E0)[((u32)hash_handle * D_L39_0024B9C8) % 510];
    rotation = ((u32)handle - *handle) & 7;
    buf.h[2] = value;
    buf.w[0] = (u32)handle ^ key;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
    column = *handle + 1;
    in = buf.b;
    for (i = 0; i < 24; i += 3) {
        D_L39_004997E0[column + ((rotation + i) & 7) * 255] = *in++;
    }
}

typedef struct Pkt_00628038 {
    s8 b0;
    u8 b1;
    u8 b2;
    u8 b3;
    u8 b4;
    u8 pad5[3];
    s32 w8;
} Pkt_00628038;

typedef struct VT_00628038 {
    u8 pad0[0x1C];
    s32 (*f1C)(void *, s32);
    u8 pad20[0x34 - 0x20];
    s32 (*f34)(void *, s32, s32, s32, s32);
} VT_00628038;

typedef struct Sub_00628038 {
    u8 pad0[0xAA];
    s16 hAA;
} Sub_00628038;

typedef struct Obj_00628038 {
    u8 pad0[3];
    u8 b3;
    u8 pad4[0x14 - 4];
    VT_00628038 *vt;
    u8 pad18[0x1C - 0x18];
    Sub_00628038 *p1C;
    u8 pad20[0x2544 - 0x20];
    u8 b2544;
} Obj_00628038;

typedef struct Net_00628038 {
    u8 pad0[4];
    s32 w4;
    u8 pad8[0x170 - 8];
    s32 w170;
    u8 pad174[0x7D4 - 0x174];
    u8 b7D4;
} Net_00628038;

extern s32 D_L39_002405B8;
extern Obj_00628038 *func_L39_0061D1D8(s32);
extern s32 func_L39_0066F558(s32);
extern s32 func_L39_005B4398(s32);
extern void func_0014AD08(s32, s32, s32, s32, s32, void *);
extern void func_L39_00670AE0(void *);
extern s32 func_L39_0053D838(void *);

/* Kills the hero: does nothing if he is already in state 0x90, otherwise (on his own console)
   tells the other machines who killed him and how, starts the respawn timer and enters state
   0x90. keep_weapons is stored at +0x2501 and stops the respawn from leaving his weapons behind. */
void func_L39_00628038(u8 *hero, s32 keep_weapons) {
    s32 already_dead;

    if (DecEq_00628038(hero + 0x19E4, 0x90)) {
        return;
    }
    if (keep_weapons != 0) {
        hero[0x2501] = 1;
    } else {
        hero[0x2501] = 0;
    }
    already_dead = DecEq_00628038(hero + 0x19E8, 0x14);
    if (hero[0x1A14] != 0) {
        if (!already_dead) {
            Pkt_00628038 message;
            Obj_00628038 *killer;

            killer = func_L39_0061D1D8(*(s32 *)(hero + 0x24CC));
            if (killer != 0 && (killer->b3 & 0xF) == 0 && killer->vt->f1C(killer, *(s32 *)(hero + 0x2548)) == 0) {
                message.b0 = killer->b2544;
            } else if (killer != 0 && (killer->b3 & 0xF) == 2 && killer->p1C != 0) {
                message.b0 = func_L39_0066F558(killer->p1C->hAA);
            } else {
                message.b0 = -1;
            }
            message.b2 = hero[0x2544];
            message.b1 = Dec_00628038(hero + 0x19E4);
            message.b3 = hero[0x24D0];
            message.w8 = *(s32 *)(hero + 0x24CC);
            message.b4 = func_L39_005B4398(0x10);
            if (((Net_00628038 *)D_001A5CD0)->w170 == 0) {
                func_0014AD08(((Net_00628038 *)D_001A5CD0)->b7D4 | 0x40, ((Net_00628038 *)D_001A5CD0)->w4, -1, D_L39_002405B8, 0xC, &message);
            }
            func_L39_00670AE0(&message);
        }
    }
    Set16_00628038(hero + 0x31C, func_L39_0053D838(hero));
    *(s32 *)(hero + 0x610) = 0;
    hero[0x1A13] = 0;
    (*(VT_00628038 **)(hero + 0x14))->f34(hero, 0x90, 0, 1, 1);
}
/* localdecomp:end func_L39_00628038 */

/* localdecomp:start func_L39_00628428 */
typedef union Buf_00628428 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[2];
} Buf_00628428;

extern u8 D_L39_004997E0[];
extern u8 D_L39_004997E1[];
extern u32 D_L39_0024B9C8;

/* Gives a protected value's handle a new slot before a write: an unused handle (0) takes the
   next number from byte 0 of the pool, otherwise it swaps with the pool's spare slot. */
static inline void Prep_00628428(u8 *handle) {
    s32 old_slot;
    if (*handle == 0) {
        *handle = ++D_L39_004997E0[0];
    } else {
        old_slot = *handle;
        *handle = D_L39_004997E1[0];
        D_L39_004997E1[0] = old_slot;
    }
}

/* Reads a protected float from the pool. An unused handle reads as 0. */
static inline f32 DecF_00628428(u8 *handle) {
    Buf_00628428 buf;
    u32 key;
    s32 slot;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *out;

    if (*handle == 0) {
        return 0.0f;
    }
    slot = *handle;
    rotation = ((u32)handle - slot) & 7;
    column = slot + 1;
    out = buf.b;
    for (i = 0; i < 40; i += 5) {
        *out++ = D_L39_004997E0[column + ((rotation + i) & 7) * 255];
    }
    key = buf.w[0] ^ (u32)handle;
    buf.w[0] = key;
    buf.w[1] ^= key;
    return buf.f[1];
}

/* Writes a protected float: moves the handle to a new slot, then scatters the masked bytes over
   the pool. */
static inline void SetF_00628428(u8 *handle, f32 value) {
    u8 *hash_handle = handle;
    Buf_00628428 buf;
    u32 key;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *in;

    Prep_00628428(handle);
    key = ((u32 *)D_L39_004997E0)[((u32)hash_handle * D_L39_0024B9C8) % 510];
    rotation = ((u32)handle - *handle) & 7;
    buf.w[0] = (u32)handle ^ key;
    buf.f[1] = value;
    buf.w[1] ^= key;
    column = *handle + 1;
    in = buf.b;
    for (i = 0; i < 40; i += 5) {
        D_L39_004997E0[column + ((rotation + i) & 7) * 255] = *in++;
    }
}

typedef struct Mp_00628428 {
    u8 pad0[0x19A];
    s8 b19A;
    u8 pad19B;
    s8 b19C;
} Mp_00628428;

typedef struct Obj_00628428 {
    u8 pad0[0x34];
    u16 h34;
} Obj_00628428;

typedef struct Cam_00628428 {
    u8 pad0[0x44];
    f32 f44;
} Cam_00628428;

typedef struct Lnk_00628428 {
    u8 pad0[4];
    Cam_00628428 *p4;
} Lnk_00628428;

typedef struct Ret_00628428 {
    u8 pad0[0xE];
    u8 bE;
} Ret_00628428;

extern Mp_00628428 *D_L39_00241640;
extern void func_L39_00629290();
extern void func_L39_00628760(void *);
extern void func_L39_00647AD0(void *, s32);
extern s32 func_L39_00647A20(void *);
extern void func_L39_00673540(void *, s32, s32);
extern void func_L39_00673A80(void *, s32);
extern void func_L39_00629098(u8 *);
extern Ret_00628428 *func_00382348(void *);
extern void func_L39_00671448(void *, void *, void *, s32);
extern void func_L39_00637EC8(void *, void *, void *, s32, s32, s32, s32);
extern void func_L39_00647730(void *, void *);
extern void func_L39_0063A030(void *, s32, s32);

/* Respawns the hero: drops what he carried, empties his inventory, gives him new starting
   weapons, sets health to 15 and, on his own console, puts him at a spawn point. */
void func_L39_00628428(u8 *hero) {
    u8 spawn_pos[16];
    u8 spawn_rot[16];
    s32 weapon;
    Ret_00628428 *damage_record;

    if (hero[0x1A14] != 0 && hero[0x2501] == 0) {
        func_L39_00629290();
    }
    *(s8 *)(hero + 0x2502) = -1;
    func_L39_00628760(hero);
    if (D_L39_00241640->b19C != 0) {
        func_L39_00647AD0(hero, 3);
    } else {
        weapon = func_L39_00647A20(hero);
        func_L39_00673540(hero + 0x1A40, weapon, 1);
        func_L39_00673A80(hero + 0x1A40, weapon);
    }
    if (D_L39_00241640->b19A != 0) {
        func_L39_00673540(hero + 0x1A40, 0xF, 0);
    }
    hero[0x1A0A] = 0;
    (*(Obj_00628428 **)(hero + 0x2524))->h34 &= 0x7FFF;
    hero[0x1A15] = 0;
    func_L39_00629098(hero);
    *(s32 *)(hero + 0x2458) = 0;
    SetF_00628428(hero + 0x2476, 15.0f);
    if (*(Lnk_00628428 **)(hero + 0x2558) != 0 && (*(Lnk_00628428 **)(hero + 0x2558))->p4 != 0 &&
        (hero[0x1A14] != 0 || (*(Lnk_00628428 **)(hero + 0x2558))->p4->f44 == 0.0f)) {
        (*(Lnk_00628428 **)(hero + 0x2558))->p4->f44 = DecF_00628428(hero + 0x2476);
    }
    damage_record = func_00382348(*(void **)(hero + 0x2524));
    if (damage_record != 0) {
        damage_record->bE = 1;
    }
    if (hero[0x1A14] != 0) {
        func_L39_00671448(hero, spawn_pos, spawn_rot, 0);
        func_L39_00637EC8(hero, spawn_pos, spawn_rot, 0, 1, 1, 1);
        func_L39_00647730(hero, spawn_pos);
        *(s32 *)(hero + 0xF0) = 0;
        *(s32 *)(hero + 0xF4) = 0;
        *(s16 *)(hero + 0x2488) = 1;
        *(f32 *)(hero + 0xF8) = 2.0f;
        func_L39_0063A030(hero, 0x1A, 0x10);
    }
}
/* localdecomp:end func_L39_00628428 */

/* localdecomp:start func_L39_00628760 */
typedef union Buf_00628760 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} Buf_00628760;

extern u8 D_L39_00480760[];
extern u8 D_L39_00480761[];
extern u8 D_L39_00483A00[];
extern u8 D_L39_00483A01[];
extern u8 D_L39_0049AAC0[];
extern u8 D_L39_0049AAC1[];
extern u8 D_L39_0049C340[];
extern u8 D_L39_0049C341[];
extern u32 D_L39_0024B9C8;
extern void func_L39_00640698(void *);
extern void func_L39_00673540(void *, s32, s32);

/* Gives a protected value's handle a new slot before a write, in the first of the four inventory
   pools. */
static inline void PrepA_00628760(u8 *handle) {
    s32 old_slot;
    if (*handle == 0) {
        *handle = ++D_L39_00480760[0];
    } else {
        old_slot = *handle;
        *handle = D_L39_00480761[0];
        D_L39_00480761[0] = old_slot;
    }
}

/* Gives a protected value's handle a new slot before a write, in the second of the four
   inventory pools. */
static inline void PrepB_00628760(u8 *handle) {
    s32 old_slot;
    if (*handle == 0) {
        *handle = ++D_L39_0049AAC0[0];
    } else {
        old_slot = *handle;
        *handle = D_L39_0049AAC1[0];
        D_L39_0049AAC1[0] = old_slot;
    }
}

/* Gives a protected value's handle a new slot before a write, in the third of the four inventory
   pools. */
static inline void PrepC_00628760(u8 *handle) {
    s32 old_slot;
    if (*handle == 0) {
        *handle = ++D_L39_00483A00[0];
    } else {
        old_slot = *handle;
        *handle = D_L39_00483A01[0];
        D_L39_00483A01[0] = old_slot;
    }
}

/* Gives a protected value's handle a new slot before a write, in the fourth of the four
   inventory pools. */
static inline void PrepD_00628760(u8 *handle) {
    s32 old_slot;
    if (*handle == 0) {
        *handle = ++D_L39_0049C340[0];
    } else {
        old_slot = *handle;
        *handle = D_L39_0049C341[0];
        D_L39_0049C341[0] = old_slot;
    }
}

/* Writes 0 to a protected value of the first inventory pool. */
static inline void ClrA_00628760(void *value_handle) {
    u8 *handle = value_handle;
    Buf_00628760 buf;
    u32 key;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *in;

    PrepA_00628760(handle);
    key = ((u32 *)D_L39_00480760)[((u32)handle * D_L39_0024B9C8) % 386];
    rotation = ((u32)handle - *handle) & 7;
    buf.w[0] = (u32)handle ^ key;
    buf.w[1] = key;
    column = *handle + 1;
    in = buf.b;
    for (i = 0; i < 24; i += 3) {
        s32 index = ((rotation + i) & 7) * 193 + column;
        D_L39_00480760[index] = *in++;
    }
}

/* Writes a protected 16-bit value in the third inventory pool. */
static inline void Set16C_00628760(u8 *handle, s16 value) {
    u8 *hash_handle = handle;
    Buf_00628760 buf;
    u32 key;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *in;

    PrepC_00628760(handle);
    key = ((u32 *)D_L39_00483A00)[((u32)hash_handle * D_L39_0024B9C8) % 418];
    rotation = ((u32)handle - *handle) & 7;
    buf.h[2] = value;
    buf.w[0] = (u32)handle ^ key;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
    column = *handle + 1;
    in = buf.b;
    for (i = 0; i < 24; i += 3) {
        s32 index = ((rotation + i) & 7) * 209 + column;
        D_L39_00483A00[index] = *in++;
    }
}

/* Writes a protected byte in the third inventory pool. */
static inline void SetBC_00628760(u8 *handle, u8 value) {
    u8 *hash_handle = handle;
    Buf_00628760 buf;
    u32 key;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *in;

    PrepC_00628760(handle);
    key = ((u32 *)D_L39_00483A00)[((u32)hash_handle * D_L39_0024B9C8) % 418];
    rotation = ((u32)handle - *handle) & 7;
    buf.b[4] = value;
    buf.w[0] = (u32)handle ^ key;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
    column = *handle + 1;
    in = buf.b;
    for (i = 0; i < 24; i += 3) {
        s32 index = ((rotation + i) & 7) * 209 + column;
        D_L39_00483A00[index] = *in++;
    }
}

/* Writes a protected byte in the second inventory pool. */
static inline void SetBB_00628760(u8 *handle, u8 value) {
    u8 *hash_handle = handle;
    Buf_00628760 buf;
    u32 key;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *in;

    PrepB_00628760(handle);
    key = ((u32 *)D_L39_0049AAC0)[((u32)hash_handle * D_L39_0024B9C8) % 386];
    rotation = ((u32)handle - *handle) & 7;
    buf.b[4] = value;
    buf.w[0] = (u32)handle ^ key;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
    column = *handle + 1;
    in = buf.b;
    for (i = 0; i < 24; i += 3) {
        s32 index = column + ((rotation + i) & 7) * 193;
        D_L39_0049AAC0[index] = *in++;
    }
}

/* Writes a protected 16-bit value in the fourth inventory pool. */
static inline void Set16D_00628760(u8 *handle, s16 value) {
    u8 *hash_handle = handle;
    Buf_00628760 buf;
    u32 key;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *in;

    PrepD_00628760(handle);
    key = ((u32 *)D_L39_0049C340)[((u32)hash_handle * D_L39_0024B9C8) % 258];
    rotation = ((u32)handle - *handle) & 7;
    buf.h[2] = value;
    buf.w[0] = (u32)handle ^ key;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
    column = *handle + 1;
    in = buf.b;
    for (i = 0; i < 24; i += 3) {
        D_L39_0049C340[column + ((rotation + i) & 7) * 129] = *in++;
    }
}

typedef struct G_00628760 {
    u8 pad0[0x478];
    s32 f478;
    u8 pad47C[0x18D0 - 0x47C];
    s32 f18D0[6];
    u8 pad18E8[0x1A13 - 0x18E8];
    u8 b1A13;
    u8 pad1A14[0x1A19 - 0x1A14];
    u8 a1A19[6];
    u8 a1A1F[6];
    u8 a1A25[6];
    u8 a1A2B[6];
    u8 pad1A31;
    u8 a1A32[8];
    u8 pad1A3A[0x1A40 - 0x1A3A];
    u8 b1A40;
    u8 b1A41;
    u8 pad1A42[0x1A52 - 0x1A42];
    u8 a1A52[16];
    u8 a1A62[16];
    u8 a1A72[8];
} G_00628760;

/* Empties the hero's inventory: zeroes the owned and upgraded weapon masks, the per-weapon ammo
   and kill counts and the other protected slots, then gives items 0xB and 0xE. */
void func_L39_00628760(void *hero_arg) {
    G_00628760 *hero = hero_arg;
    s32 i;
    s32 j;
    s32 k;

    Set16C_00628760(&hero->b1A40, 0);
    Set16C_00628760(&hero->b1A41, 0);
    func_L39_00640698(hero);
    for (i = 0; i < 6; i++) {
        *(s32 *)((u8 *)hero + i * 0x50 + 0x478) = 0;
        hero->f18D0[i] = 0;
        ClrA_00628760(&hero->a1A1F[i]);
        ClrA_00628760(&hero->a1A25[i]);
        ClrA_00628760(&hero->a1A2B[i]);
        ClrA_00628760(&hero->a1A19[i]);
    }
    for (j = 0; j < 8; j++) {
        SetBC_00628760(&hero->a1A32[j], 0);
        SetBB_00628760(&hero->a1A72[j], 0);
    }
    for (k = 0; k < 16; k++) {
        Set16C_00628760(&hero->a1A52[k], 0);
        Set16D_00628760(&hero->a1A62[k], 0);
    }
    hero->b1A13 = 0;
    func_L39_00673540(&hero->b1A40, 0xB, 0);
    func_L39_00673540(&hero->b1A40, 0xE, 0);
}
/* localdecomp:end func_L39_00628760 */

/* localdecomp:start func_L39_00629098 */
typedef union Buf_00629098 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[2];
} Buf_00629098;

extern u8 D_L39_004997E0[];
extern u8 D_L39_004997E1[];
extern u32 D_L39_0024B9C8;

/* Gives a protected value's handle a new slot before a write: an unused handle (0) takes the
   next number from byte 0 of the pool, otherwise it swaps with the pool's spare slot. */
static inline void Prep_00629098(u8 *handle) {
    s32 old_slot;
    if (*handle == 0) {
        *handle = ++D_L39_004997E0[0];
    } else {
        old_slot = *handle;
        *handle = D_L39_004997E1[0];
        D_L39_004997E1[0] = old_slot;
    }
}

/* Writes a protected 16-bit value: moves the handle to a new slot, then scatters the masked
   bytes over the pool. */
static inline void Set16_00629098(u8 *handle, s16 value) {
    u8 *hash_handle = handle;
    Buf_00629098 buf;
    u32 key;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *in;

    Prep_00629098(handle);
    buf.h[2] = value;
    key = ((u32 *)D_L39_004997E0)[((u32)hash_handle * D_L39_0024B9C8) % 510];
    rotation = ((u32)handle - *handle) & 7;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
    buf.w[0] = (u32)handle ^ key;
    column = *handle + 1;
    in = buf.b;
    for (i = 0; i < 24; i += 3) {
        D_L39_004997E0[column + ((rotation + i) & 7) * 255] = *in++;
    }
}

/* Reads a protected 16-bit value from the pool; the value is stored twice and copies that
   disagree are divided away. An unused handle reads as 0. */
static inline s16 Dec16_00629098(u8 *handle) {
    Buf_00629098 buf;
    u32 key;
    u32 word;
    s32 slot;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *out;

    if (*handle == 0) {
        return 0;
    }
    slot = *handle;
    rotation = ((u32)handle - slot) & 7;
    column = slot + 1;
    out = buf.b;
    for (i = 0; i < 24; i += 3) {
        *out++ = D_L39_004997E0[column + ((rotation + i) & 7) * 255];
    }
    key = buf.w[0] ^ (u32)handle;
    word = buf.w[1] ^ key;
    buf.w[0] = key;
    buf.w[1] = (word >> 16) / (((word ^ (word >> 16)) << 16) + 1);
    return buf.h[2];
}

extern void func_003C2880(s32);

/* Removes the moby held at +0x13F4, clears the timer at +0x313 and restores the hero's standard
   collision heights (0.8 and 0.7) and radius (0.45). */
void func_L39_00629098(u8 *hero) {
    if (*(s32 *)(hero + 0x13F4) != 0) {
        func_003C2880(*(s32 *)(hero + 0x13F4));
        *(s32 *)(hero + 0x13F4) = 0;
    }
    if (Dec16_00629098(hero + 0x313) != 0) {
        Set16_00629098(hero + 0x313, 0);
    }
    *(f32 *)(hero + 0x1E0) = 0.8f;
    *(f32 *)(hero + 0x1E4) = 0.7f;
    *(f32 *)(hero + 0x1F4) = 0.45f;
    *(f32 *)(hero + 0x1E8) = *(f32 *)(hero + 0x1E0);
    *(f32 *)(hero + 0x1EC) = *(f32 *)(hero + 0x1E4);
}
/* localdecomp:end func_L39_00629098 */

/* localdecomp:start func_L39_00629290 */
typedef union Buf_00629290 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[4];
} Buf_00629290;

typedef struct V3_00629290 {
    f32 x, y, z;
} V3_00629290;

extern struct Mp_00628428 *D_L39_00241640;
extern u8 D_L39_00483A00[];
extern void func_L39_0066C928(s32, s32 *, void *);
extern void func_L39_00662AA0(s32, void *, s32);

/* Reads a protected 16-bit value from the pool; the value is stored twice and copies that
   disagree are divided away. An unused handle reads as 0. */
static __inline__ s16 Dec16_00629290(u8 *handle) {
    Buf_00629290 buf;
    u32 key;
    u32 word;
    s32 slot;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *out;

    if (*handle == 0) {
        return 0;
    }
    slot = *handle;
    rotation = ((u32)handle - slot) & 7;
    column = slot + 1;
    out = buf.b;
    for (i = 0; i < 24; i += 3) {
        *out++ = D_L39_00483A00[((rotation + i) & 7) * 209 + column];
    }
    key = buf.w[0] ^ (u32)handle;
    word = buf.w[1] ^ key;
    buf.w[0] = key;
    buf.w[1] = (word >> 16) / (((word ^ (word >> 16)) << 16) + 1);
    return buf.h[2];
}

/* Copies three floats. */
static __inline__ void Copy_00629290(V3_00629290 *dst, V3_00629290 *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

/* Appends a 16-bit value to a network event's data. */
static __inline__ void Send16_00629290(s32 event, u16 value) {
    u16 data = value;
    func_L39_00662AA0(event, &data, 2);
}

/* Creates a class 0x1AFC network event with the hero's position, the vector at +0x250 and his
   owned and upgraded weapon masks, if either mask has anything to give; probably the weapon pack
   a dead player leaves. */
void func_L39_00629290(u8 *hero) {
    s32 event;
    u16 weapons;

    weapons = Dec16_00629290(hero + 0x1A40);
    if (((s8 *)D_L39_00241640)[0x19C] == 0) {
        weapons &= 0xFFFD;
    }
    weapons &= 0x33FF;
    if (weapons == 0 && Dec16_00629290(hero + 0x1A41) == 0) {
        return;
    }
    event = 0;
    func_L39_0066C928(0x1AFC, &event, hero);
    {
        V3_00629290 position;
        V3_00629290 second_vector;
        Copy_00629290(&position, (V3_00629290 *)(hero + 0xA0));
        Copy_00629290(&second_vector, (V3_00629290 *)(hero + 0x250));
        func_L39_00662AA0(event, &position, 12);
        func_L39_00662AA0(event, &second_vector, 12);
    }
    Send16_00629290(event, weapons);
    {
        s32 event_copy = event;
        Send16_00629290(event_copy, Dec16_00629290(hero + 0x1A41));
    }
}
/* localdecomp:end func_L39_00629290 */

/* localdecomp:start func_L39_00629550 */
typedef union Buf_00629550 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} Buf_00629550;

typedef struct Rec_00629550 {
    u8 b0;
    u8 b1;
    u8 pad2[0x10];
    u8 a12[0x10];
    u8 a22[0x10];
} Rec_00629550;

typedef struct Msg_00629550 {
    u8 pad0[2];
    s8 victim_player;
    s8 weapon;
} Msg_00629550;

extern u8 D_L39_00483A00[];
extern u8 D_L39_00483A01[];
extern u8 D_L39_0049C340[];
extern u8 D_L39_0049C341[];
extern u32 D_L39_0024B9C8;
extern u8 *D_L39_0024CE20[8] __attribute__((section(".sdata")));
extern void func_L39_00673B68(void *, s32);

/* Reads a protected 16-bit value from the pool; the value is stored twice and copies that
   disagree are divided away. An unused handle reads as 0. */
static __inline__ s16 Dec16C_00629550(u8 *handle) {
    Buf_00629550 buf;
    u32 key;
    u32 word;
    s32 slot;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *out;

    if (*handle == 0) {
        return 0;
    }
    slot = *handle;
    rotation = ((u32)handle - slot) & 7;
    column = slot + 1;
    out = buf.b;
    for (i = 0; i < 24; i += 3) {
        *out++ = D_L39_00483A00[((rotation + i) & 7) * 209 + column];
    }
    key = buf.w[0] ^ (u32)handle;
    word = buf.w[1] ^ key;
    buf.w[0] = key;
    buf.w[1] = (word >> 16) / (((word ^ (word >> 16)) << 16) + 1);
    return buf.h[2];
}

/* Reads a protected 16-bit value from the per-weapon kill-count pool. An unused handle reads as
   0. */
static __inline__ s16 Dec16D_00629550(u8 *handle) {
    Buf_00629550 buf;
    u32 key;
    u32 word;
    s32 slot;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *out;

    if (*handle == 0) {
        return 0;
    }
    slot = *handle;
    rotation = ((u32)handle - slot) & 7;
    column = slot + 1;
    out = buf.b;
    for (i = 0; i < 24; i += 3) {
        *out++ = D_L39_0049C340[column + ((rotation + i) & 7) * 129];
    }
    key = buf.w[0] ^ (u32)handle;
    word = buf.w[1] ^ key;
    buf.w[0] = key;
    buf.w[1] = (word >> 16) / (((word ^ (word >> 16)) << 16) + 1);
    return buf.h[2];
}

/* Tests whether a protected 16-bit value of the kill-count pool equals v. */
static __inline__ s32 DecEq16D_00629550(u8 *handle, s32 value) {
    u8 *handle_copy = handle;
    return Dec16D_00629550(handle_copy) == value;
}

/* Gives a protected value's handle a new slot before a write: an unused handle (0) takes the
   next number from byte 0 of the pool, otherwise it swaps with the pool's spare slot. */
static __inline__ void PrepD_00629550(u8 *handle) {
    s32 old_slot;
    if (*handle == 0) {
        *handle = ++D_L39_0049C340[0];
    } else {
        old_slot = *handle;
        *handle = D_L39_0049C341[0];
        D_L39_0049C341[0] = old_slot;
    }
}

/* Writes a protected 16-bit value in the kill-count pool. */
static __inline__ void Set16D_00629550(u8 *handle, s16 value) {
    u8 *hash_handle = handle;
    Buf_00629550 buf;
    u32 key;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *in;

    PrepD_00629550(handle);
    key = ((u32 *)D_L39_0049C340)[((u32)hash_handle * D_L39_0024B9C8) % 258];
    rotation = ((u32)handle - *handle) & 7;
    buf.h[2] = value;
    buf.w[0] = (u32)handle ^ key;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
    column = *handle + 1;
    in = buf.b;
    for (i = 0; i < 24; i += 3) {
        D_L39_0049C340[column + ((rotation + i) & 7) * 129] = *in++;
    }
}

/* Counts a kill toward upgrading the weapon named in the message: skips weapons already upgraded
   and victims on the hero's own team, and upgrades the weapon at the third kill. */
void func_L39_00629550(u8 *hero, Msg_00629550 *message) {
    s32 weapon = message->weapon;
    s32 enemy_kill;
    s32 weapon_again;
    u8 *count_handle;
    s32 kills;
    u8 *count_handle_2;

    if (weapon == -1 || weapon == 10) {
        return;
    }
    if ((Dec16C_00629550(hero + 0x1A41) >> weapon) & 1) {
        return;
    }
    enemy_kill = 1;
    if (message->victim_player >= 0 && *(s32 *)(D_L39_0024CE20[message->victim_player] + 0x2548) == *(s32 *)(hero + 0x2548)) {
        enemy_kill = 0;
    }
    if (!enemy_kill) {
        return;
    }
    weapon_again = message->weapon;
    if ((Dec16C_00629550(hero + 0x1A41) >> weapon_again) & 1) {
        return;
    }
    count_handle = (u8 *)(message->weapon + (s32)hero);
    count_handle += 0x1A62;
    kills = Dec16D_00629550(count_handle);
    Set16D_00629550(count_handle, kills + 1);
    count_handle_2 = (u8 *)(message->weapon + (s32)hero);
    count_handle_2 += 0x1A62;
    if (DecEq16D_00629550(count_handle_2, 3)) {
        func_L39_00673B68(hero + 0x1A40, message->weapon);
    }
}
/* localdecomp:end func_L39_00629550 */

/* localdecomp:start func_L39_00629958 */
typedef union Buf_00629958 {
    u8 b[8];
    u32 w[2];
    f32 f[2];
} Buf_00629958;

extern u8 D_L39_004997E0[];

extern f32 func_0038CEA8(void *);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_L01_004482A0(f32 *, f32 *, f32, f32, f32, f32);

/* Reads a protected 32-bit value: gathers its bytes from the pool column the handle selects and
   unmasks them with the handle's address. An unused handle reads as 0. */
static inline s32 Dec_00629958(u8 *handle) {
    Buf_00629958 buf;
    u32 key;
    s32 word;
    s32 slot;
    s32 rotation;
    s32 column;
    s32 i;
    u8 *out;

    if (*handle == 0) {
        return 0;
    }
    slot = *handle;
    rotation = ((u32)handle - slot) & 7;
    column = slot + 1;
    out = buf.b;
    for (i = 0; i < 40; i += 5) {
        *out++ = D_L39_004997E0[column + ((rotation + i) & 7) * 255];
    }
    key = buf.w[0] ^ (u32)handle;
    word = buf.w[1] ^ key;
    buf.w[0] = key;
    buf.w[1] = word;
    return word;
}

/* Tests whether a protected 32-bit value equals v. */
static inline s32 DecEq_00629958(u8 *handle, s32 value) {
    return Dec_00629958(handle) == value;
}

/* When a slow, grounded hero stands close to the point he is touching, pushes him away from it
   horizontally with a spring for a few ticks (the timer at +0x336); probably to get him off a
   ledge edge. */
void func_L39_00629958(u8 *hero) {
    f32 distance;
    f32 min_distance;
    f32 away_angle;
    f32 overlap;

    if (hero[0x216] != 0 && *(f32 *)(hero + 0x2AC) > 0.0f && *(f32 *)(hero + 0x1A0) < 0.060000002f &&
        func_0038CEA8(hero + 0x120) < 0.060000002f && *(f32 *)(hero + 0x2468) < 0.2f) {
        if (DecEq_00629958(hero + 0x19E6, 0) || DecEq_00629958(hero + 0x19E6, 2) || DecEq_00629958(hero + 0x19E6, 4) ||
            DecEq_00629958(hero + 0x19E6, 0xA) || DecEq_00629958(hero + 0x19E6, 1)) {
            *(s16 *)(hero + 0x336) = 4;
        }
    }
    if (*(s16 *)(hero + 0x336) != 0) {
        distance = func_0038CF38(hero + 0xA0, hero + 0x1D0);
        min_distance = *(f32 *)(hero + 0x1F4) * 0.9f;
        if (distance < min_distance) {
            away_angle = func_0038D160(*(f32 *)(hero + 0xA0) - *(f32 *)(hero + 0x1D0),
                                *(f32 *)(hero + 0xA4) - *(f32 *)(hero + 0x1D4));
            if (distance < *(f32 *)(hero + 0x1F4) * 0.05f) {
                away_angle = *(f32 *)(hero + 0xB8);
            }
            overlap = distance - min_distance;
            func_L01_004482A0(&overlap, (f32 *)(hero + 0x204), 0.0f, 0.0432f, 0.43200004f, 0.056f);
            *(f32 *)(hero + 0x130) = func_0038D098(away_angle) * *(f32 *)(hero + 0x204);
            *(f32 *)(hero + 0x134) = func_0038D0B0(away_angle) * *(f32 *)(hero + 0x204);
            *(f32 *)(hero + 0x138) = 0.0f;
        }
    } else {
        *(s32 *)(hero + 0x204) = 0;
    }
}
/* localdecomp:end func_L39_00629958 */
