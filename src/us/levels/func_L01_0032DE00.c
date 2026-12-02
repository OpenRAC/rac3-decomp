/* NTSC-U counterpart of func_L01_0032E2D0 (src/levels/shared/L01_0032C6B8.c). */
#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L01_0032DE00 */
typedef struct {
    vu0_v4 from, to, velocity;
    u8 *hit;
    s32 *info;
    s32 kind;
    f32 radius, step, scale;
    s32 zero48, zero4c, enabled;
    u8 *surface;
    s32 enabled58;
    f32 skin;
} Query_0032E2D0;

extern s32 D_L01_001DCE8C;
__asm__(".extern D_L01_001DCE8C, 16");
extern f32 D_L01_001DCEF0;
__asm__(".extern D_L01_001DCEF0, 4");
extern f32 D_L01_001DCEF8;
__asm__(".extern D_L01_001DCEF8, 4");
extern void *D_L01_001E1110;
__asm__(".extern D_L01_001E1110, 4");
extern void *D_L01_001E1118_0032DE00;
__asm__(".extern D_L01_001E1118_0032DE00, 16");
extern u8 D_L01_00278990[];
extern u8 *D_L01_002783D0[];
extern f32 D_L01_00278560[][3];
extern u8 *D_L01_001DB02C;
extern s32 D_L01_001D673C_0032DE00, D_L01_001D6740_0032DE00;
__asm__(".extern D_L01_001D673C_0032DE00, 16");
__asm__(".extern D_L01_001D6740_0032DE00, 16");
extern u8 *D_L01_001EEB00[];
extern vu0_v4 D_001A4C60;
extern s32 D_001A71A4[];

extern void func_L01_004C41E8(void *, void *);
extern void func_00388830(void *, void *, f32);
extern void func_00388758(void *, void *, void *);
extern f32 func_00388730(void *, void *);
extern f32 func_00388978(f32);
extern f32 func_00388960(f32);
extern void func_003886E8(void *, void *, f32);
extern void func_003890D8(void *, void *);
extern void func_00388EB8(void *, void *, void *);
extern void func_L01_004C4AD8(s32, void *, s32);
extern void func_L01_004C4190(void *, void *, f32);
extern s32 func_L01_004C42C0(Query_0032E2D0 *, s32);
extern s32 func_L01_004C7670(void);
extern void func_L01_004C6EC8(void *, void *);
extern s32 func_L01_004C73B0(void *);
extern void func_L01_004C2BF8(void *, void *, s32, f32, f32, f32, f32);
extern u8 *func_L01_00301508(void *, s32, f32, f32);
extern s32 func_L01_004C7180(void *, void *);
extern void func_L01_0032F658(void);
extern s32 func_L01_004A72A8(s32, s32, void *, s32);
extern void func_L01_00441E00(void *, s32, s32, s32, s32);
extern void func_L01_004C4AB8(s32);
extern void func_00388E78(void *, void *);
extern void func_003888F0(void *, void *, void *);
extern void func_003888C8(void *, void *, void *);
extern f32 func_L01_00436500(void *);
extern void func_L01_0032ECC0(void *);
extern s32 func_L01_004C4A18(void *, s32, f32, f32, f32);
extern f32 func_L01_0040C040(void *, void *);
extern s32 func_003883C8(void *);
extern s32 func_003CF790(void *, s32, void *, s32, f32);
extern s32 func_0037E208(s32, s32);
extern void func_L01_00441FB8(void *, s32, s32);
extern void func_L01_0032EFE8(void *);
extern void func_L01_0032EEE8(void *);
extern s32 func_L01_004C4548(void *, s32);
extern void func_L01_0032EA90(void *);
extern void func_L01_0032EB28(void *);
extern void func_L01_004488B8(void *, void *, s32, f32, f32);
extern void func_L01_004C45F8(s32);
extern void func_L01_004C71F8(void *, s32);
extern void func_003BD360(void *);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_L01_00407010(void *, void *, void *, void *, void *, s32, s32, s32, u32, u32);
extern void func_0037E2F0(void *, f32, f32);
extern f32 func_003BE7F0(void *, s32, s32, f32);
extern s32 func_L01_0032E950(void *, void *, void *, f32);
extern void func_L01_0032F208(void *);
extern s32 func_00388398(u8 *);
extern void func_L01_0032EBE0(void *);
extern void func_L01_0032EC40(void *);
extern void func_L01_004026A0(void (*)(void *), void *);
extern void func_L01_0032F678(void *);

typedef struct { u8 pad[0x100]; s32 slot[16]; } Tbl_0032E2D0;
extern Tbl_0032E2D0 D_L01_00278A10_0032DE00;
typedef struct { u8 pad0[0x80]; vu0_v4 pos; u8 pad90[0x368 - 0x90]; s16 h368; u8 pad36a[0x25C0 - 0x36A]; u8 *moby; } Hero_0032E2D0;
extern Hero_0032E2D0 D_001A4BE0_0032DE00;
static __inline__ void copy3_0032E2D0(f32 *d, f32 *s) {
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}
void func_L01_0032DE00(u8 *m) {
    u8 *p = *(u8 **)(m + 0x68);
    vu0_v4 old_position;
    s32 info[2];
    vu0_v4 direction, forward, quaternion, axis, rotation[3];
    Query_0032E2D0 query;
    vu0_v4 delta, inverse[4];
    s32 collision, c, idx, n, found;
    f32 angle;
    u8 *o;
    u8 **it;

    switch (m[0x20]) {
    case 0:
        m[0x20] = 1;
        {
            s32 id = D_L01_001DCE8C;
            *(s32 *)(p + 0x6C) = id;
            D_L01_001DCE8C = (id + 1) % 100;
        }
        *(s16 *)(p + 0x90) = 180;
        *(s32 *)(m + 0x98) = 0;
    case 1:
        func_L01_004C41E8(m + 0x10, &direction);
        func_00388830(&forward, m + 0xE0, 1.0f);
        func_00388758(&axis, &forward, &direction);
        angle = func_00388730(&forward, &direction) * 0.5f;
        func_003886E8(&quaternion, &axis, func_00388978(angle));
        quaternion.w = func_00388960(angle);
        func_003890D8(&quaternion, rotation);
        func_00388EB8(m + 0xC0, rotation, m + 0xC0);
        old_position = *(vu0_v4 *)(m + 0x10);
        vec_add_ba(m + 0x10, m + 0x10, p);
        func_L01_004C4AD8(*(s8 *)(p + 0x4F), p, 0);
        func_L01_004C4190(m + 0x10, p, D_L01_001DCEF0 * 0.000277777785f);
        info[0] = 0;
        info[1] = 0xC5A;
        query.from = old_position;
        query.to = *(vu0_v4 *)(m + 0x10);
        query.velocity = *(vu0_v4 *)p;
        query.info = info;
        query.radius = 0.13f;
        query.step = D_L01_001DCEF8;
        query.scale = 0.5555556f;
        query.skin = 0.0962f;
        query.hit = m;
        query.kind = 2;
        query.zero48 = 0;
        query.zero4c = 0;
        query.enabled = 1;
        query.enabled58 = 1;
        collision = func_L01_004C42C0(&query, -1);
        *(vu0_v4 *)(m + 0x10) = query.to;
        *(vu0_v4 *)p = query.velocity;
        if (func_L01_004C7670() != 0) {
            func_L01_004C6EC8(m + 0x10, m + 0x10);
        }
        if (collision != 2) {
            break;
        }
        if (query.hit == 0 || (*(s16 *)(query.hit + 0xAA) != 0xCB && *(s16 *)(query.hit + 0xAA) != 0x1366 &&
                               *(s16 *)(query.hit + 0xAA) != 0x1367)) {
            u8 *hit;
            qzero(p);
            hit = query.hit;
            *(u8 **)(p + 0x70) = hit;
            if (hit != 0) {
                *(f32 *)(p + 0x74) = *(f32 *)(hit + 0x10);
                *(f32 *)(p + 0x78) = *(f32 *)(hit + 0x14);
                *(f32 *)(p + 0x7C) = *(f32 *)(hit + 0x18);
            }
            c = func_L01_004C73B0(query.surface);
            if (c == collision) {
                *(f32 *)(p + 8) = -0.0250000022f;
                m[0x20] = 7;
                if (query.surface == 0) {
                    u8 *effect;
                    func_L01_004C2BF8(D_L01_001E1110, D_L01_001E1118_0032DE00, 1, *(f32 *)(m + 0x10), *(f32 *)(m + 0x14), 0.5f, -0.35f);
                    effect = func_L01_00301508(m + 0x10, 3, 2.0f, 1.025f);
                    if (effect != 0) {
                        effect[0x23] = 0x70;
                    }
                }
            } else if (c == 1) {
                m[0x20] = 8;
            } else {
                *(s8 *)(p + 0x4E) = func_L01_004C7180(&D_L01_00278A10_0032DE00, m);
                func_L01_0032F658();
                if (D_L01_00278A10_0032DE00.slot[*(s8 *)(p + 0x4E)] != 0) {
                    m[0x20] = 2;
                    func_L01_004A72A8(1, 0, m, 0x1367);
                    func_L01_00441E00(m, 1, 0, 0, 0);
                } else {
                    m[0x20] = 6;
                }
            }
            func_L01_004C4AB8(*(s8 *)(p + 0x4F));
            D_L01_002783D0[*(s32 *)(p + 0x6C)] = D_L01_001DB02C;
            if (D_L01_001DB02C != 0) {
                vec_sub_ab(&delta, m + 0x10, D_L01_001DB02C + 0x10);
                func_00388E78(inverse, D_L01_002783D0[*(s32 *)(p + 0x6C)] + 0xC0);
                func_003888F0(&delta, &delta, inverse);
                copy3_0032E2D0(D_L01_00278560[*(s32 *)(p + 0x6C)], (f32 *)&delta);
            }
            *(s32 *)(m + 0x98) = *(s32 *)(*(u8 **)(m + 0x24) + 0x10);
        } else {
            func_003886E8(p, p, 1.1f);
        }
        break;
    case 2:
        if (6.5f <= func_L01_00436500(m)) {
            func_L01_00441E00(m, 2, 0, 0, 0);
            m[0x20] = 3;
        }
        break;
    case 3:
        func_L01_0032ECC0(m);
        o = *(u8 **)(p + 0x70);
        if (o != 0) {
            if (o[0x20] == 0xFE) {
                *(s32 *)(m + 0x98) = 0;
                *(s8 *)(p + 0x4F) = func_L01_004C4A18(m, 0, 1.0f, 1.0f, 1.0f);
                m[0x20] = 1;
                *(s32 *)(p + 0x70) = 0;
            } else if (o[0x20] == 0xFD) {
                *(s32 *)(m + 0x98) = 0;
                *(s8 *)(p + 0x4F) = func_L01_004C4A18(m, 0, 1.0f, 1.0f, 1.0f);
                m[0x20] = 1;
                *(s32 *)(p + 0x70) = 0;
            }
        }
        if (D_001A4BE0_0032DE00.h368 == 0 && D_L01_001D673C_0032DE00 == 0 && D_L01_001D6740_0032DE00 == 0) {
            if (400.0f < func_L01_0040C040(&D_001A4BE0_0032DE00.pos, m + 0x10) && func_003883C8(p + 0x90) != 0) {
                s32 j;
                found = 0;
                n = func_003CF790(&D_001A4BE0_0032DE00.pos, 1, D_001A4BE0_0032DE00.moby, 0, 20.0f);
                for (j = 0; j < n; j++) {
                    o = D_L01_001EEB00[j];
                    if (o != 0 && *(u8 **)(o + 0x24) != 0 && (*(u8 **)(o + 0x24))[0x46] == 5) {
                        found = 1;
                    }
                }
                if (found != 0) {
                    *(s16 *)(p + 0x90) = func_0037E208(180, 240);
                    func_L01_00441FB8(m, 10, -1);
                }
            }
        }
        break;
    case 4:
        func_L01_0032EEE8(m);
        func_L01_0032EFE8(m);
        o = *(u8 **)(p + 0x70);
        if (o != 0) {
            if (o[0x20] == 0xFE) {
                *(s32 *)(m + 0x98) = 0;
                *(s8 *)(p + 0x4F) = func_L01_004C4A18(m, 0, 1.0f, 1.0f, 1.0f);
                m[0x20] = 1;
                *(s32 *)(p + 0x70) = 0;
            } else if (o[0x20] == 0xFD) {
                *(s32 *)(m + 0x98) = 0;
                *(s8 *)(p + 0x4F) = func_L01_004C4A18(m, 0, 1.0f, 1.0f, 1.0f);
                m[0x20] = 1;
                *(s32 *)(p + 0x70) = 0;
            }
        }
        break;
    case 5:
        if (func_L01_00436500(m) <= 1.0f) {
            func_L01_00441E00(m, 0, 0, 0, 0);
            *(f32 *)(m + 0x48) = 1.0f;
            m[0x20] = 6;
        }
        break;
    case 6:
        if (D_L01_00278A10_0032DE00.slot[*(s8 *)(p + 0x4E)] != 0) {
            m[0x20] = 2;
            func_L01_004A72A8(1, 0, m, 0x1367);
            func_L01_00441E00(m, 1, 0, 0, 0);
            *(s32 *)(p + 0x48) = func_L01_004C4548(m, 0);
        }
        break;
    case 7:
        func_L01_0032EA90(m);
        func_L01_0032EB28(m);
        break;
    case 8:
        func_L01_004A72A8(3, 0, m, 0x1367);
        func_L01_004488B8(m, m + 0x10, -1, 0.5f, 13.0f);
        m[0x20] = 9;
        *(u16 *)(m + 0x34) = *(u16 *)(m + 0x34) | 0x41;
        break;
    case 9:
        if (*(s32 *)(p + 0x48) != -1) {
            func_L01_004C45F8(*(s32 *)(p + 0x48));
        }
        if (*(s8 *)(p + 0x4E) != -1) {
            func_L01_004C71F8(&D_L01_00278A10_0032DE00, *(s8 *)(p + 0x4E));
        }
        func_003BD360(m);
        return;
    case 11:
        if (*(s16 *)(p + 0x9E) == 2) {
            func_L01_00441FB8(m, 3, -1);
            break;
        }
        if ((*(unsigned long *)(p + 0x98) & 0xFFFFFFFF00000000UL) == 0x0001002800000000UL) {
            func_0039FE80(5, 0, m);
        }
        func_L01_00407010(m, p + 0x9C, p + 0x9E, p + 0x80, m + 0xF0, 2, 3, 45, 0xFF8040, 0x8F1010);
        break;
    case 10:
        func_0037E2F0(&delta, 3.0f, 6.5f);
        vec_add_ab(&delta, &delta, &D_001A4C60);
        if (delta.z < D_001A4C60.z) {
            delta.z = D_001A4C60.z;
        }
        delta.z = func_003BE7F0(&delta, 0, 0, 0.5f) + 1.0f;
        if (func_L01_0032E950(p + 0x80, &delta, m, 10.0f) != 0 &&
            400.0f < func_L01_0040C040(&D_001A4C60, m + 0x10) && func_L01_004C7670() == 0) {
            func_L01_00441FB8(m, 11, -1);
            func_0039FE80(5, 0, m);
            *(s16 *)(p + 0x9E) = 0;
            *(s16 *)(p + 0x9C) = 45;
            break;
        }
        func_L01_00441FB8(m, 3, -1);
        break;
    case 12:
        break;
    default:
        break;
    }
    if (m[0x20] >= 2 && D_L01_002783D0[*(s32 *)(p + 0x6C)] != 0) {
        copy3_0032E2D0((f32 *)&direction, D_L01_00278560[*(s32 *)(p + 0x6C)]);
        direction.w = 0.0f;
        func_003888C8(&direction, &direction, D_L01_002783D0[*(s32 *)(p + 0x6C)] + 0xC0);
        vec_add_ab(m + 0x10, D_L01_002783D0[*(s32 *)(p + 0x6C)] + 0x10, &direction);
    }
    if (m[0x20] == 3 || m[0x20] == 4) {
        func_L01_0032F208(m);
    }
    func_L01_0040BB20(p + 0x5C);
    if (func_00388398(p + 0x40) != 0 || D_001A71A4[0] == 0x74) {
        if (m[0x20] != 9) {
            m[0x20] = 8;
        }
    }
    if (m[0x20] == 3 || m[0x20] == 4) {
        func_L01_0032EBE0(m);
        if (D_L01_00278A10_0032DE00.slot[*(s8 *)(p + 0x4E)] == 0) {
            func_L01_00441E00(m, 1, 9, 0, 0);
            m[0x20] = 5;
            *(f32 *)(m + 0x48) = -1.0f;
            func_L01_004C45F8(*(s32 *)(p + 0x48));
            *(s32 *)(p + 0x48) = -1;
            *(s16 *)(p + 0x4C) = 1;
            *(s32 *)(p + 0x50) = 0;
            *(s32 *)(p + 0x44) = 0;
            *(s32 *)(p + 0x64) = 0;
            *(vu0_v4 *)(p + 0x30) = *(vu0_v4 *)(p + 0x10);
            *(vu0_v4 *)(p + 0x20) = *(vu0_v4 *)(p + 0x10);
        }
    }
    if (m[0x20] < 8 && *(u8 **)(p + 0x70) != 0) {
        if (*(s32 *)(*(u8 **)(p + 0x70) + 0x24) != 0) {
            func_L01_0032EC40(m);
        } else {
            *(s32 *)(p + 0x70) = 0;
        }
    }
    func_L01_004026A0(func_L01_0032F678, m);
}
/* localdecomp:end func_L01_0032DE00 */
