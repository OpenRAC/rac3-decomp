#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
/* NTSC-U counterpart of func_L01_00348A98 (src/levels/shared/L01_00348620.c). */
#include "common.h"
typedef struct {
    s32 unk0;
    s32 offset;
} Info;


/* localdecomp:start func_L01_00348120 */
#include "vu0.h"
typedef struct { vu0_q a, b; vu0_v4 c; vu0_q d, e; s16 active, timer; f32 u, v, inv; } Row_00348A98;
extern s32 hero_state_us[];
extern s32 level_custom_gravity_us;
extern s32 flux_sprite_start_size_max;
__asm__(".extern D_L01_001DD3AC, 4");
static __inline__ void qcopy_00348A98(void *dst, void *src) {
    *(vu0_q *)dst = *(vu0_q *)src;
}
void flux_trail_tube_add(u8 *m) {
    extern char *entity_slot_data(s32, s32);
    extern Info *entity_slot_header(s32, s32);
    extern void func_00388830(void *, void *, f32);
    extern void func_003BFC18(void *, f32 *, s32);
    extern void func_00388758(void *, void *, void *);
    vu0_v4 a, b, c;
    u8 *p = *(u8 **)(m + 0x68);
    Row_00348A98 *rows;
    if (hero_state_us[0] == 29) return;
    rows = (Row_00348A98 *)(entity_slot_data(0xC04, *(s16 *)(p + 0x1A)) + entity_slot_header(0xC04, *(s16 *)(p + 0x1A))->unk0);
    func_00388830(&a, p, 1.0f);
    *(vu0_q *)&b = 0;
    b.z = 1.0f; b.w = 1.0f;
    if (level_custom_gravity_us) func_003BFC18(m + 0x10, &b.x, 1);
    func_00388758(&c, &a, &b);
    func_00388830(&c, &c, 1.0f);
    func_00388758(&rows[*(s16 *)(p + 0x18)].e, &c, &a);
    rows[*(s16 *)(p + 0x18)].d = *(vu0_q *)&a;
    rows[*(s16 *)(p + 0x18)].a = *(vu0_q *)(m + 0x10);
    vec_add_ab(&rows[*(s16 *)(p + 0x18)].b, m + 0x10, p);
    qcopy_00348A98(&rows[*(s16 *)(p + 0x18)].c, &rows[*(s16 *)(p + 0x18)].b);
    rows[*(s16 *)(p + 0x18)].timer = (flux_sprite_start_size_max);
    rows[*(s16 *)(p + 0x18)].inv = 1.0f / rows[*(s16 *)(p + 0x18)].timer;
    rows[*(s16 *)(p + 0x18)].u = 0;
    rows[*(s16 *)(p + 0x18)].v = 0;
    rows[*(s16 *)(p + 0x18)].active = 1;
}
/* localdecomp:end func_L01_00348120 */
