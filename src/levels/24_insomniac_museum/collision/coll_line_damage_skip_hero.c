#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_24.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));


/* localdecomp:start func_L24_003B8878 */
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;

typedef struct {
    Vec4 v;
    u8 *o;
    s32 pad14;
    u8 b18;
    u8 b19;
    u16 h1A;
    u8 pad1C[20];
} WhipDamageRecord;

extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern void vec_scale(f32 *, f32 *, f32);
extern void func_L24_0042D168(WhipDamageRecord *s, u8 *o, s32 a, Vec4 *v, f32 f);
extern s32 coll_line(s32 a, s32 b, s32 c, u8 *o, WhipDamageRecord *s);
extern u8 hero[];

/* Traces a line that damages what it meets, pushing along the moby's facing, with the hero's
   moby set to have no collision record for the duration. Returns what the line test returns. */
s32 coll_line_damage_skip_hero(u8 *moby, s32 from, s32 to, s32 damage_type, s32 a4, s32 a5, s32 coll_flags, f32 damage, f32 push) {
    Vec4 push_dir;
    WhipDamageRecord record;
    u8 *b;
    u8 *p;
    s32 hit;

    if (*(u16 *)(moby + 52) & 0x100) {
        push_dir.q = *(u128_t *)(moby + 192);
    } else {
        push_dir.f[0] = fast_cos(*(f32 *)(moby + 248));
        push_dir.f[1] = fast_sin(*(f32 *)(moby + 248));
        push_dir.f[2] = 0.0f;
    }
    vec_scale(push_dir.f, push_dir.f, push);
    push_dir.f[2] = 1.0f;
    push_dir.f[3] = 5627.9248046875f;
    func_L24_0042D168(&record, moby, damage_type, &push_dir, damage);
    b = hero;
    record.b18 = a4;
    record.b19 = a5;
    record.h1A = *(u16 *)(moby + 170);
    record.o = moby;
    *(s32 *)(*(u8 **)(b + 9664) + 152) = 0;
    hit = coll_line(from, to, coll_flags, moby, &record);
    p = *(u8 **)(b + 9664);
    *(s32 *)(p + 152) = *(s32 *)(*(u8 **)(p + 36) + 16);
    return hit;
}
/* localdecomp:end func_L24_003B8878 */
