#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L39_0062B838 */
#include "vu0.h"
typedef int q128_0062B838 __attribute__((mode(TI)));
typedef struct { u8 pad0[0xA]; s8 b0A; u8 pad0B[0x21 - 0xB]; s8 b21; u8 pad22[0x80 - 0x22]; } MpWeaponJointRow;
typedef struct { u8 pad[4]; u8 *joints[1]; } HeroJointList;
typedef struct { u8 pad0[8]; u8 jointCount; u8 pad9[0x1C - 9]; HeroJointList *jl; } HeroMobyClass;
typedef struct {
    u8 pad0[0x10];
    q128_0062B838 pos;
    u8 pad20[4];
    HeroMobyClass *cls;
    u8 pad28[4];
    f32 scale;
    u8 pad30[0xC0 - 0x30];
    u8 rot[1];
} HeroJointMoby;
typedef struct {
    u8 pad0[0x474];
    s32 w474;
    s32 w478;
    u8 pad47C[0x4C4 - 0x47C];
    s32 w4C4;
    u8 pad4C8[0x640 - 0x4C8];
    u8 m640[0xA40 - 0x640];
    q128_0062B838 qA40;
    u8 padA50[0xAF0 - 0xA50];
    q128_0062B838 qAF0;
    u8 padB00[0xF10 - 0xB00];
    q128_0062B838 qF10;
    u8 padF20[0x18F0 - 0xF20];
    q128_0062B838 q18F0;
    u8 pad1900[0x1A1F - 0x1900];
    u8 b1A1F;
    u8 pad1A20[0x2524 - 0x1A20];
    HeroJointMoby *sub;
} HeroJointsOwner;
extern MpWeaponJointRow mp_weapon_table[];
__asm__(".extern D_001DA928_sda, 4");
extern s32 D_001DA928_sda[3] __attribute__((section(".sdata")));
extern s32 D_L39_00246040[] __attribute__((section(".sdata")));
extern s32 hero_joint_matrix_numbers_mp;
extern u8 hero_value16_decode_table[];
extern u8 mp_packed_joint_poses[];
extern s32 hero_weapon_upgraded_mp(void *, s32);
extern void vec4_set_ones(void *);
extern void anim_moby_joints_to_scratch(void *);
extern void anim_joint_poses_pack(void *, void *, s32);
extern void mat4_from_mat3(void *, void *);
extern void anim_joint_poses_to_matrices(s32, void *, f32);
extern void copy_qwords(void *, void *, s32);

/* Reads a protected value from the first inventory pool (the copies check of a 16-bit value
   applies). An unused handle reads as 0. */
static __inline__ s32 hash_0062B838(u8 *handle) {
    u32 buf[2];
    s32 result;
    long handle_value = *handle;
    if (handle_value == 0) {
        result = 0;
    } else {
        u8 *out = (u8 *)buf;
        s32 slot = *handle;
        s32 column = slot + 1;
        s32 rotation = ((s32)handle - slot) & 7;
        u32 word;
        s32 h;
        for (h = 0; h < 24; h += 3) {
            *out++ = hero_value16_decode_table[column + ((rotation + h) & 7) * 193];
        }
        buf[0] ^= (u32)handle;
        word = buf[1] ^ buf[0];
        buf[1] = (word >> 16) / (((word ^ (word >> 16)) << 16) + 1);
        result = buf[1];
    }
    return result;
}

/* Returns the id of the item in the hero's hand (+0x478 while +0x474 is 2), else -1. */
static __inline__ s32 teamId_0062B838(HeroJointsOwner *ratchet) {
    s32 item = -1;
    if (ratchet->w474 == 2) item = ratchet->w478;
    return item;
}

/* Returns the protected item id at +0x1A1F, or the item in hand when that reads -1. */
static __inline__ s32 playerId_0062B838(HeroJointsOwner *ratchet) {
    s32 item = hash_0062B838(&ratchet->b1A1F);
    if (item == -1) item = teamId_0062B838(ratchet);
    return item;
}

/* Tests whether the item id is 6 or 12. */
static __inline__ s32 isSpecial_0062B838(s32 item) {
    s32 result;
    if (item == 6 || item == 12) result = 1; else result = 0;
    return result;
}

/* Builds the hero moby's joint matrices in world space and keeps three of them at +0x640 (the
   joints depend on the item held); for items 6 and 12 it also keeps a fourth at +0x700. */
void hero_update_joints_mp(HeroJointsOwner *ratchet, HeroJointMoby *moby) {
    s32 item;
    q128_0062B838 saved_bones[3];
    if (moby == 0) {
        moby = ratchet->sub;
    }
    item = ratchet->w478;
    if (item != 0) {
        MpWeaponJointRow *e;
        s32 joint_set;
        if (hero_weapon_upgraded_mp(ratchet, item)) {
            MpWeaponJointRow *q = &mp_weapon_table[item];
            e = &mp_weapon_table[q->b21];
        } else {
            e = &mp_weapon_table[item];
        }
        joint_set = e->b0A;
        if (joint_set != D_001DA928_sda[0]) {
            D_001DA928_sda[0] = joint_set;
            hero_joint_matrix_numbers_mp = 0;
        }
    }
    if (D_L39_00246040[1] == -1) {
        s32 joint = 0x1D;
        u8 *chain = moby->cls->jl->joints[joint];
        (&hero_joint_matrix_numbers_mp)[3] = chain[chain[0] + 4];
        D_L39_00246040[1] = joint;
    }
    if (hero_joint_matrix_numbers_mp == 0) {
        u8 **chains = moby->cls->jl->joints;
        s32 joint;
        for (joint = 0; joint < 3; joint++) {
            u8 *chain = chains[D_001DA928_sda[joint]];
            (&hero_joint_matrix_numbers_mp)[joint] = chain[chain[0] + 4];
        }
    }
    saved_bones[0] = ratchet->qA40;
    saved_bones[1] = ratchet->qAF0;
    saved_bones[2] = ratchet->qF10;
    vec4_set_ones(&ratchet->qA40);
    vec4_set_ones(&ratchet->qAF0);
    vec4_set_ones(&ratchet->qF10);
    anim_moby_joints_to_scratch(moby);
    if (ratchet->w4C4 != 0 || (ratchet->w474 == 0 && isSpecial_0062B838(playerId_0062B838(ratchet))) ||
        isSpecial_0062B838(teamId_0062B838(ratchet))) {
        anim_joint_poses_pack(mp_packed_joint_poses, (void *)0x70000000, 0x50);
    }
    ratchet->qA40 = saved_bones[0];
    ratchet->qAF0 = saved_bones[1];
    ratchet->qF10 = saved_bones[2];
    {
    u8 world_matrix[0x40] __attribute__((aligned(16)));
    s32 i;
    mat4_from_mat3(world_matrix, moby->rot);
    *(q128_0062B838 *)(world_matrix + 0x30) = moby->pos;
    anim_joint_poses_to_matrices(moby->cls->jointCount, world_matrix, moby->scale * 0.0009765625f);
    for (i = 0; i < 3; i++) {
        if ((&hero_joint_matrix_numbers_mp)[i] == 0) {
            ratchet->q18F0 = *(q128_0062B838 *)(ratchet->m640 + 0x30 + 0x40 * i);
        }
        copy_qwords(ratchet->m640 + 0x40 * i, (u8 *)0x70000000 + ((&hero_joint_matrix_numbers_mp)[i] << 6), 0x40);
    }
    }
    {
        if (isSpecial_0062B838(teamId_0062B838(ratchet))) {
            ratchet->q18F0 = *(q128_0062B838 *)((u8 *)ratchet + 0x730);
            copy_qwords((u8 *)ratchet + 0x700, (u8 *)0x70000000 + ((&hero_joint_matrix_numbers_mp)[3] << 6), 0x40);
        } else {
            qzero(&ratchet->q18F0);
        }
    }
}
/* localdecomp:end func_L39_0062B838 */
