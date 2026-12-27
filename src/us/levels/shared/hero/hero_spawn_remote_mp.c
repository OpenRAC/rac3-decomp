#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/globals_hero.h"
#include "structs/globals_weapons.h"
#include "structs/hero_types.h"
#include "structs/mp_match.h"

extern u8 hero_value_decode_table_us[];

/* localdecomp:start func_L39_00663C40 */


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


typedef struct Mdl_00666518 {
    u8 pad0[0x7E];
    u8 unk_7E;
} Mdl_00666518;

typedef struct Sub_00666518 {
    u8 pad0[0x46];
    u8 unk_46;
} Sub_00666518;

typedef struct HeroMobyVars {
    void *unk_00;
    u8 pad4[0x30 - 4];
    f32 unk_30;
    s16 unk_34;
    u8 pad36[2];
    u8 team;
    u8 pad39[0x3E - 0x39];
    u8 unk_3E;
    u8 pad3F;
    f32 unk_40;
    u8 pad44[0x70 - 0x44];
    struct MpHeroRecord *unk_70;
} HeroMobyVars;


typedef struct HeroRemoteVtable {
    u8 pad0[0x24];
    void (*fn24)(struct MpHeroRecord *, Mdl_00666518 *, struct MpRemoteHeroRecordsUnk2558Unk04 *, V_00666518 *, s32);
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

extern MpHeroRecord mp_remote_hero_records_us[];
extern u8 hero_remote_mp_vtable_us[];
extern s32 mp_player_moby_classes_us[];
extern struct MpMatchSettings *mp_match_settings_ptr_us;
extern MpHeroSize mp_hero_size_table_us[];
extern u8 hero_value_spare_handle_us[];
extern u8 hero_weapon_bits_decode_table_us[];
extern u8 hero_weapon_bits_spare_handle_us[];
extern u32 mp_menu_frame_count_us;
extern struct MpWeaponTable mp_weapon_table_us[];
extern s32 net_camera_invert_y_us[][8];
extern s32 net_camera_invert_x_us[][8];
extern s32 net_camera_speeds_us[][8];
extern u8 *mp_player_objects_us[] __attribute__((section(".sdata")));
extern u8 D_L39_00246330_00663C40[] __attribute__((section(".sdata")));

extern void mp_class_interfaces_copy(void);
extern void *hero_construct_base_mp(u8 *p);
extern void copy_memory_aligned_us(void *, void *, s32);
extern struct Moby *moby_spawn_us(s32, s32);
extern void moby_follow_parent(void *, s32);
extern void *mp_strcpy_us(void *, void *);
extern void hero_marker_spawn_mp(u8 *);
extern void moby_update_bounds_us(void *);
extern void autoaim_table_add(void *, s32);
extern void net_smooth_reset(void *, void *, s32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void matrix_from_angles_us(void *, void *);
extern void hero_point_local_mp(u8 *, f32 *, s32, f32, f32, f32);
extern void fps_cam_init_us(void *, void *, f32, u8 *, f32);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern void mp_weapon_request_if_owned(void *, s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);

static __inline__ void Prep_00666518(u8 *q) {
    s32 t;
    if (*q == 0) {
        *q = ++hero_value_decode_table_us[0];
    } else {
        t = *q;
        *q = hero_value_spare_handle_us[0];
        hero_value_spare_handle_us[0] = t;
    }
}

static __inline__ void SetF_00666518(u8 *q, f32 v) {
    u8 *hk = q;
    Buf_00666518 buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep_00666518(q);
    key = ((u32 *)hero_value_decode_table_us)[((u32)hk * mp_menu_frame_count_us) % 510];
    k = ((u32)q - *q) & 7;
    buf.w[0] = (u32)q ^ key;
    buf.f[1] = v;
    buf.w[1] ^= key;
    m = *q + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        hero_value_decode_table_us[m + ((k + i) & 7) * 255] = *d++;
    }
}

static __inline__ void Set_00666518(u8 *q, u32 v) {
    u8 *hk = q;
    Buf_00666518 buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep_00666518(q);
    key = ((u32 *)hero_value_decode_table_us)[((u32)hk * mp_menu_frame_count_us) % 510];
    k = ((u32)q - *q) & 7;
    buf.w[1] = v ^ key;
    buf.w[0] = (u32)q ^ key;
    m = *q + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        hero_value_decode_table_us[m + ((k + i) & 7) * 255] = *d++;
    }
}

static __inline__ f32 DecF_00666518(u8 *q) {
    Buf_00666518 buf;
    u32 a;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0.0f;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    buf.w[0] = a;
    buf.w[1] ^= a;
    return buf.f[1];
}

static __inline__ void PrepC_00666518(u8 *q) {
    s32 t;
    if (*q == 0) {
        *q = ++hero_weapon_bits_decode_table_us[0];
    } else {
        t = *q;
        *q = hero_weapon_bits_spare_handle_us[0];
        hero_weapon_bits_spare_handle_us[0] = t;
    }
}

static __inline__ void Set16C_00666518(u8 *q, s16 v) {
    u8 *hk = q;
    Buf_00666518 buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    PrepC_00666518(q);
    key = ((u32 *)hero_weapon_bits_decode_table_us)[((u32)hk * mp_menu_frame_count_us) % 418];
    k = ((u32)q - *q) & 7;
    buf.h[2] = v;
    buf.w[0] = (u32)q ^ key;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
    m = *q + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        hero_weapon_bits_decode_table_us[((k + i) & 7) * 209 + m] = *d++;
    }
}

/* Runs the base hero constructor and installs the remote hero method table. Returns the record.
   */
static __inline__ MpHeroRecord *Ctor_00666518(MpHeroRecord *p) {
    hero_construct_base_mp((u8 *)p);
    p->vt = (HeroRemoteVtable *)hero_remote_mp_vtable_us;
    return p;
}

/* Returns the hero's moby. */
static __inline__ struct Moby *moby_00666518(MpHeroRecord *g) { return g->body_moby; }

/* Copies a quadword from s to d. */
static __inline__ void Copy_00666518(HeroSpawnRemoteView *d, HeroSpawnRemoteView *s) {
    d->q = s->q;
}

/* Spawns the hero of a remote player from his shared player data: builds the record and its moby,
   places it at the received position and rotation, and sets up health, weapon settings, model and
   camera. */
void hero_spawn_remote_mp_us(struct MpRemoteHeroRecordsUnk2558 *o) {
    V_00666518 v;
    s32 idx;
    MpHeroRecord *g;
    struct Moby *m;
    s32 i;
    f32 f;
    u8 team;
    f32 hp;

    mp_class_interfaces_copy();
    idx = o->unk_04->player;
    g = Ctor_00666518(&mp_remote_hero_records_us[idx]);
    m = moby_spawn_us(mp_player_moby_classes_us[mp_match_settings_ptr_us->skins[idx]], 0x80);
    moby_follow_parent(m, 0);
    m->armor_tint = (m->armor_tint | 0x80) & 0x8F | mp_match_settings_ptr_us->teams[idx] * 16;
    v.x = o->unk_04->unk_10;
    v.y = o->unk_04->unk_14;
    v.z = o->unk_04->unk_18;
    v.w = 0;
    g->vt->fn24(g, m, o->unk_04, &v, idx);
    team = o->unk_04->team;
    g->unk_255F = 0xFF;
    g->mp_hero_size_index = team;
    g->unk_2520 = &mp_hero_size_table_us[g->mp_hero_size_index];
    g->collector_uid = o->unk_04->collector_uid;
    g->team = o->unk_04->team2;
    SetF_00666518(&g->unk_2476, o->unk_04->unk_44);
    SetF_00666518(&g->unk_2554, o->unk_04->unk_44);
    for (i = 0; i < 3; i++) {
        net_camera_invert_y_us[i][idx] = o->unk_04->unk_58[i];
        net_camera_invert_x_us[i][idx] = o->unk_04->unk_64[i];
        net_camera_speeds_us[i][idx] = o->unk_04->unk_70[i];
    }
    mp_strcpy_us(o->unk_1B0, mp_match_settings_ptr_us->names[idx]);
    hero_marker_spawn_mp((u8 *)g);
    g->unk_4D84 = 0;
    if (moby_00666518(g) != 0) {
        ((struct HeroMobyVars *)moby_00666518(g)->pvar)->unk_00 = &((struct HeroMobyVars *)moby_00666518(g)->pvar)->unk_30;
        hp = DecF_00666518(&g->unk_2476);
        ((struct HeroMobyVars *)moby_00666518(g)->pvar)->unk_30 = hp;
        ((struct HeroMobyVars *)moby_00666518(g)->pvar)->unk_34 = 0xF;
        ((struct HeroMobyVars *)moby_00666518(g)->pvar)->unk_40 = 0.65f;
        ((struct HeroMobyVars *)moby_00666518(g)->pvar)->team = g->team;
        ((struct HeroMobyVars *)moby_00666518(g)->pvar)->unk_3E = 1;
        ((struct HeroMobyVars *)moby_00666518(g)->pvar)->unk_70 = g;
        moby_00666518(g)->mode_flags |= 0x1020;
        moby_00666518(g)->mode_flags |= 0x46;
        moby_00666518(g)->armor_tint |= 2;
        ((struct Sub_00666518 *)moby_00666518(g)->pclass)->unk_46 = 5;
        moby_00666518(g)->lod_dist = 0;
        Copy_00666518(&moby_00666518(g)->position, &g->position);
        Copy_00666518(&moby_00666518(g)->rotation, &g->rotation);
        moby_update_bounds_us(moby_00666518(g));
    }
    g->pos_history_count = 0;
    g->pos_history_next = 0;
    g->radius = mp_hero_size_table_us[g->mp_hero_size_index].radius;
    g->capsule_top = mp_hero_size_table_us[g->mp_hero_size_index].capsule_top;
    g->capsule_bottom = mp_hero_size_table_us[g->mp_hero_size_index].capsule_bottom;
    autoaim_table_add(moby_00666518(g), g->player_index);
    if (g->team == 0) {
        moby_00666518(g)->pending_flags |= 0x10;
        moby_00666518(g)->pending_flags &= ~8;
    } else if (g->team == 1) {
        moby_00666518(g)->pending_flags |= 8;
        moby_00666518(g)->pending_flags &= ~0x10;
    }
    mp_player_objects_us[idx] = (u8 *)g;
    g->net_data = o;
    {
        V_00666518 p;
        s32 t;
        t = o->unk_04->unk_1C;
        p.x = o->unk_04->unk_00;
        p.y = o->unk_04->unk_04;
        p.z = o->unk_04->unk_08;
        o->unk_100 = D_L39_00246330_00663C40 + g->mp_hero_size_index * 0x28;
        net_smooth_reset(o->track, &p, t);
    }
    Copy_00666518((HeroSpawnRemoteView *)(g->own_camera + 0x10), &g->rotation);
    Copy_00666518(&g->look_angles, &g->rotation);
    mat3_from_euler_vu0_us(g->own_camera + 0x380, &g->rotation);
    matrix_from_angles_us(&g->matrix_x, &g->rotation);
    mat3_from_euler_vu0_us(moby_00666518(g)->matrix, &g->rotation);
    g->look_cam_pitch = 0.0f;
    g->look_cam_yaw = g->rotation.f[2];
    Copy_00666518(&g->look_cam_facing, &g->matrix_x);
    f = g->look_cam_pitch;
    hero_point_local_mp((u8 *)g, g->body_center, 1, f, f, 0.7f);
    copy_memory_aligned_us(g->unk_23C0, g->own_camera + 0x380, 0x30);
    fps_cam_init_us(g->unk_11A0, &g->position, g->rotation.f[2], g->unk_424, f);
    g->unk_12CC = 0;
    g->unk_12D8 = g->player_index;
    dir_from_angles_us(&g->look_cam_facing, 1.0f, g->look_cam_yaw, -g->look_cam_pitch);
    mp_weapon_request_if_owned(g->unk_1A40, 1);
    Set16C_00666518(&g->unk_1A53, mp_weapon_table_us[1].enabled);
    Set_00666518(&g->state, 0);
    moby_anim_blend_us(moby_00666518(g), 0, 0, -1);
}
/* localdecomp:end func_L39_00663C40 */
