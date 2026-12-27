#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_weapons.h"

/* localdecomp:start func_L39_0062B838 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 pad[4];
    /* 0x04 */ u8 *joints[1];
} HeroJointList;
typedef struct {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ u8 jointCount;
    /* 0x09 */ u8 pad9[0x1C - 9];
    /* 0x1C */ HeroJointList *jl;
} HeroMobyClass;
typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[4];
    HeroMobyClass *cls;
    u8 pad28[4];
    f32 scale;
    u8 pad30[0xC0 - 0x30];
    u8 rot[1];
} HeroJointMoby;
typedef struct {
    /* 0x00 */ u8 pad0[0x474];
    /* 0x474 */ s32 unk_474;
    /* 0x478 */ s32 item_in_hand;
    /* 0x47C */ u8 pad47C[0x4C4 - 0x47C];
    /* 0x4C4 */ s32 unk_4C4;
    /* 0x4C8 */ u8 pad4C8[0x640 - 0x4C8];
    /* 0x640 */ u8 unk_640[0xC0];
    /* 0x700 */ vu0_v4 unk_700;
    /* 0x710 */ u8 unk_710[0x330];
    /* 0xA40 */ vu0_q unk_A40;
    /* 0xA50 */ u8 padA50[0xAF0 - 0xA50];
    /* 0xAF0 */ vu0_q unk_AF0;
    /* 0xB00 */ u8 padB00[0xF10 - 0xB00];
    /* 0xF10 */ vu0_q unk_F10;
    /* 0xF20 */ u8 padF20[0x18F0 - 0xF20];
    /* 0x18F0 */ vu0_q unk_18F0;
    /* 0x1900 */ u8 pad1900[0x1A1F - 0x1900];
    /* 0x1A1F */ u8 unk_1A1F;
    /* 0x1A20 */ u8 pad1A20[0x2524 - 0x1A20];
    /* 0x2524 */ HeroJointMoby *sub;
} HeroJointsOwner;
extern struct MpWeaponTable mp_weapon_table[];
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

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ vu0_q pos;
} HeroUpdateJointsMpWorldMatrix;

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ vu0_q unk_30;
} HeroUpdateJointsMpUnk640Entry;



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
    if (ratchet->unk_474 == 2) item = ratchet->item_in_hand;
    return item;
}

/* Returns the protected item id, or the item in hand when that reads -1. */
static __inline__ s32 playerId_0062B838(HeroJointsOwner *ratchet) {
    s32 item = hash_0062B838(&ratchet->unk_1A1F);
    if (item == -1) item = teamId_0062B838(ratchet);
    return item;
}

/* Tests whether the item id is 6 or 12. */
static __inline__ s32 isSpecial_0062B838(s32 item) {
    s32 result;
    if (item == 6 || item == 12) result = 1; else result = 0;
    return result;
}

/*
 * Builds the hero moby's joint matrices in world space and keeps three of them (the joints depend
 * on the item held); for items 6 and 12 it also keeps a fourth.
 */
void hero_update_joints_mp(HeroJointsOwner *ratchet, struct Moby *moby) {
    s32 item;
    vu0_q saved_bones[3];
    if (moby == 0) {
        moby = ratchet->sub;
    }
    item = ratchet->item_in_hand;
    if (item != 0) {
        struct MpWeaponTable *e;
        s32 joint_set;
        if (hero_weapon_upgraded_mp(ratchet, item)) {
            struct MpWeaponTable *q = &mp_weapon_table[item];
            e = &mp_weapon_table[q->mp_weapon_index2];
        } else {
            e = &mp_weapon_table[item];
        }
        joint_set = e->unk_0A;
        if (joint_set != D_001DA928_sda[0]) {
            D_001DA928_sda[0] = joint_set;
            hero_joint_matrix_numbers_mp = 0;
        }
    }
    if (D_L39_00246040[1] == -1) {
        s32 joint = 0x1D;
        u8 *chain = ((HeroJointList *)moby->pclass->points)->joints[joint];
        (&hero_joint_matrix_numbers_mp)[3] = chain[chain[0] + 4];
        D_L39_00246040[1] = joint;
    }
    if (hero_joint_matrix_numbers_mp == 0) {
        u8 **chains = ((HeroJointList *)moby->pclass->points)->joints;
        s32 joint;
        for (joint = 0; joint < 3; joint++) {
            u8 *chain = chains[D_001DA928_sda[joint]];
            (&hero_joint_matrix_numbers_mp)[joint] = chain[chain[0] + 4];
        }
    }
    saved_bones[0] = ratchet->unk_A40;
    saved_bones[1] = ratchet->unk_AF0;
    saved_bones[2] = ratchet->unk_F10;
    vec4_set_ones(&ratchet->unk_A40);
    vec4_set_ones(&ratchet->unk_AF0);
    vec4_set_ones(&ratchet->unk_F10);
    anim_moby_joints_to_scratch(moby);
    if (ratchet->unk_4C4 != 0 || (ratchet->unk_474 == 0 && isSpecial_0062B838(playerId_0062B838(ratchet))) ||
        isSpecial_0062B838(teamId_0062B838(ratchet))) {
        anim_joint_poses_pack(mp_packed_joint_poses, (void *)0x70000000, 0x50);
    }
    ratchet->unk_A40 = saved_bones[0];
    ratchet->unk_AF0 = saved_bones[1];
    ratchet->unk_F10 = saved_bones[2];
    {
    u8 world_matrix[0x40] __attribute__((aligned(16)));
    s32 i;
    mat4_from_mat3(world_matrix, &moby->matrix[0]);
    ((HeroUpdateJointsMpWorldMatrix *)world_matrix)->pos = *(vu0_q *)&moby->position;
    anim_joint_poses_to_matrices(moby->pclass->joint_count, world_matrix, moby->scale * 0.0009765625f);
    for (i = 0; i < 3; i++) {
        if ((&hero_joint_matrix_numbers_mp)[i] == 0) {
            ratchet->unk_18F0 = ((HeroUpdateJointsMpUnk640Entry *)ratchet->unk_640)[i].unk_30;
        }
        copy_qwords(ratchet->unk_640 + 0x40 * i, (u8 *)0x70000000 + ((&hero_joint_matrix_numbers_mp)[i] << 6), 0x40);
    }
    }
    {
        if (isSpecial_0062B838(teamId_0062B838(ratchet))) {
            ratchet->unk_18F0 = *(vu0_q *)&ratchet->unk_640[240];
            copy_qwords(&ratchet->unk_700, (u8 *)0x70000000 + ((&hero_joint_matrix_numbers_mp)[3] << 6), 0x40);
        } else {
            qzero(&ratchet->unk_18F0);
        }
    }
}
/* localdecomp:end func_L39_0062B838 */
