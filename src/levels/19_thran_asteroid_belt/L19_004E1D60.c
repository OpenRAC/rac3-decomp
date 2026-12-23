#include "common.h"

/* localdecomp:start func_L19_004E1D60 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x80];
    vu0_v4 pos;
    u8 pad90[0x60];
    vu0_v4 vel;
    u8 pad100[0x10];
    vu0_v4 vel2;
    u8 pad120[0xBC];
    s16 hurt_repeat_timer;
    u8 pad1DE[0x3E];
    s16 timer2;
    u8 pad21E[0x16];
    s32 inferno_timer;
    u8 pad238[0x3F6];
    s16 grind_hit_pending;
    u8 pad630[0x34];
    u8 *grind_hit;
    u8 pad668[0xE11];
    u8 on_material_2;
    u8 pad147A[0x236];
    s32 camera;
    u8 pad16B4[0xF0C];
    u8 *hero_moby;
    s32 move_state;
    s32 pad25C8;
    s32 state_type;
    u8 pad25D0[0x14];
    u8 body_kind;
    u8 pad25E5[0x223];
    u8 *attacker;
    u8 pad280C[0x44];
    s32 health;
} Hero_004C2ED8;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 direction;
    u8 *attacker;
    u32 flags;
    u8 kind;
    u8 pad29[3];
    f32 damage;
    u32 flags30;
    s32 pad34;
    u8 *victim;
    s32 pad3C;
} Contact_004C2ED8;

extern Hero_004C2ED8 D_001A4BE0;
extern vu0_v4 D_001A4CD0[];
extern s32 D_L19_001D66D4;
extern Contact_004C2ED8 D_L19_001ED0C0[];
extern u8 D_00142660[];
extern s16 D_001426A0 __attribute__((section(".data")));
extern s32 func_L01_0041A4F0(void);
extern f32 func_L01_004C93D8(void);
extern f32 func_L01_004C9360(f32);
extern f32 func_L01_004DFE88(s32);
extern void func_L01_004E1560(void);
extern void func_L01_005110E8(void *, s32, f32, f32, f32);
extern void func_L19_004F32A0(s32, s32);
extern u8 *func_L01_00447490(void *, s32, s32);
extern void func_L01_004DFEA0(s32);
extern void func_L01_003F1F20(s32, s32);
extern void func_L01_004F4E70(s32, s32);
extern void func_L01_004ED838(void *, s32, f32, f32);
extern void func_L01_00511618(void *, void *, f32);

/* Handles a pending hit on the hero. With react nonzero it changes his state to suit the hit and
   his body and adds knockback to his velocity; with react zero it only takes the damage. Returns
   0 when he ignores the hit, only records it (state type 15) or shrugs it off with a rumble,
   otherwise 1. */
s32 func_L19_004E1D60(s32 react) {
    Contact_004C2ED8 *hit_record;
    vu0_v4 knockback;
    u8 *other;
    s32 armor;
    s32 from_direction;
    f32 speed;

    if (D_001A4BE0.state_type == 20 || D_001A4BE0.state_type == 7) {
        return 0;
    }
    if (D_001A4BE0.move_state == 0x74) {
        return 0;
    }
    if (D_001A4BE0.move_state == 0x31) {
        return 0;
    }
    if (D_001A4BE0.hurt_repeat_timer != 0) {
        return 0;
    }
    if (D_L19_001D66D4 != 0) {
        return 0;
    }
    D_001A4BE0.attacker = 0;
    if (D_001A4BE0.hero_moby[0xA8] == 0xFF) {
        return 0;
    }
    hit_record = &D_L19_001ED0C0[D_001A4BE0.hero_moby[0xA8]];
    if (hit_record->victim != D_001A4BE0.hero_moby) {
        return 0;
    }
    if (!(hit_record->flags & 9)) {
        return 0;
    }
    if (D_001A4BE0.inferno_timer != 0) {
        return 0;
    }
    if (hit_record->damage != 0.0f && func_L01_0041A4F0() != 0 && D_001A4BE0.body_kind != 5) {
        /* Taking a hit in challenge mode resets the bolt multiplier and its kill count (body
           kind 5 excepted). */
        D_00142660[0x5A] = 0;
        D_00142660[0x5B] = 0;
    }
    if (func_L01_004C93D8() != 0.0f && D_001A4BE0.body_kind == 0 && !(hit_record->flags & 0x20000000)) {
        hit_record->damage = func_L01_004C9360(hit_record->damage);
        if (hit_record->damage == 0.0f) {
            return 0;
        }
    }
    if ((hit_record->flags & 0x20000000) && D_001A4BE0.body_kind == 0) {
        armor = D_001426A0;
        if (armor > 4) {
            armor = 4;
        }
        if (armor < 0) {
            armor = 0;
        }
        /* Divides by the armor's damage factor, probably to cancel the scaling hero_damage
           applies. */
        hit_record->damage /= func_L01_004DFE88(armor);
    }
    D_001A4BE0.attacker = hit_record->attacker;
    if (D_001A4BE0.state_type == 15) {
        D_001A4BE0.grind_hit = (u8 *)hit_record;
        D_001A4BE0.grind_hit_pending = 1;
        return 0;
    }
    if (react) {
        func_L01_004E1560();
        from_direction = 0;
        if (hit_record->flags30 & 1) {
            knockback = hit_record->direction;
            if (hit_record->direction.w == 5627.9248046875f) {
                from_direction = 1;
            }
        } else if (hit_record->attacker) {
            vec_sub_ba(&knockback, &D_001A4BE0.pos, hit_record->attacker + 0x10);
        } else {
            func_L01_005110E8(&knockback, 0, -1.0f, 0.0f, 0.0f);
        }
        switch (D_001A4BE0.body_kind) {
        case 0:
            other = D_001A4BE0.attacker;
            if (other != 0 && (*(s16 *)(other + 0xAA) == 0x4EB || *(s16 *)(other + 0xAA) == 0x558 || *(s16 *)(other + 0xAA) == 0x1C5F)) {
                func_L19_004F32A0(0x82, 1);
                return 1;
            }
            if ((D_001A4BE0.move_state == 1 || D_001A4BE0.move_state == 0x1D || D_001A4BE0.camera == 2) && !(hit_record->flags & 8)) {
                other = func_L01_00447490(D_001A4BE0.hero_moby, 1, 0);
                if (other) {
                    func_L01_004DFEA0(*(f32 *)(other + 0x2C));
                }
                if (D_001A4BE0.health == 0) {
                    func_L19_004F32A0(0x16, 1);
                } else {
                    func_L01_003F1F20(0x12, 0);
                }
                D_001A4BE0.hurt_repeat_timer = 0x40;
                if (D_001A4BE0.timer2 == 0) {
                    D_001A4BE0.timer2 = 15;
                }
                func_L01_004F4E70(20, 0);
                return 0;
            }
            if (hit_record->flags & 8) {
                func_L19_004F32A0(0x91, 1);
            } else {
                func_L19_004F32A0(0x16, 1);
            }
            if (D_001A4BE0.move_state == 0x91) {
                qzero(&knockback);
            } else {
                speed = 0.066000007f;
                if (D_001A4BE0.on_material_2) {
                    speed = 0.0f;
                }
                func_L01_004ED838(&knockback, from_direction, speed, 0.034000002f);
                if (from_direction && hit_record->kind == 4) {
                    func_L01_00511618(&knockback, &knockback, 2.0f);
                }
            }
            break;
        case 1:
            func_L19_004F32A0(0x42, 1);
            func_L01_004ED838(&knockback, from_direction, 0.060000002f, 0.060000002f);
            break;
        case 3:
            func_L19_004F32A0(0x55, 1);
            func_L01_004ED838(&knockback, from_direction, 0.10000001f, 0.048000004f);
            break;
        }
        vec_add_ba(&D_001A4BE0.vel, &D_001A4BE0.vel, &knockback);
        vec_add_ba(&D_001A4BE0.vel2, &D_001A4BE0.vel2, &knockback);
    } else if (D_001A4BE0.hurt_repeat_timer == 0) {
        other = func_L01_00447490(D_001A4BE0.hero_moby, 1, 0);
        if (other) {
            func_L01_004DFEA0(*(f32 *)(other + 0x2C));
        } else {
            func_L01_004DFEA0(1);
        }
        D_001A4BE0.hurt_repeat_timer = 0x40;
    }
    return 1;
}
/* localdecomp:end func_L19_004E1D60 */
