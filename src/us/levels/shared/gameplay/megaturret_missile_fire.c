#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "structs/enemy.h"

#include "vu0.h"
#include "vu0.h"
extern u8 item_weapon_rows_us[];
extern void vec_set_length_us(void *, void *, f32);
extern void vec_scale_us(void *, void *, f32);
extern void moby_point_position_us(void *, s32, void *);
#include "vu0.h"
#include "vu0.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
extern struct DamageRecord *moby_damage_record_us(void *);

/* localdecomp:start func_L01_0032EFE8 */
#include "vu0.h"

extern s32 D_L01_001DFBC0_0032EFE8;
extern s32 D_L01_001DCF08_0032EFE8;
__asm__(".extern D_L01_001DCF08_0032EFE8, 4");
extern u8 D_L01_002C5640_0032EFE8[];
extern void func_L01_004C41E8_0032EFE8(void *, void *);
extern s32 func_L01_004A72A8_0032EFE8(s32, s32, void *, s32);
extern u8 *func_L01_003441D0_0032EFE8(void *, void *, u8, u8, u8, u8, u16, f32, f32, f32, f32, void *, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x4C];
    /* 0x4C */ f32 unk_4C;
} MegaturretMissileFireData;


typedef struct {
    /* 0x00 */ u8 pad_00[0x6C];
    /* 0x6C */ f32 unk_6C;
    /* 0x70 */ u8 pad_70[0x80];
} MegaturretMissileFireDataEntry;


/* Fires one missile once the fire delay has run out and the turn is nearly done, alternating
   between joint points 1 and 2. The turret is destroyed after its last missile. */
void megaturret_missile_fire_us(struct Moby *a0) {
    vu0_v4 axis, pos, dir, base, off;
    struct MegaturretMissileFireVars *v = a0->pvar;
    struct DamageRecord *t;
    struct Moby *m;
    MegaturretMissileFireData *r;

    if (D_L01_001DFBC0_0032EFE8 & 1) {
        moby_point_position_us(a0, 1, &base);
    } else {
        moby_point_position_us(a0, 2, &base);
    }
    func_L01_004C41E8_0032EFE8(&a0->position, &axis);
    if (v->unk_5C == 0.0f && v->unk_50 != 0 && v->damage != 0) {
        t = moby_damage_record_us(v->damage);
        *(vu0_q *)&pos = ((MegaturretMissileFireVarsDamage *)v->damage)->unk_10;
        if (t != 0) {
            vec_scale_us(&off, (u8 *)v->damage + 0xE0, t->aim_height);
            vec_add_ab(&pos, &pos, &off);
        }
        vec_sub_ab(&dir, &pos, &base);
        r = D_L01_002C5640_0032EFE8 + item_weapon_rows_us[0x15] * 0xF0;
        vec_set_length_us(&dir, &dir, r->unk_4C * 0.016666668f);
        func_L01_004A72A8_0032EFE8(0, 0, a0, 0x1367);
        m = func_L01_003441D0_0032EFE8(&base, &dir, 0x50, 0xC8, 1, 0, 0x10E, 2.0f, 15.0f, 0.5f,
                              ((MegaturretMissileFireDataEntry *)D_L01_002C5640_0032EFE8)[item_weapon_rows_us[0x15]].unk_6C, v->damage, 0, 0);
        if (m != 0) {
            m->parent = v->parent;
        }
        v->unk_40 = D_L01_001DCF08_0032EFE8;
        v->unk_44 = 6;
        if (--v->timer <= 0) {
            a0->state = 8;
        }
        v->unk_5C = 0.41666669f;
    }
}
/* localdecomp:end func_L01_0032EFE8 */
