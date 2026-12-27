#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L39_00532BD8 */
typedef struct Vt_00532BD8 {
    /* 0x00 */ u8 pad0[0x34];
    /* 0x34 */ void (*unk_34)(void *, s32, s32, s32, s32);
} Vt_00532BD8;
typedef struct Ply_00532BD8 {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ Vt_00532BD8 *vt;
} Ply_00532BD8;
typedef struct Obj_00532BD8 {
    /* 0x00 */ u8 pad0[0xBC];
    /* 0xBC */ u8 unk_BC;
} Obj_00532BD8;
typedef struct Tgt_00532BD8 {
    /* 0x00 */ u8 pad0[0x46];
    /* 0x46 */ u8 unk_46;
} Tgt_00532BD8;
typedef struct Ent_00532BD8 {
    /* 0x00 */ u8 unk_00;
    /* 0x01 */ u8 unk_01;
    /* 0x02 */ u8 pad2[0x3E];
} Ent_00532BD8;
typedef struct St_00532BD8 {
    u32 unk_00;
    u8 pad4[0xB0 - 4];
    u8 pos[0x208 - 0xB0];
    f32 rate;
    u8 pad20C[0x230 - 0x20C];
    vu0_q unk_230;
    vu0_q unk_240;
    vu0_q unk_250;
    vu0_q unk_260;
    u8 pad270[0x288 - 0x270];
    u8 direction[0x2D0 - 0x288];
    Obj_00532BD8 *o2D0;
    u8 pad2D4[4];
    Ply_00532BD8 *ratchet;
} St_00532BD8;
typedef struct VehicleType3InitVars {
    u8 *unk_00;
    u8 pad4[0x30 - 4];
    f32 unk_30;
    u16 unk_34;
    u8 pad36[0x3E - 0x36];
    u8 unk_3E;
    u8 pad3F;
    f32 unk_40;
    u8 pad44[0x62 - 0x44];
    u8 unk_62;
    u8 pad63[0x70 - 0x63];
    Ent_00532BD8 unk_70[2];
    u8 padF0[0x160 - 0xF0];
    St_00532BD8 *unk_160;
    u8 pad164[0x16C - 0x164];
    s32 unk_16C;
} VehicleType3InitVars;
typedef struct Slf_00532BD8 {
    u8 pad0[0x10];
    vu0_q unk_10;
    u8 state;
    u8 pad21[3];
    Tgt_00532BD8 *unk_24;
    u8 pad28[0x34 - 0x28];
    u16 unk_34;
    u8 pad36[0x68 - 0x36];
    VehicleType3InitVars *unk_68;
    u8 pad6C[0x90 - 0x6C];
    St_00532BD8 *unk_90;
    u8 pad94[0xBC - 0x94];
    u8 unk_BC;
    u8 padBD;
    u8 unk_BE;
    u8 padBF[0xF0 - 0xBF];
    vu0_q unk_F0;
} Slf_00532BD8;

extern f32 D_001DF508_sda;
__asm__(".extern D_001DF508_sda, 4");
extern u8 net_is_host_us[];
extern void moby_remove_us(void *);
extern void autoaim_table_add(void *, s32);
extern void height_above_ground(void *, void *, void *);
extern s32 net_next_object_id_us(s32);
extern void vehicle_class_register(s32, void *, s32, s32, s32, s32, s32, s32);
extern St_00532BD8 *vehicle_create_us(s32, void *, u32, s32, s32, f32);
extern void joint_layer_hook(void *, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern s32 hero_local_index(void *);
extern void vec_move_towards(void *, void *, f32);
extern void angle_spring(void *, f32, void *, f32, f32, f32, s32);
extern void vehicle_type3_aim_and_fire_us(void *);
extern void vehicle_type3_drive_us(void *);
extern void vehicle_spawn_smoke_us(void *, void *);
extern void draw_callback_add(void *, void *);
extern void vehicle_type3_reset(void *);
extern void vehicle_type3_draw_target(void *);

/* Steps a moby state machine (states 0-7) that tracks a linked player object: initialises it in
 * state 0, follows and turns toward the target in states 3 and 4, copies its pose into the record,
 * and adds a draw callback. */
void vehicle_type3_update_us(Slf_00532BD8 *a0) {
    St_00532BD8 *s3;
    VehicleType3InitVars *p;
    Ply_00532BD8 *pl;
    u32 id;
    s32 i;

    s3 = a0->unk_68->unk_160;
    if (a0->unk_68->unk_62 == 1) {
        moby_remove_us(a0);
        return;
    }
    switch (a0->state) {
    case 0:
        p = a0->unk_68;
        p->unk_00 = (u8 *)p + 0x30;
        a0->unk_34 |= 0x5020;
        p->unk_3E = 1;
        p->unk_30 = 40.0f;
        p->unk_40 = D_001DF508_sda;
        p->unk_34 = 0x28;
        a0->unk_24->unk_46 = 5;
        a0->unk_BE &= 0xE7;
        autoaim_table_add(a0, -1);
        height_above_ground(&a0->unk_10, a0, &a0->unk_10);
        id = 0xFFFFFFFF;
        if (net_is_host_us[0] != 0) {
            id = net_next_object_id_us(3);
        }
        vehicle_class_register(3, vehicle_type3_reset, 0, 0, 0, 0, 0, 0);
        s3 = vehicle_create_us(3, a0, id, 0xE10, 0, 2.0f);
        p->unk_160 = s3;
        a0->unk_90 = s3;
        for (i = 0; i < 2; i++) {
            if (p->unk_70[i].unk_01 == 0) {
                joint_layer_hook(a0, i, &p->unk_70[i]);
            }
        }
        moby_set_state(a0, 1, -1);
        if (p->unk_16C == 0) {
            a0->unk_BC = 8;
        }
        break;
    case 1:
        if (net_is_host_us[0] != 0 && s3->unk_00 == 0xFFFFFFFF) {
            s3->unk_00 = net_next_object_id_us(3);
        }
        if (s3->unk_00 != 0xFFFFFFFF) {
            moby_set_state(a0, 2, -1);
        }
        break;
    case 2:
    case 5:
        if (a0->state == 2) {
            if (hero_local_index(s3->ratchet) >= 0) {
                moby_set_state(a0, 4, -1);
            } else {
                pl = s3->ratchet;
                if (pl != 0) {
                    s3->unk_250 = a0->unk_10;
                    s3->unk_260 = a0->unk_F0;
                    pl->vt->unk_34(pl, 0, 1, 0, 1);
                    moby_set_state(a0, 3, -1);
                }
            }
        }
        break;
    case 3:
        vec_move_towards(&a0->unk_10, s3->pos, 0.033333335f);
        angle_spring((u8 *)a0 + 0xF8, s3->rate, s3->direction, 0.025f, 0.15f, 0.0523598827f, 0);
        if (s3->ratchet == 0) {
            moby_set_state(a0, 2, -1);
        }
        s3->unk_250 = a0->unk_10;
        s3->unk_260 = a0->unk_F0;
        break;
    case 4:
        if (s3->o2D0->unk_BC != 10) {
            if (s3->ratchet == 0) {
                moby_set_state(a0, 2, -1);
            } else {
                vehicle_type3_aim_and_fire_us(a0);
                vehicle_type3_drive_us(a0);
                s3->unk_230 = a0->unk_10;
                s3->unk_240 = a0->unk_F0;
            }
        }
        break;
    case 6:
    case 7:
        break;
    }
    vehicle_spawn_smoke_us(s3, a0);
    draw_callback_add(vehicle_type3_draw_target, a0);
}
/* localdecomp:end func_L39_00532BD8 */
