#include "common.h"

/* localdecomp:start func_L39_0059EEB8 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u128_t q;
} V_0059EEB8;
typedef struct {
    s16 h0;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 hA;
    s16 *buf;
    s32 used;
    char pad14[0x30 - 0x14];
} Slot_0059EEB8;
typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    V_0059EEB8 v10;
} Info_0059EEB8;
typedef struct {
    u8 pad0[0x1A];
    u16 h1A;
    u8 pad1C[4];
} Ent_0059EEB8;

extern s32 *D_00241120;
__asm__(".extern D_00241120, 16");
extern Slot_0059EEB8 D_L39_002668C0[];
extern Info_0059EEB8 D_L39_002667C0[];
extern Ent_0059EEB8 *D_L39_0024CA38[];
extern Ent_0059EEB8 *D_L39_0024C9E4;
__asm__(".extern D_L39_0024C9E4, 16");
extern s16 *func_003DE880(s16 *, s16 *, s32, void *);
extern s16 *func_003E10C0(s16 *, s16 *, s32, void *);
extern s16 *func_003D0880(s16 *, s16 *, s32, void *);

/* Lists the world pieces that point light idx reaches, for three kinds of piece, into the
   light's 0x400-byte buffer, recording each list's start and length in halfwords. With several
   players it also copies the first list's lighting value to the other players' tables. */
void func_L39_0059EEB8(s32 light_index)
{
    Slot_0059EEB8 *lists = &D_L39_002668C0[light_index];
    Info_0059EEB8 *light = &D_L39_002667C0[light_index];
    V_0059EEB8 v[1];
    V_0059EEB8 *pv;
    s16 *cursor;
    s16 *end;
    s32 i;
    s32 j;

    pv = &light->v10;
    v[0] = *pv;
    cursor = lists->buf;
    end = cursor + 0x200;
    if (cursor < end) {
        lists->h0 = 0;
        cursor = func_003DE880(cursor, end, light_index, &light->v10);
        lists->h2 = (cursor - lists->buf);
        if (*D_00241120 >= 2) {
            for (i = 1; i < *D_00241120; i++) {
                Ent_0059EEB8 *dst = D_L39_0024CA38[i];
                s16 *p = lists->buf + lists->h0;
                for (j = 0; j < lists->h2; j++) {
                    s16 k = *p++;
                    dst[k].h1A = D_L39_0024C9E4[k].h1A;
                }
            }
        }
        if (cursor < end) {
            lists->h4 = (cursor - lists->buf);
            cursor = func_003E10C0(cursor, end, light_index, &light->v10);
            lists->h6 = (cursor - lists->buf) - lists->h4;
            if (cursor < end) {
                lists->h8 = (cursor - lists->buf);
                cursor = func_003D0880(cursor, end, light_index, &light->v10);
                lists->hA = (cursor - lists->buf) - lists->h8;
            }
        }
    }
}
/* localdecomp:end func_L39_0059EEB8 */
