#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_002F8AA8 (src/levels/shared/L01_002F7800.c). */
#include "common.h"

/* localdecomp:start func_L01_002F8AE0 */
#include "vu0.h"
typedef struct {
    u8 pad[0xAA];
    u16 f_AA;
} S_002F94F8_8AA8;
typedef struct {
    float scale;
    float f4;
    float f8;
    float pitch;
    float f;
    float speed;
    s32 bolts;
} BoltCoinKind;
extern const BoltCoinKind bolt_coin_kinds_us[];
extern vu0_v4 bolt_coin_spin_quats_us[][2];
extern u8 *moby_array_base_veldin_us;
extern s32 D_L01_001DFBC0_002F8AE0;
__asm__(".extern D_L01_001DFBC0_002F8AE0, 16");
void bolt_coin_update_pose_us(u8 *obj, vu0_q *out_pos, vu0_q *out_rot) {
    extern s32 func_L01_002F9520_002F8AE0(S_002F94F8_8AA8 *);
    extern void func_00388F50(void *, void *, void *);
    extern void moby_pin_apply(void *, void *, void *, void *, void *, void *);
    extern void func_003BEA80(void *, void *);
    extern void func_00389118(void *, void *, void *);
    extern s32 coll_sphere_push(void *, s32, void *, f32);
    extern void moby_set_state(void *, s32, s32);
    extern u8 *func_003BF7E8(void *);
    extern void func_003890D8(void *, void *);
    extern void func_003886E8(f32 *, f32 *, f32);
    vu0_v4 offset, position, rotation, direction, angles, parent_matrix;
    u8 *vars = *(u8 **)(obj + 0x68);
    s32 kind = func_L01_002F9520_002F8AE0((S_002F94F8_8AA8 *)obj);
    const BoltCoinKind *settings;
    func_00388F50(vars + 0x50, &bolt_coin_spin_quats_us[kind][vars[0x6D] & 1], vars + 0x50);
    func_00388F50(vars + 0x10, vars + 0x10, vars + 0x30);
    func_00388F50(&rotation, vars + 0x50, vars + 0x10);
    if (*(u8 **)(vars + 0x64)) {
        s32 detach;
        u8 *parent;
        qzero(&angles);
        moby_pin_apply(obj, *(u8 **)(vars + 0x64), vars, &angles, &position, &angles);
        func_003BEA80(&parent_matrix, &angles);
        func_00388F50(&rotation, &rotation, &parent_matrix);
        func_00389118(&direction, vars + 0x40, &parent_matrix);
        if (obj[0x20] == 3) {
            detach = 0;
            parent = *(u8 **)(vars + 0x64);
            if (parent == 0 || parent[0x20] == 0xFE || parent[0x20] == 0xFD) {
                detach = 1;
            } else if (((D_L01_001DFBC0_002F8AE0 + ((obj - moby_array_base_veldin_us) >> 8)) % 10) == 0) {
                detach = !coll_sphere_push(obj + 0x10, 0x22, obj, 0.25f);
            }
            if (detach) {
                u8 *p;
                moby_set_state(obj, 1, -1);
                qzero(vars + 0x20);
                *(f32 *)(vars + 0x2C) = 1.0f;
                p = func_003BF7E8(*(u8 **)(vars + 0x64));
                if (p) *(vu0_q *)(vars + 0x30) = *(vu0_q *)(p + 0x10);
                else qzero(vars + 0x30);
                *(s32 *)(vars + 0x64) = 0;
            }
        }
    } else {
        *(vu0_q *)&position = *(vu0_q *)vars;
        *(vu0_q *)&direction = *(vu0_q *)(vars + 0x40);
    }
    func_003890D8(&rotation, obj + 0xC0);
    kind = func_L01_002F9520_002F8AE0((S_002F94F8_8AA8 *)obj);
    settings = &bolt_coin_kinds_us[kind];
    func_003886E8((f32 *)(obj + 0x10), (f32 *)&direction, settings->f4);
    func_003886E8((f32 *)&offset, (f32 *)(obj + 0xC0), settings->f8);
    vec_add_ba(obj + 0x10, obj + 0x10, &offset);
    vec_add_ab(obj + 0x10, obj + 0x10, &position);
    if (out_pos) *out_pos = *(vu0_q *)&position;
    if (out_rot) *out_rot = *(vu0_q *)&rotation;
}
/* localdecomp:end func_L01_002F8AE0 */
