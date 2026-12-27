#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_hero.h"
#include "structs/globals_weapons.h"
#include "structs/hero_types.h"
#include "structs/mp_match.h"

typedef void (*Fn_6600D8)(void *, void *);

/* declared by functions of L39_00665C18.c, which this file was cut from */
extern u8 hero_value_decode_table[];

/* localdecomp:start func_L39_00666518 */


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



typedef struct Sub_00666518 {
    u8 pad0[0x46];
    u8 unk_46;
} Sub_00666518;

typedef struct HeroMobyVars {
    void *health2;
    u8 pad4[0x30 - 4];
    f32 health;
    s16 unk_34;
    u8 pad36[2];
    u8 team;
    u8 pad39[0x3E - 0x39];
    u8 unk_3E;
    u8 pad3F;
    f32 unk_40;
    u8 pad44[0x70 - 0x44];
    struct MpHeroRecord *ratchet;
} HeroMobyVars;


typedef struct HeroRemoteVtable {
    u8 pad0[0x24];
    void (*fn24)(struct MpHeroRecord *, struct Moby *, struct MpRemoteHeroRecordsUnk2558Unk04 *, V_00666518 *, s32);
} HeroRemoteVtable;


typedef struct MpHeroRecord {
    s32 collector_uid;
    u8 pad4[0x10];
    HeroRemoteVtable *vt;
    u8 pad18[0x8];
    HeroSpawnRemoteView matrix_x;
    u8 pad30[0x70];
    HeroSpawnRemoteView position;
    HeroSpawnRemoteView rotation;
    u8 padC0[0x20];
    f32 body_center[4];
    u8 padF0[0xF0];
    f32 capsule_top;
    f32 capsule_bottom;
    u8 pad1E8[0xC];
    f32 radius;
    u8 pad1F8[0x22C];
    u8 *unk_424;
    u8 pad428[0xD78];
    u8 unk_11A0[0x40];
    f32 look_cam_yaw;
    u8 pad11E4[0x1C];
    f32 look_cam_pitch;
    u8 pad1204[0x8C];
    HeroSpawnRemoteView look_cam_facing;
    u8 pad12A0[0x2C];
    s32 unk_12CC;
    u8 pad12D0[0x8];
    s32 unk_12D8;
    u8 pad12DC[0x708];
    u8 state;
    u8 pad19E5[0x5B];
    u8 unk_1A40[0x13];
    u8 unk_1A53;
    u8 pad1A54[0x8F4];
    s32 pos_history_next;
    s32 pos_history_count;
    u8 pad2350[0x60];
    HeroSpawnRemoteView look_angles;
    u8 unk_23C0[0x30];
    u8 pad23F0[0x86];
    u8 unk_2476;
    u8 pad2477[0xA3];
    u8 mp_hero_size_index;
    u8 pad251B[0x5];
    MpHeroSize *unk_2520;
    struct Moby *body_moby;
    u8 pad2528[0x8];
    u8 *own_camera;
    u8 pad2534[0x10];
    s32 player_index;
    s32 team;
    u8 pad254C[0x8];
    u8 unk_2554;
    u8 pad2555[0x3];
    struct MpRemoteHeroRecordsUnk2558 *net_data;
    u8 pad255C[0x3];
    u8 unk_255F;
    u8 pad2560[0x2824];
    s32 unk_4D84;
    u8 pad4D88[0x38];
} MpHeroRecord;

extern MpHeroRecord mp_remote_hero_records[];
extern u8 hero_remote_mp_vtable[];
extern s32 mp_player_moby_classes[];
extern struct MpMatchSettings *mp_match_settings_ptr;
extern MpHeroSize mp_hero_size_table[];
extern u8 hero_value_spare_handle[];
extern u8 hero_weapon_bits_decode_table[];
extern u8 hero_weapon_bits_spare_handle[];
extern u32 mp_menu_frame_count;
extern struct MpWeaponTable mp_weapon_table[];
extern s32 net_camera_invert_y[][8];
extern s32 net_camera_invert_x[][8];
extern s32 net_camera_speeds[][8];
extern u8 *mp_player_objects[] __attribute__((section(".sdata")));
extern u8 mp_hero_net_smooth_params[] __attribute__((section(".sdata")));

extern void mp_class_interfaces_copy(void);
extern void *hero_construct_base_mp(u8 *p);
extern void copy_memory_aligned(void *, void *, s32);
extern struct Moby *moby_spawn(s32, s32);
extern void moby_follow_parent(void *, s32);
extern void *mp_strcpy(void *, void *);
extern void *hero_marker_spawn_mp(u8 *);
extern void moby_update_bounds(void *);
extern void autoaim_table_add(void *, s32);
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
static __inline__ struct Moby *moby_00666518(MpHeroRecord *ratchet) { return ratchet->body_moby; }

/* Copies a quadword from s to d. */
static __inline__ void Copy_00666518(HeroSpawnRemoteView *dest, HeroSpawnRemoteView *source) {
    dest->q = source->q;
}

/* Spawns the hero of a remote player from his shared player data: builds the record and its
   moby, places it at the received position and rotation, and sets up health, weapon settings,
   model and camera. */
void hero_spawn_remote_mp(struct MpRemoteHeroRecordsUnk2558 *net_data) {
    V_00666518 rotation;
    s32 player;
    MpHeroRecord *ratchet;
    struct Moby *moby;
    s32 i;
    f32 f;
    u8 team;
    f32 health;

    mp_class_interfaces_copy();
    player = net_data->unk_04->player;
    ratchet = Ctor_00666518(&mp_remote_hero_records[player]);
    moby = moby_spawn(mp_player_moby_classes[mp_match_settings_ptr->skins[player]], 0x80);
    moby_follow_parent(moby, 0);
    moby->armor_tint = (moby->armor_tint | 0x80) & 0x8F | mp_match_settings_ptr->teams[player] * 16;
    rotation.x = net_data->unk_04->unk_10;
    rotation.y = net_data->unk_04->unk_14;
    rotation.z = net_data->unk_04->unk_18;
    rotation.w = 0;
    ratchet->vt->fn24(ratchet, moby, net_data->unk_04, &rotation, player);
    team = net_data->unk_04->team;
    ratchet->unk_255F = 0xFF;
    ratchet->mp_hero_size_index = team;
    ratchet->unk_2520 = &mp_hero_size_table[ratchet->mp_hero_size_index];
    ratchet->collector_uid = net_data->unk_04->collector_uid;
    ratchet->team = net_data->unk_04->team2;
    SetF_00666518(&ratchet->unk_2476, net_data->unk_04->unk_44);
    SetF_00666518(&ratchet->unk_2554, net_data->unk_04->unk_44);
    for (i = 0; i < 3; i++) {
        net_camera_invert_y[i][player] = net_data->unk_04->unk_58[i];
        net_camera_invert_x[i][player] = net_data->unk_04->unk_64[i];
        net_camera_speeds[i][player] = net_data->unk_04->unk_70[i];
    }
    mp_strcpy(net_data->unk_1B0, mp_match_settings_ptr->names[player]);
    hero_marker_spawn_mp((u8 *)ratchet);
    ratchet->unk_4D84 = 0;
    if (moby_00666518(ratchet) != 0) {
        ((struct HeroMobyVars *)moby_00666518(ratchet)->pvar)->health2 = &((struct HeroMobyVars *)moby_00666518(ratchet)->pvar)->health;
        health = DecF_00666518(&ratchet->unk_2476);
        ((struct HeroMobyVars *)moby_00666518(ratchet)->pvar)->health = health;
        ((struct HeroMobyVars *)moby_00666518(ratchet)->pvar)->unk_34 = 0xF;
        ((struct HeroMobyVars *)moby_00666518(ratchet)->pvar)->unk_40 = 0.65f;
        ((struct HeroMobyVars *)moby_00666518(ratchet)->pvar)->team = ratchet->team;
        ((struct HeroMobyVars *)moby_00666518(ratchet)->pvar)->unk_3E = 1;
        ((struct HeroMobyVars *)moby_00666518(ratchet)->pvar)->ratchet = ratchet;
        moby_00666518(ratchet)->mode_flags |= 0x1020;
        moby_00666518(ratchet)->mode_flags |= 0x46;
        moby_00666518(ratchet)->armor_tint |= 2;
        ((struct Sub_00666518 *)moby_00666518(ratchet)->pclass)->unk_46 = 5;
        moby_00666518(ratchet)->lod_dist = 0;
        Copy_00666518(&moby_00666518(ratchet)->position, &ratchet->position);
        Copy_00666518(&moby_00666518(ratchet)->rotation, &ratchet->rotation);
        moby_update_bounds(moby_00666518(ratchet));
    }
    ratchet->pos_history_count = 0;
    ratchet->pos_history_next = 0;
    ratchet->radius = mp_hero_size_table[ratchet->mp_hero_size_index].radius;
    ratchet->capsule_top = mp_hero_size_table[ratchet->mp_hero_size_index].capsule_top;
    ratchet->capsule_bottom = mp_hero_size_table[ratchet->mp_hero_size_index].capsule_bottom;
    autoaim_table_add(moby_00666518(ratchet), ratchet->player_index);
    if (ratchet->team == 0) {
        moby_00666518(ratchet)->pending_flags |= 0x10;
        moby_00666518(ratchet)->pending_flags &= ~8;
    } else if (ratchet->team == 1) {
        moby_00666518(ratchet)->pending_flags |= 8;
        moby_00666518(ratchet)->pending_flags &= ~0x10;
    }
    mp_player_objects[player] = (u8 *)ratchet;
    ratchet->net_data = net_data;
    {
        V_00666518 position;
        s32 t;
        t = net_data->unk_04->unk_1C;
        position.x = net_data->unk_04->unk_00;
        position.y = net_data->unk_04->unk_04;
        position.z = net_data->unk_04->unk_08;
        net_data->unk_100 = mp_hero_net_smooth_params + ratchet->mp_hero_size_index * 0x28;
        net_smooth_reset(net_data->track, &position, t);
    }
    Copy_00666518((HeroSpawnRemoteView *)(ratchet->own_camera + 0x10), &ratchet->rotation);
    Copy_00666518(&ratchet->look_angles, &ratchet->rotation);
    mat3_from_euler_vu0(ratchet->own_camera + 0x380, &ratchet->rotation);
    matrix_from_angles(&ratchet->matrix_x, &ratchet->rotation);
    mat3_from_euler_vu0(moby_00666518(ratchet)->matrix, &ratchet->rotation);
    ratchet->look_cam_pitch = 0.0f;
    ratchet->look_cam_yaw = ratchet->rotation.f[2];
    Copy_00666518(&ratchet->look_cam_facing, &ratchet->matrix_x);
    f = ratchet->look_cam_pitch;
    hero_point_local_mp((u8 *)ratchet, ratchet->body_center, 1, f, f, 0.7f);
    copy_memory_aligned(ratchet->unk_23C0, ratchet->own_camera + 0x380, 0x30);
    fps_cam_init(ratchet->unk_11A0, &ratchet->position, ratchet->rotation.f[2], ratchet->unk_424, f);
    ratchet->unk_12CC = 0;
    ratchet->unk_12D8 = ratchet->player_index;
    dir_from_angles(&ratchet->look_cam_facing, 1.0f, ratchet->look_cam_yaw, -ratchet->look_cam_pitch);
    mp_weapon_request_if_owned(ratchet->unk_1A40, 1);
    Set16C_00666518(&ratchet->unk_1A53, mp_weapon_table[1].enabled);
    Set_00666518(&ratchet->state, 0);
    moby_anim_blend(moby_00666518(ratchet), 0, 0, -1);
}
/* localdecomp:end func_L39_00666518 */
