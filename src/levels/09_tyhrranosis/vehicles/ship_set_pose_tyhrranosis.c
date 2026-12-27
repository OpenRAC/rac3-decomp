#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "vu0.h"
#include "structs/tyhrranosis_records.h"

/* localdecomp:start func_L09_004C6668 */

extern u8 D_0016C580[];
extern void mat3_from_euler_vu0(void *, void *);
extern void front_moby_wobble_init(void *, void *, void *, void *, void *, void *, void *, void *, void *, void *, void *);
extern void moby_update_bounds(void *);
extern void mat4_from_mat3(void *, void *);
extern s32 D_L09_001D98C0;
extern s32 D_001D9880;
extern s32 D_L09_001D9890;
extern s32 D_001D98A0;
extern s32 D_L09_001D98B0;
extern s32 D_L09_001D9870;
extern s32 D_L09_001D98D0;
extern f32 D_001D98E0;
extern u8 D_L09_00239C40[];

typedef struct {
    /* 0x000 */ vu0_q unk_00;
    /* 0x010 */ vu0_q unk_10;
    /* 0x020 */ vu0_q unk_20;
    /* 0x030 */ u8 pad_30[0x56];
    /* 0x086 */ s16 unk_86;
    /* 0x088 */ u8 pad_88[0x10];
    /* 0x098 */ s32 unk_98;
    /* 0x09C */ u8 pad_9C[0x54];
    /* 0x0F0 */ vu0_q unk_F0;
    /* 0x100 */ vu0_q position;
    /* 0x110 */ u8 pad_110[0x90];
    /* 0x1A0 */ s32 unk_1A0;
} Data;

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_q position;
} ShipSetPoseTyhrranosisData;


/* Moves the moby held in D_0016C580 to a position and yaw, rebuilds its matrix and bounds, and
   stores the three extra values and the position in that record. */
void ship_set_pose_tyhrranosis(u8 *position, f32 yaw, s32 a1, s32 a2, s32 a3) {
    vu0_q new_position;

    ((ShipSetPoseTyhrranosisData *)(*(u8 **)D_0016C580))->position = *(vu0_q *)position;
    ((struct ShipSetPoseTyhrranosisRecord *)*(u8 **)D_0016C580)->unk_F0.z = yaw;
    mat3_from_euler_vu0(*(u8 **)D_0016C580 + 0xC0, *(u8 **)D_0016C580 + 0xF0);
    D_001D98E0 = ((struct ShipSetPoseTyhrranosisRecord *)*(u8 **)D_0016C580)->unk_10.z;
    front_moby_wobble_init(*(u8 **)D_0016C580, D_L09_00239C40, 0, 0, &D_001D98A0, &D_L09_001D98B0,
                  &D_L09_001D9870, &D_L09_001D98D0, &D_L09_001D98C0, &D_001D9880, &D_L09_001D9890);
    moby_update_bounds(*(u8 **)D_0016C580);
    mat4_from_mat3(D_0016C580 + 0xD0, *(u8 **)D_0016C580 + 0xC0);
    new_position = ((ShipSetPoseTyhrranosisData *)(*(u8 **)D_0016C580))->position;
    ((struct ShipSetPoseTyhrranosisRecord *)D_0016C580)->unk_48 = a3;
    ((struct ShipSetPoseTyhrranosisRecord *)D_0016C580)->unk_40 = a1;
    ((struct ShipSetPoseTyhrranosisRecord *)D_0016C580)->unk_44 = a2;
    ((Data *)D_0016C580)->position = new_position;
}
/* localdecomp:end func_L09_004C6668 */
