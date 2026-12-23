#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d6694.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/variants/levels/shared/gameplay/level_is_special_mode_active.h"

typedef struct {
    char pad0[0x10];
    u8 count;
} Anim;
typedef struct {
    char pad0[0x48];
    Anim *anims[1];
} Class;
typedef struct {
    char pad0[0x24];
    Class *cls;
    char pad28[0x40 - 0x28];
    u8 unk40;
    u8 unk41;
    u8 unk42;
    u8 unk43;
    s32 unk44;
    char pad48[0x58 - 0x48];
    s32 unk58;
    s32 unk5C;
} Moby;
typedef struct {
    char data[0x600];
} Buf;
typedef struct {
    u8 pad0[0xC20];
    s32 xC20;
    s32 xC24;
    s32 xC28;
} hero_t;
typedef struct {
    u8 pad0[0x20];
    u8 b32;
    u8 pad21[0x34 - 0x21];
    u16 h52;
    u8 pad36[0xAA - 0x36];
    s16 h170;
} HeroItemMoby;
typedef struct {
    HeroItemMoby *p[3];
    u8 padC[0x28 - 0xC];
    s32 w40;
    u8 pad2C[0x50 - 0x2C];
} HeroItemSlot;
typedef struct {
    u8 pad0[0xBF8];
    HeroItemMoby *p3064;
    u8 padBFC[0x1200 - 0xBFC];
    HeroItemSlot e[1];
    u8 pad1250[0x12FC - 0x1250];
    HeroItemMoby *p4860;
    u8 pad1300[0x1A24 - 0x1300];
    HeroItemMoby *p6692;
    u8 pad1A28[0x25E4 - 0x1A28];
    u8 b9700;
} HeroItemMobys;
typedef struct {
    u8 pad0[0x44];
    s16 h68;
    u8 pad46[0x1A0 - 0x46];
    HeroItemMoby *arr[1];
} PlayingSceneMobys;
typedef struct {
    u8 pad0[0x20];
    s16 h32;
} K_50C8E8;
typedef struct {
    f32 m[16];
} HeroFacingMatrix;
typedef struct {
    f32 v[4];
} HeroFacingVector;
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4_50D4D8;
typedef struct {
    u8 pad0[64];
    Vec4_50D4D8 m;
    u8 pad50[9636];
    u8 b25F4;
} G_50D4D8;
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef struct {
    u8 m0[64];
    u8 m40[9716 - 64];
    u8 mode;
} S_50D530;
typedef struct {
    f32 m0[4][4];
    f32 m1[4][4];
    u8 pad[0x25F4 - 0x80];
    u8 mode;
} HeroGravityFrame;
typedef struct {
    f32 v[4];
} __attribute__((aligned(16))) Vec4_00511618;
typedef struct {
    u8 m0[64];
    u8 m40[9716 - 64];
    u8 mode;
} S_50D870;
typedef struct {
    u8 pad[138];
    u16 h8A;
    u8 pad2[240 - 140];
} WeaponRowAmmo;
typedef struct {
    u8 pad0[0x8A];
    u16 h8A;
    u8 pad8C[0xF0 - 0x8C];
} S_50DA08;
typedef struct {
    u8 arr[0x40];
} S_50DA08a;
typedef struct {
    s32 arr[0x40];
} S_50DA08b;
typedef struct {
    u8 pad0[52];
    s32 x34;
} PlayerXpTotal;

typedef struct {
    u8 pad0[0x78];
    s32 color78;
} TintedMoby;
typedef struct {
    u8 pad0[0x1340];
    TintedMoby *p1340;
    TintedMoby *p1344;
    TintedMoby *p1348;
    u8 pad134C[0x1390 - 0x134C];
    TintedMoby *p1390;
    u8 pad1394[0x2890 - 0x1394];
    f32 f2890;
    f32 f2894;
    f32 f2898;
    f32 f289C;
} HeroItemPulseState;

typedef struct JointLayer {
    u8 pad0;
    u8 initialized;
    u8 pad2[0x1E];
    f32 scale[3];
    u8 pad2C[0x14];
} JointLayer;

/* declared by functions of L01_0050F9E8.c, which this file was cut from */
extern hero_t hero;
extern s32 game_mode_current;
extern s32 hero_camera_allowed(void);
extern s32 level_custom_gravity;
extern int hero_state[];

/* localdecomp:start func_L01_00514378 */
/* Returns 0. */
s32 func_L01_00514378(void) {
    return 0;
}
/* localdecomp:end func_L01_00514378 */

/* localdecomp:start func_L01_00514380 */
extern void hero_riding_vehicle_of_kind_00514380();

/* Runs the vehicle-kind test `hero_riding_vehicle_of_kind` for kind 0. Declared void: the answer stays in
   the return register. */
void hero_riding_vehicle_kind_0(void) {
    hero_riding_vehicle_of_kind_00514380(0);
}
/* localdecomp:end func_L01_00514380 */

/* localdecomp:start func_L01_005143A0 */
s32 hero_riding_vehicle_of_kind(s32);

/* Runs the vehicle-kind test `hero_riding_vehicle_of_kind` for kind 3. Declared void: the answer stays in
   the return register. */
void hero_riding_vehicle_kind_3(void) {
    hero_riding_vehicle_of_kind(3);
}
/* localdecomp:end func_L01_005143A0 */

/* localdecomp:start func_L01_005143C0 */
/* The hero object at `hero`, as this function sees it. */
typedef struct {
    u8 pad0[0x35C];
    u8 *other;
    u8 pad360[0x19E0 - 0x360];
    u8 *vehicle;
    u8 pad19E4[0x25C4 - 0x19E4];
    s32 state;
} HeroRideFields;

extern s32 level_current;

/* Vehicle-type test for the hero's current state. PAL's jump table
 * jtbl_002BE6B0 lists case 4 first, then 0, 1, 5, 2, 3, so the switch body
 * keeps that order; the cases' values are those the table points at. */
s32 hero_riding_vehicle_of_kind(s32 kind)
{
    HeroRideFields *ratchet = (HeroRideFields *)&hero;
    u8 *vehicle = ratchet->vehicle;
    u8 *other = ratchet->other;
    s32 result = 0;

    if (ratchet->state == 0x31) {
        if (vehicle != 0) {
            switch (kind) {
            case 4: {
                s32 is_mode = level_current == 9;
                result = (*(s16 *)(vehicle + 0xAA) == 0x1A17) & is_mode;
                break;
            }
            case 0:
                result = *(s16 *)(vehicle + 0xAA) == 0xFBF;
                break;
            case 1:
                result = *(s16 *)(vehicle + 0xAA) == 0x905;
                break;
            case 5:
                result = *(s16 *)(vehicle + 0xAA) == 0x107E;
                break;
            case 2:
                result = *(s16 *)(vehicle + 0xAA) == 0xEEF;
                break;
            case 3:
                result = *(s16 *)(vehicle + 0xAA) == 0x1AD5;
                break;
            }
        } else if (other != 0 && kind == 3) {
            result = *(s16 *)(other + 0xAA) == 0xC20;
        }
    }
    return result;
}
/* localdecomp:end func_L01_005143C0 */

/* localdecomp:start func_L01_00514490 */
extern s32 level_current;
extern int hero_state[];
/* Returns 1 when the hero is in state 49 on level 4 or 11 and the kind 3 vehicle test is false. */
int func_L01_00514490(void)
{
    extern void hero_riding_vehicle_kind_3(void);
    int result = 0;
    int level;
    if (((int (*)(void))hero_riding_vehicle_kind_3)() != 0) goto out;
    if (hero_state[0] != 49) goto out;
    level = level_current;
    if (level != 4 && level != 11) goto out;
    result = 1;
out:
    return result;
}
/* localdecomp:end func_L01_00514490 */

LINKER_REMNANT("asm/levels", func_L01_005144F8);

/* localdecomp:start func_L01_00514508 */
#include "vu0.h"
typedef struct {
    u8 pad[0x15F4];
    f32 maxAngle, minAngle;
    u8 pad15FC[4];
    u128_t zero0, zero1;
    u16 flags;
    u8 pad1622[0x42];
    f32 offset;
    u8 pad1668[0x48];
    s32 mode;
    u8 pad16B4[0x18];
    f32 scale;
    u8 pad16D0[0xF14];
    u8 character;
} HeroLookFields;
extern vu0_q fps_offset[];
extern u8 hero_look_direction[];
extern f32 hero_look_eye_height_body2;
__asm__(".extern D_L01_001DBD58, 4");
extern f32 hero_look_side_offset_body2;
extern u8 camera_matrix[];
/* Sets the hero camera mode (0 off, 1 lock-strafe, 2 first person) with its eye height, view
   offset and pitch limits. */
void hero_camera_set(s32 mode) {
    extern void vec_set_length(void *, void *, f32);
    if (mode == 0) {
        HeroLookFields *ratchet = (HeroLookFields *)&hero;
        ratchet->flags |= 1;
        ratchet->mode = 0;
        if (ratchet->character == 1) ratchet->scale = 1.1f;
        else if (ratchet->character == 2) ratchet->scale = hero_look_eye_height_body2;
        else ratchet->scale = 1.75f;
        qzero(&fps_offset[0]);
        qzero(&fps_offset[1]);
        ((HeroLookFields *)((u8 *)fps_offset - 0x1600))->maxAngle = 1.5533430576324463f;
        ((HeroLookFields *)((u8 *)fps_offset - 0x1600))->minAngle = -1.5533430576324463f;
    } else {
        HeroLookFields *ratchet;
        f32 offset;
        vec_set_length(hero_look_direction, camera_matrix, 1.0f);
        ratchet = (HeroLookFields *)(hero_look_direction - 0x1530);
        qzero(&ratchet->zero0);
        qzero(&ratchet->zero1);
        ratchet->flags &= ~1;
        switch (mode) {
        case 2:
            ratchet->mode = 2;
            if (ratchet->character == 1) ratchet->scale = 1.1f;
            else if (ratchet->character == 2) ratchet->scale = hero_look_eye_height_body2;
            else ratchet->scale = 1.75f;
            if (level_custom_gravity) {
                ((HeroLookFields *)&hero)->maxAngle = 1.2217304706573486f;
                ((HeroLookFields *)&hero)->minAngle = -1.2217304706573486f;
            } else {
                ((HeroLookFields *)&hero)->maxAngle = 1.5533430576324463f;
                ((HeroLookFields *)&hero)->minAngle = -1.5533430576324463f;
            }
            break;        case 1:
            ratchet->mode = 1;
            if (ratchet->character == 1) ratchet->scale = 1.1f;
            else if (ratchet->character == 2) {
                offset = hero_look_side_offset_body2;
                ratchet->scale = hero_look_eye_height_body2;
                *(f32 *)&ratchet->zero0 = offset;
                ratchet->offset = -offset;
            } else {
                ratchet->scale = 1.75f;
                *(f32 *)&ratchet->zero0 = -6.0f;
                ratchet->offset = 6.0f;
            }
            ((HeroLookFields *)&hero)->maxAngle = 1.2217304706573486f;
            ((HeroLookFields *)&hero)->minAngle = -1.0471975803375244f;
            ((s32 *)&((HeroLookFields *)&hero)->zero0)[2] = 0;
            break;

        }
    }
}
/* localdecomp:end func_L01_00514508 */

/* localdecomp:start func_L01_00514720 */
extern s32 equipped_gun;

/* Copies the four equipped item slots (gun, boots, suit, back) to slots_out. */
void equipped_items_get(s32 *slots_out) {
    s32 *equipped = &equipped_gun;
    s32 i;
    for (i = 0; i < 4; i++) {
        slots_out[i] = equipped[i];
    }
}
/* localdecomp:end func_L01_00514720 */

/* localdecomp:start func_L01_00514750 */
extern s32 equipped_gun;
typedef struct {
    u8 pad0[0x25F8];
    s32 slot_requests[4];
} HeroEquipRequest;
/* For each of the four item slots whose wanted item differs from the equipped one, stores the
   wanted item in the hero's request array (0xCC for none). Returns 1 if any differed. */
s32 equipped_items_request(s32 *wanted) {
    s32 changed = 0;
    HeroEquipRequest *ratchet = (HeroEquipRequest *)&hero;
    s32 i;
    for (i = 0; i < 4; i++) {
        if ((&equipped_gun)[i] != wanted[i]) {
            changed = 1;
            ratchet->slot_requests[i] = wanted[i] ? wanted[i] : 0xCC;
        }
    }
    return changed;
}
/* localdecomp:end func_L01_00514750 */

/* localdecomp:start func_L01_005147A8 */
extern u8 skin_worn[];
/* Sets the worn skin (-1 means none, 0). Returns 1 if the value fits in a byte, else 0. */
s32 skin_set(s32 skin) {
    s32 ok;
    if (skin == -1) skin = 0;
    ok = 0;
    if ((u32)skin < 256) {
        ok = 1;
        skin_worn[0] = skin;
    }
    return ok;
}
/* localdecomp:end func_L01_005147A8 */
