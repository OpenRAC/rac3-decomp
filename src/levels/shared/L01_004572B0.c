#include "common.h"

typedef int u128_452E70 __attribute__((mode(TI)));
typedef struct Obj_452E70 {
    u8 pad0[16];
    u128_452E70 q10;
    u8 pad20[16];
    u8 b30;
    u8 b31;
    u16 h32;
    u8 pad34[4];
    unsigned long d38;
    u8 pad40[120];
    struct Obj_452E70 *pB8;
    u8 padBC[52];
    u128_452E70 qF0;
} Obj_452E70;
typedef struct { u8 pad[190]; u8 flags; } S452;
typedef struct {
    u8 pad0[0x10];
    f32 x;
    f32 y;
    u8 pad18[0xAA - 0x18];
    s16 h170;
    u8 padAC[0xF8 - 0xAC];
    f32 f248;
} M_453408;
typedef struct {
    u8 pad0[0x2F];
    u8 b47;
} V_453408;

typedef struct {
    u8 pad0[0x10];
    s16 n10;
    s16 n12;
    s16 n14;
    s16 n16;
    u8 pad18[4];
    s32 *list1C;
    s32 *list20;
    s32 *list24;
    s32 *list28;
} Rec_00456500;

/* localdecomp:start func_L01_004572B0 */
typedef struct { int reserved; int value; char remainder[0xA428]; } Record_2B4038;
extern Record_2B4038 D_L01_002D16D0[];
extern s32 D_L01_001D6780;
int func_L01_004572B0(char *entity, void (*callback)(Record_2B4038 *), int *out) {
    int tries, g, id, last;
    Record_2B4038 *rec;

    for (tries = 0; tries < 2; tries++) {
        g = D_L01_001D6780;
        id = D_L01_002D16D0[g].value;
        if (id == -1 || id == *(short *)(entity + 0xAA)) {
            *out = id != -1;
            D_L01_002D16D0[g].value = *(short *)(entity + 0xAA);
            D_L01_002D16D0[g] .reserved = (int)callback;
            D_L01_001D6780 = (D_L01_001D6780 + 1) % 2;
            return g;
        }
        D_L01_001D6780 = (g + 1) % 2;
    }
    rec = &D_L01_002D16D0[D_L01_001D6780];
    if (rec->reserved != 0)
        ((void (*)(Record_2B4038 *))rec->reserved)(rec);
    last = D_L01_001D6780;
    *out = 0;
    D_L01_002D16D0[last].value = *(short *)(entity + 0xAA);
    D_L01_002D16D0[last] .reserved = (int)callback;
    D_L01_001D6780 = (D_L01_001D6780 + 1) % 2;
    return last;
}
/* localdecomp:end func_L01_004572B0 */

/* localdecomp:start func_L01_00457410 */
s32 func_L01_00457410(s32 n) {
    s32 a = 16;
    if (n % a != 0) {
        n = ((s32)((f32)n / (f32)a) + 1) * a;
    }
    return n;
}
/* localdecomp:end func_L01_00457410 */

/* localdecomp:start func_L01_00457458 */
extern Record_2B4038 D_L01_002D16D0[];

/* from rac2-decomp's func_002B4038, renamed */
int func_L01_00457458(int value, int index) {
    return D_L01_002D16D0[index].value == value;
}
/* localdecomp:end func_L01_00457458 */

/* localdecomp:start func_L01_00457480 */
void *func_L01_00457480(int value, int index) {
    if (D_L01_002D16D0[index].value != value) {
        return 0;
    }
    return (u8 *)&D_L01_002D16D0[index] + 0x20;
}
/* localdecomp:end func_L01_00457480 */

/* localdecomp:start func_L01_004574B0 */
u8 *func_L01_004574B0(int key, int index)
{
    if (D_L01_002D16D0[index].value != key)
        return 0;
    return (u8 *)D_L01_002D16D0[index].remainder;
}
/* localdecomp:end func_L01_004574B0 */

/* localdecomp:start func_L01_004574E0 */
extern s32 D_L01_001D6780;

void func_L01_004574E0(void) {
    u8 *current = (u8 *)D_L01_002D16D0;
    u8 *end = current + 0x14860;

    D_L01_001D6780 = 0;
    do {
        *(s32 *)(current + 4) = -1;
        *(s32 *)current = 0;
        current += 0xA430;
    } while ((s32)current < (s32)end);
}
/* localdecomp:end func_L01_004574E0 */

/* localdecomp:start func_L01_00457528 */
extern s32 D_L01_001DFC70;
extern s32 D_L01_001D6788;
__asm__(".extern D_L01_001D6788, 4");
void func_L01_00457528(void) {
 s32 i=4;
 s32 *p=&D_L01_001DFC70;
 for(;i>=0;i--)*p--=0;
 D_L01_001D6788=0;
}
/* localdecomp:end func_L01_00457528 */

/* localdecomp:start func_L01_00457558 */
__asm__(".extern D_L01_001D678C, 4");
extern s32 D_L01_001D678C;
extern s32 D_L01_001DFC88;
void func_L01_00457558(void) {
    s32 i = 4;
    s32 *p = &D_L01_001DFC88;
    for (; i >= 0; i--) {
        *p-- = 0;
    }
    D_L01_001D678C = 0;
}
/* localdecomp:end func_L01_00457558 */

/* localdecomp:start func_L01_00457588 */
#include "vu0.h"
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);

void func_L01_00457588(u8 *a0, void *a1, vu0_v4 *a2, f32 f12) {
    vu0_v4 q;
    vu0_v4 t;
    V_453408 *v = func_00382348((M_453408 *)a0);

    if (v != 0) {
        func_0038CE20(&t, a0 + 0xE0, *(f32 *)((u8 *)v + 0x10));
        vec_add_ab(&q, a0 + 0x10, &t);
    } else {
        *(vu0_q *)&q = *(vu0_q *)(a0 + 0x10);
    }
    vec_sub_ba(a2, &q, a1);
    func_0038CF68(a2, a2, f12);
}
/* localdecomp:end func_L01_00457588 */

LINKER_REMNANT("asm/levels", func_L01_00457628);

/* localdecomp:start func_L01_00457638 */
#include "vu0.h"
void func_L01_00457638(u8 *obj, vu0_v4 *point, f32 x, f32 y, f32 z) {
    extern void func_0038D328(void *, void *);
    extern void func_0038D028(void *, void *, void *);
    extern void func_0038D640(void *, void *, void *);
    extern void func_003C48A8(void *, void *);
    vu0_v4 p;
    vu0_v4 before;
    vu0_v4 after;
    vu0_v4 delta;
    vu0_v4 matrix[4];
    vu0_v4 angles;
    vu0_v4 rotation[4];
    *(vu0_q *)&p = *(vu0_q *)point;
    func_0038D328(matrix, obj + 0xF0);
    func_0038D028(&before, &p, matrix);
    angles.x = x;
    angles.y = y;
    angles.z = z;
    func_0038D328(rotation, &angles);
    func_0038D640(matrix, matrix, rotation);
    func_0038D028(&after, &p, matrix);
    vec_sub_ba(&delta, &before, &after);
    vec_add_ab(obj + 0x10, obj + 0x10, &delta);
    func_003C48A8(matrix, obj + 0xF0);
}
/* localdecomp:end func_L01_00457638 */

LINKER_REMNANT("asm/levels", func_L01_00457730);
