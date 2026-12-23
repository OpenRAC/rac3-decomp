#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"

typedef struct GuberEvent { u32 w0; s32 w4; s32 w8; u8 p0[0x49]; u8 b55; u8 p1x; struct GuberEvent *next; } GuberEvent;
typedef struct N_65FE10 { u8 pad[0x58]; struct N_65FE10 *next; } N_65FE10;
typedef void (*Fn_6600D8)(void *, void *);
typedef struct {
    u32 pad0 : 4;
    u32 cap : 6;
    u32 pad1 : 22;
} GuberEventHeader;

/* declared by functions of L39_00665C18.c, which this file was cut from */
extern u8 hero_value_decode_table[];

/* localdecomp:start func_L39_00666518 */
typedef int q_00666518 __attribute__((mode(TI)));

typedef union V4_00666518 {
    q_00666518 q;
    f32 f[4];
} V4_00666518;

typedef union Buf_00666518 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[2];
} Buf_00666518;

typedef struct V_00666518 {
    f32 x, y, z;
    s32 w;
} V_00666518;

typedef struct RemotePlayerInfo {
    f32 f0, f4, f8;
    u8 padC[0x10 - 0xC];
    f32 f10, f14, f18;
    s32 w1C;
    u8 pad20[0x38 - 0x20];
    s32 w38;
    u8 b3C;
    u8 pad3D[3];
    s32 w40;
    f32 f44;
    u8 pad48[0x54 - 0x48];
    s32 w54;
    s32 w58[3];
    s32 w64[3];
    s32 w70[3];
} RemotePlayerInfo;

typedef struct RemotePlayerNetData {
    u8 pad0[4];
    RemotePlayerInfo *p4;
    u8 pad8[0x10 - 8];
    u8 a10[0x100 - 0x10];
    void *p100;
    u8 pad104[0x1B0 - 0x104];
    u8 a1B0[1];
} RemotePlayerNetData;

typedef struct MpPlayerSlots {
    u8 a0[8][0x10];
    u8 pad80[0xC0 - 0x80];
    s16 hC0[8];
    s16 hD0[8];
} MpPlayerSlots;

typedef struct Mdl_00666518 {
    u8 pad0[0x7E];
    u8 b7E;
} Mdl_00666518;

typedef struct Sub_00666518 {
    u8 pad0[0x46];
    u8 b46;
} Sub_00666518;

typedef struct HeroMobyVars {
    void *p0;
    u8 pad4[0x30 - 4];
    f32 f30;
    s16 h34;
    u8 pad36[2];
    u8 b38;
    u8 pad39[0x3E - 0x39];
    u8 b3E;
    u8 pad3F;
    f32 f40;
    u8 pad44[0x70 - 0x44];
    struct MpHeroRecord *p70;
} HeroMobyVars;

typedef struct HeroSpawnMoby {
    u8 pad0[0x10];
    V4_00666518 q10;
    u8 pad20[0x24 - 0x20];
    Sub_00666518 *p24;
    u8 pad28[0x34 - 0x28];
    u16 h34;
    u8 pad36[0x62 - 0x36];
    u8 b62;
    u8 pad63[0x68 - 0x63];
    HeroMobyVars *p68;
    u8 pad6C[0x7E - 0x6C];
    u8 b7E;
    u8 pad7F[0xBE - 0x7F];
    u8 bBE;
    u8 padBF[0xC0 - 0xBF];
    u8 aC0[0xF0 - 0xC0];
    V4_00666518 qF0;
} HeroSpawnMoby;

typedef struct MpHeroSize {
    u8 pad0[0x10];
    f32 f10, f14, f18;
    u8 pad1C[0x70 - 0x1C];
} MpHeroSize;

typedef struct MpWeaponRow {
    u8 pad0[0x1E];
    s16 h1E;
    u8 pad20[0x80 - 0x20];
} MpWeaponRow;

typedef struct HeroRemoteVtable {
    u8 pad0[0x24];
    void (*fn24)(struct MpHeroRecord *, Mdl_00666518 *, RemotePlayerInfo *, V_00666518 *, s32);
} HeroRemoteVtable;


typedef struct MpHeroRecord {
    s32 w0;
    u8 pad4[0x10];
    HeroRemoteVtable *vt;
    u8 pad18[0x8];
    V4_00666518 v20;
    u8 pad30[0x70];
    V4_00666518 vA0;
    V4_00666518 vB0;
    u8 padC0[0x20];
    f32 aE0[4];
    u8 padF0[0xF0];
    f32 f1E0;
    f32 f1E4;
    u8 pad1E8[0xC];
    f32 f1F4;
    u8 pad1F8[0x22C];
    u8 *p424;
    u8 pad428[0xD78];
    u8 a11A0[0x40];
    f32 f11E0;
    u8 pad11E4[0x1C];
    f32 f1200;
    u8 pad1204[0x8C];
    V4_00666518 v1290;
    u8 pad12A0[0x2C];
    s32 w12CC;
    u8 pad12D0[0x8];
    s32 w12D8;
    u8 pad12DC[0x708];
    u8 h19E4;
    u8 pad19E5[0x5B];
    u8 a1A40[0x13];
    u8 h1A53;
    u8 pad1A54[0x8F4];
    s32 w2348;
    s32 w234C;
    u8 pad2350[0x60];
    V4_00666518 v23B0;
    u8 a23C0[0x30];
    u8 pad23F0[0x86];
    u8 h2476;
    u8 pad2477[0xA3];
    u8 b251A;
    u8 pad251B[0x5];
    MpHeroSize *p2520;
    HeroSpawnMoby *p2524;
    u8 pad2528[0x8];
    u8 *p2530;
    u8 pad2534[0x10];
    s32 w2544;
    s32 w2548;
    u8 pad254C[0x8];
    u8 h2554;
    u8 pad2555[0x3];
    struct RemotePlayerNetData *p2558;
    u8 pad255C[0x3];
    u8 b255F;
    u8 pad2560[0x2824];
    s32 w4D84;
    u8 pad4D88[0x38];
} MpHeroRecord;

extern MpHeroRecord mp_remote_hero_records[];
extern u8 hero_remote_mp_vtable[];
extern s32 mp_player_moby_classes[];
extern MpPlayerSlots *mp_match_settings_ptr;
extern MpHeroSize mp_hero_size_table[];
extern u8 hero_value_decode_table[];
extern u8 hero_value_spare_handle[];
extern u8 hero_weapon_bits_decode_table[];
extern u8 hero_weapon_bits_spare_handle[];
extern u32 mp_menu_frame_count;
extern MpWeaponRow mp_weapon_table[];
extern s32 net_camera_invert_y[][8];
extern s32 net_camera_invert_x[][8];
extern s32 net_camera_speeds[][8];
extern u8 *mp_player_objects[] __attribute__((section(".sdata")));
extern u8 mp_hero_net_smooth_params[] __attribute__((section(".sdata")));

extern void mp_class_interfaces_copy(void);
extern void *hero_construct_base_mp(u8 *p);
extern void copy_memory_aligned(void *, void *, s32);
extern Mdl_00666518 *moby_spawn(s32, s32);
extern void moby_follow_parent(void *, s32);
extern void *mp_strcpy(void *, void *);
extern void *hero_marker_spawn_mp(u8 *);
extern void moby_update_bounds(void *);
extern void func_L39_0061C1E0(void *, s32);
extern void net_smooth_reset(void *, void *, s32);
extern void mat3_from_euler_vu0(void *, void *);
extern void matrix_from_angles(void *, void *);
extern void hero_point_local_mp(u8 *, f32 *, s32, f32, f32, f32);
extern void fps_cam_init(void *, void *, f32, u8 *, f32);
extern void dir_from_angles(void *, f32, f32, f32);
extern s32 mp_weapon_request_if_owned(void *, s32);
extern void moby_anim_blend(void *, s32, s32, s32);

/* Picks the table slot for a new write of the scrambled value at scrambled: a first write takes
   the next slot number, a later one trades its slot for the spare one, so the bytes move on
   every write. */
static __inline__ void Prep_00666518(u8 *scrambled) {
    s32 old_index;
    if (*scrambled == 0) {
        *scrambled = ++hero_value_decode_table[0];
    } else {
        old_index = *scrambled;
        *scrambled = hero_value_spare_handle[0];
        hero_value_spare_handle[0] = old_index;
    }
}

/* Stores value as a scrambled float at scrambled: moves it to another table slot, masks it with
   a key picked by the address and scatters the eight bytes through the table. */
static __inline__ void SetF_00666518(u8 *scrambled, f32 value) {
    u8 *address = scrambled;
    Buf_00666518 work;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *in_byte;

    Prep_00666518(scrambled);
    key = ((u32 *)hero_value_decode_table)[((u32)address * mp_menu_frame_count) % 510];
    k = ((u32)scrambled - *scrambled) & 7;
    work.w[0] = (u32)scrambled ^ key;
    work.f[1] = value;
    work.w[1] ^= key;
    m = *scrambled + 1;
    in_byte = work.b;
    for (i = 0; i < 40; i += 5) {
        hero_value_decode_table[m + ((k + i) & 7) * 255] = *in_byte++;
    }
}

/* Stores value as a scrambled 32-bit value at scrambled: moves it to another table slot, masks
   it with a key picked by the address and scatters the eight bytes through the table. */
static __inline__ void Set_00666518(u8 *scrambled, u32 value) {
    u8 *address = scrambled;
    Buf_00666518 work;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *in_byte;

    Prep_00666518(scrambled);
    key = ((u32 *)hero_value_decode_table)[((u32)address * mp_menu_frame_count) % 510];
    k = ((u32)scrambled - *scrambled) & 7;
    work.w[1] = value ^ key;
    work.w[0] = (u32)scrambled ^ key;
    m = *scrambled + 1;
    in_byte = work.b;
    for (i = 0; i < 40; i += 5) {
        hero_value_decode_table[m + ((k + i) & 7) * 255] = *in_byte++;
    }
}

/* Decodes the scrambled float kept at scrambled. Returns 0 when its slot byte is 0. */
static __inline__ f32 DecF_00666518(u8 *scrambled) {
    Buf_00666518 work;
    u32 a;
    s32 index;
    s32 k;
    s32 m;
    s32 i;
    u8 *out_byte;

    if (*scrambled == 0) {
        return 0.0f;
    }
    index = *scrambled;
    k = ((u32)scrambled - index) & 7;
    m = index + 1;
    out_byte = work.b;
    for (i = 0; i < 40; i += 5) {
        *out_byte++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    a = work.w[0] ^ (u32)scrambled;
    work.w[0] = a;
    work.w[1] ^= a;
    return work.f[1];
}

/* Picks the table slot for a new write of the scrambled value at scrambled: a first write takes
   the next slot number, a later one trades its slot for the spare one, so the bytes move on
   every write. */
static __inline__ void PrepC_00666518(u8 *scrambled) {
    s32 old_index;
    if (*scrambled == 0) {
        *scrambled = ++hero_weapon_bits_decode_table[0];
    } else {
        old_index = *scrambled;
        *scrambled = hero_weapon_bits_spare_handle[0];
        hero_weapon_bits_spare_handle[0] = old_index;
    }
}

/* Stores value as a scrambled 16-bit value at scrambled: moves it to another table slot, masks
   it with a key picked by the address and scatters the eight bytes through the table. */
static __inline__ void Set16C_00666518(u8 *scrambled, s16 value) {
    u8 *address = scrambled;
    Buf_00666518 work;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *in_byte;

    PrepC_00666518(scrambled);
    key = ((u32 *)hero_weapon_bits_decode_table)[((u32)address * mp_menu_frame_count) % 418];
    k = ((u32)scrambled - *scrambled) & 7;
    work.h[2] = value;
    work.w[0] = (u32)scrambled ^ key;
    work.w[1] = ((work.w[1] & 0xFFFF) | (work.w[1] << 16)) ^ key;
    m = *scrambled + 1;
    in_byte = work.b;
    for (i = 0; i < 24; i += 3) {
        hero_weapon_bits_decode_table[((k + i) & 7) * 209 + m] = *in_byte++;
    }
}

/* Runs the base hero constructor and installs the remote hero method table. Returns the record. */
static __inline__ MpHeroRecord *Ctor_00666518(MpHeroRecord *ratchet) {
    hero_construct_base_mp((u8 *)ratchet);
    ratchet->vt = (HeroRemoteVtable *)hero_remote_mp_vtable;
    return ratchet;
}

/* Returns the hero's moby. */
static __inline__ HeroSpawnMoby *moby_00666518(MpHeroRecord *ratchet) { return ratchet->p2524; }

/* Copies a quadword from s to d. */
static __inline__ void Copy_00666518(V4_00666518 *dest, V4_00666518 *source) {
    dest->q = source->q;
}

/* Spawns the hero of a remote player from his shared player data: builds the record and its
   moby, places it at the received position and rotation, and sets up health, weapon settings,
   model and camera. */
void hero_spawn_remote_mp(RemotePlayerNetData *net_data) {
    V_00666518 rotation;
    s32 player;
    MpHeroRecord *ratchet;
    Mdl_00666518 *moby;
    s32 i;
    f32 f;
    u8 team;
    f32 health;

    mp_class_interfaces_copy();
    player = net_data->p4->w54;
    ratchet = Ctor_00666518(&mp_remote_hero_records[player]);
    moby = moby_spawn(mp_player_moby_classes[mp_match_settings_ptr->hC0[player]], 0x80);
    moby_follow_parent(moby, 0);
    moby->b7E = (moby->b7E | 0x80) & 0x8F | mp_match_settings_ptr->hD0[player] * 16;
    rotation.x = net_data->p4->f10;
    rotation.y = net_data->p4->f14;
    rotation.z = net_data->p4->f18;
    rotation.w = 0;
    ratchet->vt->fn24(ratchet, moby, net_data->p4, &rotation, player);
    team = net_data->p4->b3C;
    ratchet->b255F = 0xFF;
    ratchet->b251A = team;
    ratchet->p2520 = &mp_hero_size_table[ratchet->b251A];
    ratchet->w0 = net_data->p4->w38;
    ratchet->w2548 = net_data->p4->w40;
    SetF_00666518(&ratchet->h2476, net_data->p4->f44);
    SetF_00666518(&ratchet->h2554, net_data->p4->f44);
    for (i = 0; i < 3; i++) {
        net_camera_invert_y[i][player] = net_data->p4->w58[i];
        net_camera_invert_x[i][player] = net_data->p4->w64[i];
        net_camera_speeds[i][player] = net_data->p4->w70[i];
    }
    mp_strcpy(net_data->a1B0, mp_match_settings_ptr->a0[player]);
    hero_marker_spawn_mp((u8 *)ratchet);
    ratchet->w4D84 = 0;
    if (moby_00666518(ratchet) != 0) {
        moby_00666518(ratchet)->p68->p0 = &moby_00666518(ratchet)->p68->f30;
        health = DecF_00666518(&ratchet->h2476);
        moby_00666518(ratchet)->p68->f30 = health;
        moby_00666518(ratchet)->p68->h34 = 0xF;
        moby_00666518(ratchet)->p68->f40 = 0.65f;
        moby_00666518(ratchet)->p68->b38 = ratchet->w2548;
        moby_00666518(ratchet)->p68->b3E = 1;
        moby_00666518(ratchet)->p68->p70 = ratchet;
        moby_00666518(ratchet)->h34 |= 0x1020;
        moby_00666518(ratchet)->h34 |= 0x46;
        moby_00666518(ratchet)->b7E |= 2;
        moby_00666518(ratchet)->p24->b46 = 5;
        moby_00666518(ratchet)->b62 = 0;
        Copy_00666518(&moby_00666518(ratchet)->q10, &ratchet->vA0);
        Copy_00666518(&moby_00666518(ratchet)->qF0, &ratchet->vB0);
        moby_update_bounds(moby_00666518(ratchet));
    }
    ratchet->w234C = 0;
    ratchet->w2348 = 0;
    ratchet->f1F4 = mp_hero_size_table[ratchet->b251A].f10;
    ratchet->f1E0 = mp_hero_size_table[ratchet->b251A].f14;
    ratchet->f1E4 = mp_hero_size_table[ratchet->b251A].f18;
    func_L39_0061C1E0(moby_00666518(ratchet), ratchet->w2544);
    if (ratchet->w2548 == 0) {
        moby_00666518(ratchet)->bBE |= 0x10;
        moby_00666518(ratchet)->bBE &= ~8;
    } else if (ratchet->w2548 == 1) {
        moby_00666518(ratchet)->bBE |= 8;
        moby_00666518(ratchet)->bBE &= ~0x10;
    }
    mp_player_objects[player] = (u8 *)ratchet;
    ratchet->p2558 = net_data;
    {
        V_00666518 position;
        s32 t;
        t = net_data->p4->w1C;
        position.x = net_data->p4->f0;
        position.y = net_data->p4->f4;
        position.z = net_data->p4->f8;
        net_data->p100 = mp_hero_net_smooth_params + ratchet->b251A * 0x28;
        net_smooth_reset(net_data->a10, &position, t);
    }
    Copy_00666518((V4_00666518 *)(ratchet->p2530 + 0x10), &ratchet->vB0);
    Copy_00666518(&ratchet->v23B0, &ratchet->vB0);
    mat3_from_euler_vu0(ratchet->p2530 + 0x380, &ratchet->vB0);
    matrix_from_angles(&ratchet->v20, &ratchet->vB0);
    mat3_from_euler_vu0(moby_00666518(ratchet)->aC0, &ratchet->vB0);
    ratchet->f1200 = 0.0f;
    ratchet->f11E0 = ratchet->vB0.f[2];
    Copy_00666518(&ratchet->v1290, &ratchet->v20);
    f = ratchet->f1200;
    hero_point_local_mp((u8 *)ratchet, ratchet->aE0, 1, f, f, 0.7f);
    copy_memory_aligned(ratchet->a23C0, ratchet->p2530 + 0x380, 0x30);
    fps_cam_init(ratchet->a11A0, &ratchet->vA0, ratchet->vB0.f[2], ratchet->p424, f);
    ratchet->w12CC = 0;
    ratchet->w12D8 = ratchet->w2544;
    dir_from_angles(&ratchet->v1290, 1.0f, ratchet->f11E0, -ratchet->f1200);
    mp_weapon_request_if_owned(ratchet->a1A40, 1);
    Set16C_00666518(&ratchet->h1A53, mp_weapon_table[1].h1E);
    Set_00666518(&ratchet->h19E4, 0);
    moby_anim_blend(moby_00666518(ratchet), 0, 0, -1);
}
/* localdecomp:end func_L39_00666518 */
