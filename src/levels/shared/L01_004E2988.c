#include "common.h"

typedef struct {
    u8 pad0[6];
    s16 h6;
} S_4DBFE8_Ent;
typedef struct {
    u8 pad0[0x10];
    u8 b10;
    u8 pad11[2];
    u8 b13;
    u8 pad14[8];
    S_4DBFE8_Ent *entries[1];
} S_4DBFE8_Hdr;
typedef struct {
    u8 pad0[8];
    u8 b8;
    u8 pad9[0x3F];
    S_4DBFE8_Hdr *hdrs[1];
} S_4DBFE8_Tbl;
typedef struct {
    u8 pad0[0x24];
    S_4DBFE8_Tbl *tbl;
} S_4DBFE8_Obj;
typedef struct { u8 pad[0xB0]; } S_4DC790;
typedef struct {
    u8 pad0[4688];
    s32 f1250;
    u8 pad1254[36];
    s32 f1278;
    u8 pad127C[4932];
    s32 f25C0;
} G_4DD4B0;
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad[8944];
    u128_t q[8];
    s32 i[8];
    f32 a[8];
    f32 b[8];
    s16 count;
} S_4DF808;
typedef int s128 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[128];
    s128 v128;
    s128 v144;
    u8 pad160[336];
    s16 h496;
    u8 pad498[126];
    f32 f624;
    f32 f628;
    u8 pad632[12];
    f32 f644;
    u8 pad648[9016];
    u8 *obj;
    u8 pad9668[8];
    s32 w9676;
} S_001A4BE0;
typedef struct {
    u8 p0[0x10];
    u128_t q10;
    u8 p20[0x98 - 0x20];
    s32 f98;
    u8 p9C[0xA8 - 0x9C];
    u8 bA8;
    u8 pA9[0xC0 - 0xA9];
    u8 fC0[0x30];
    u128_t qF0;
} Obj_4E09A8;
typedef struct {
    u8 p0[0x80];
    u128_t q80;
    u128_t q90;
    u8 pA0[0x1F0 - 0xA0];
    s16 h1F0;
    u8 p1F2[0x270 - 0x1F2];
    f32 f270;
    f32 f274;
    u8 p278[0x284 - 0x278];
    f32 f284;
    u8 p288[0x25C0 - 0x288];
    Obj_4E09A8 *f25C0;
    s32 f25C4;
    u8 p25C8[0x25E5 - 0x25C8];
    u8 b25E5;
} S_4E09A8;
typedef struct {
    u8 pad0[8800];
    f32 x2260;
    f32 x2264;
} S_004E1168;
typedef unsigned long u64l;
typedef struct {
    u64l a;
    u64l b;
    u64l c;
    u64l d;
} E_4E1758;
typedef struct {
    s16 h0;
    s16 h2;
    s16 h4;
    s16 h6;
    s16 h8;
    s16 hA;
    s16 hC;
    s16 hE;
    u64l x10;
    u64l data[1];
} H_4E1758;
typedef struct { u8 pad[164]; f32 a; f32 b; } S_004E25C8;
typedef struct { u8 pad[340]; f32 a; f32 b; } S_004E25E0;
typedef struct { u8 pad[516]; f32 a; f32 b; } S_004E25F8;
typedef struct { u8 pad[692]; f32 a; f32 b; } S_004E2610;

typedef struct {
    u8 p0[0x1B8];
    s32 f1B8;
    u8 p1BC[0xC0C - 0x1BC];
    s32 fC0C;
    u8 pC10[0x147F - 0xC10];
    u8 b147F;
    u8 p1480[0x25C0 - 0x1480];
    u8 *f25C0;
    s32 f25C4;
} S_004E1218;

typedef struct {
    u8 p0[0x600];
    s32 f600;
    u8 p604[0x650 - 0x604];
    f32 f650;
    u8 p654[0x65C - 0x654];
    s16 h65C;
    u8 p65E[0x25C0 - 0x65E];
    u8 *f25C0;
    s32 f25C4;
} S_4E2E30;

typedef struct {
    u8 pad0[0x80];
    f32 x;
    f32 y;
    u8 pad88[0x10];
    f32 angle;
    u8 pad9C[0x350 - 0x9C];
    f32 z;
    u8 pad354[0x9C8 - 0x354];
    u16 counter;
} G_004E5840;

typedef struct {
    u8 pad0[0x80];
    f32 x;
    f32 y;
    u8 pad88[0x110 - 0x88];
    f32 vx;
    f32 vy;
    u8 pad118[0x350 - 0x118];
    f32 z;
    u8 pad354[0x9C6 - 0x354];
    s16 counter;
    u8 pad9C8[0x2848 - 0x9C8];
    f32 water_depth;
} Emit_004E5A20;

/* declared by functions of L01_004DF428.c, which this file was cut from */
extern void func_0038CD28(s32, S_4DBFE8_Ent *, s32);
typedef struct {
    u8 pad0[0x24];
    s32 fire_sequence;
    u8 pad28[0xF0 - 0x28];
} GunRow_4DFDB0;
extern G_4DD4B0 D_001A4BE0;
extern u8 D_001425C0[];
extern GunRow_4DFDB0 D_L01_002C5600[];
extern s32 func_L01_004E9238(s32 slot);
extern s32 D_001A71A0[];
extern S_4DC790 D_L01_002F4540[];
typedef int u128_4E0618 __attribute__((mode(TI)));
typedef struct {
    u8 joint;
    u8 active;
    u8 pad2;
    u8 set;
    u8 pad4[0xC - 4];
    f32 amount;
    u128_4E0618 a;
    u128_4E0618 b;
    u128_4E0618 c;
} Lid_4E0618;
typedef struct {
    u8 pad0[0x43];
    u8 seq;
} Moby_4E0618;
extern void func_L01_0043A430(Moby_4E0618 *moby, s32 joint, Lid_4E0618 *lid);
extern u8 D_001D5470;
extern s32 D_L01_001DFB40;
extern f32 D_L01_001DBD3C __attribute__((section(".sdata")));
extern f32 func_003C4138(f32 *, f32, f32);
extern s32 func_0038CB00(void *);
extern f32 func_0038D0B0(f32);
extern s32 func_00382498(s32, s32);
extern void func_L01_004E3268(void);
extern void func_0038CC88(void *dst, void *src, s32 n);

/* localdecomp:start func_L01_004E2988 */
#include "vu0.h"
typedef struct { u8 pad[0x20E]; s16 mode; u8 pad210[0x1A28-0x210]; f32 phase; } Hero_004E2988;
extern G_4DD4B0 D_001A4BE0;
extern Lid_4E0618 D_L01_001E1420[] __attribute__((section(".sdata")));
extern Lid_4E0618 D_L01_001E1460[] __attribute__((section(".sdata")));
extern u8 D_001D5470;
extern f32 D_L01_001DBD3C __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DBD3C, 4");
extern s32 D_L01_001DBFA8;
__asm__(".extern D_L01_001DBFA8, 4");
extern s32 D_L01_001DBFAC;
__asm__(".extern D_L01_001DBFAC, 4");
extern s32 D_L01_001DBFB0;
__asm__(".extern D_L01_001DBFB0, 4");
extern s32 D_L01_001DBFB4;
__asm__(".extern D_L01_001DBFB4, 4");
extern s32 D_L01_001DBFB8;
__asm__(".extern D_L01_001DBFB8, 4");
extern s32 D_L01_001DBFBC;
__asm__(".extern D_L01_001DBFBC, 4");
extern s32 D_L01_001DBFC0;
__asm__(".extern D_L01_001DBFC0, 4");
extern s32 D_L01_001DBFC4;
__asm__(".extern D_L01_001DBFC4, 4");
/* Per-frame effects for one of the hero's mobys, by class: pulses its color toward
   red-green-blue targets (tuned values while the hero halfword +0x20E is set), queues a small
   glow at one of its points for some classes, and with the big Clank cheat on hooks a joint
   layer once and sets its scale. */
void func_L01_004E2988(u8 *moby) {
    extern void func_L01_004E27A8(u8 *,s32,s32,s32,s32,s32,s32,s32,s32);
    extern void func_003C2F58(u8 *,s32,u128_t *);
    extern f32 func_0038DAB8(f32,f32);
    extern f32 func_0038D0B0(f32);
    extern void func_L01_004E35D0(u128_t *,s32,f32,f32);
    extern void func_L01_0043A430(Moby_4E0618 *,s32,Lid_4E0618 *);
    union { u128_t q; f32 f[4]; } point;
    Lid_4E0618 *layer;
    s32 class_id;
    *(u16 *)(moby+0x34) |= 0x10;
    if ((*(Hero_004E2988 *)&D_001A4BE0).mode) {
        func_L01_004E27A8(moby,D_L01_001DBFAC,D_L01_001DBFB0,D_L01_001DBFB4,D_L01_001DBFB8,D_L01_001DBFBC,D_L01_001DBFC0,D_L01_001DBFC4,D_L01_001DBFA8);
    } else {
        func_L01_004E27A8(moby,0x38,0x88,0x40,0x80,0x18,0x3C,0x18,0x64);
    }
    if (*(s16 *)(moby+0xAA)==0x1159 || *(s16 *)(moby+0xAA)==0x19C9) {
        func_003C2F58(moby,6,&point.q);
        if (fabs_asm(*(f32 *)(moby+0x18)-point.f[2])>2.0f) {
            func_L01_004E35D0(&point.q,0x200000C0,0.25f,0.15f);
        }
    } else if (*(s16 *)(moby+0xAA)==0x57) {
        func_003C2F58(moby,7,&point.q);
        (*(Hero_004E2988 *)&D_001A4BE0).phase=func_0038DAB8((*(Hero_004E2988 *)&D_001A4BE0).phase,0.0802851543f);
        func_L01_004E35D0(&point.q,(((s32)((func_0038D0B0((*(Hero_004E2988 *)&D_001A4BE0).phase)*0.5f+0.5f)*13.0f)+0x17)<<24)|0xC0,0.04f,0.07f);
    } else if (*(s16 *)(moby+0xAA)==10 || *(s16 *)(moby+0xAA)==0x1F6B) {
        func_003C2F58(moby,1,&point.q);
        (*(Hero_004E2988 *)&D_001A4BE0).phase=func_0038DAB8((*(Hero_004E2988 *)&D_001A4BE0).phase,0.0802851543f);
        func_L01_004E35D0(&point.q,(((s32)((func_0038D0B0((*(Hero_004E2988 *)&D_001A4BE0).phase)*0.5f+0.5f)*13.0f)+0x17)<<24)|0xC0,0.04f,0.07f);
    }
    class_id=*(s16 *)(moby+0xAA);
    layer=D_L01_001E1420;
    if (class_id==0x27D) layer=D_L01_001E1460;
    if (D_001D5470 && !layer->active) {
        if (class_id==0x27D) {
            func_L01_0043A430((Moby_4E0618 *)moby,1,layer);
        } else {
            func_L01_0043A430((Moby_4E0618 *)moby,class_id==0x57 ? 5:2,layer);
        }
        { f32 angle = D_L01_001DBD3C;
        ((f32 *)&layer->b)[0]=angle;
        ((f32 *)&layer->b)[1]=angle;
        ((f32 *)&layer->b)[2]=angle; }
    }
}
/* localdecomp:end func_L01_004E2988 */

/* localdecomp:start func_L01_004E2C48 */
typedef struct {
    u8 pad0[0x1B8]; s32 timer;
    u8 pad1BC[0x1200 - 0x1BC]; u8 *attachment;
    u8 pad1204[0x1228 - 0x1204]; s32 weapon;
    u8 pad122C[0x25C0 - 0x122C]; u8 *moby; s32 state;
    u8 pad25C8[0x2818 - 0x25C8]; unsigned long saved_color; s32 flashing;
} Hero_004E2C48;
typedef struct {
    u8 b0; u8 level;
    u8 pad2[0xF0 - 2];
} Gun_004E2C48;
extern G_4DD4B0 D_001A4BE0;

/* While in states 0x82, 0xB1 or 0x84, for the first 25 frames, flashes the hero's body moby
   black with a light blue tick every fourth frame and copies the color to the item mobys;
   afterwards restores the saved color. Then, if the held item's weapon row has a nonzero level,
   calls a hook that is empty here. */
void func_L01_004E2C48(void) {
    extern void func_003C6FB0(u8 *, s32 *, s32 *, s32 *);
    extern void func_L01_0043B9E8(u8 *, s32, s32, s32);
    extern void func_L01_004E2720(void);
    extern void func_L01_004E27A0_004E2C48(u8 *, u8 *);
    s32 red, green, blue;
    s32 flash = 0;

    if ((*(Hero_004E2C48 *)&D_001A4BE0).state == 0x82 ||
        (*(Hero_004E2C48 *)&D_001A4BE0).state == 0xB1 ||
        (*(Hero_004E2C48 *)&D_001A4BE0).state == 0x84) {
        flash = (*(Hero_004E2C48 *)&D_001A4BE0).timer < 25;
    }
    if (flash) {
        if (!(*(Hero_004E2C48 *)&D_001A4BE0).flashing) {
            (*(Hero_004E2C48 *)&D_001A4BE0).saved_color =
                *(unsigned long *)((*(Hero_004E2C48 *)&D_001A4BE0).moby + 0x38);
            (*(Hero_004E2C48 *)&D_001A4BE0).flashing = 1;
        }
        func_003C6FB0((*(Hero_004E2C48 *)&D_001A4BE0).moby, &red, &green, &blue);
        if ((*(Hero_004E2C48 *)&D_001A4BE0).timer % 4 < 3) {
            red = 0;
            green = 0;
            blue = 0;
        } else {
            red = 0x90;
            green = 0x90;
            blue = 0xF0;
        }
        func_L01_0043B9E8((*(Hero_004E2C48 *)&D_001A4BE0).moby, red, green, blue);
        func_L01_004E2720();
    } else if ((*(Hero_004E2C48 *)&D_001A4BE0).flashing) {
        *(unsigned long *)((*(Hero_004E2C48 *)&D_001A4BE0).moby + 0x38) =
            (*(Hero_004E2C48 *)&D_001A4BE0).saved_color;
        (*(Hero_004E2C48 *)&D_001A4BE0).flashing = 0;
    }
    if ((*(Hero_004E2C48 *)&D_001A4BE0).weapon >= 0 &&
        ((Gun_004E2C48 *)D_L01_002C5600)[D_001425C0[(*(Hero_004E2C48 *)&D_001A4BE0).weapon]].level &&
        (*(Hero_004E2C48 *)&D_001A4BE0).attachment) {
        func_L01_004E27A0_004E2C48((*(Hero_004E2C48 *)&D_001A4BE0).attachment,
                          (*(Hero_004E2C48 *)&D_001A4BE0).moby);
    }
}
/* localdecomp:end func_L01_004E2C48 */

/* localdecomp:start func_L01_004E2DC8 */
extern void func_L01_0044EAE0(void *, void *, void *, f32, f32, f32);

/* In hero states 0x81 and 0x50 (the surface states entered on floor material 13), bobs the body
   moby using the phase values at +0x738 and +0x73C. */
void func_L01_004E2DC8(void) {
    u8 *hero = (u8 *)&D_001A4BE0;
    s32 state = ((S_4E09A8 *)hero)->f25C4;

    if (state != 0x81 && state != 0x50) {
        return;
    }
    func_L01_0044EAE0(((S_4E09A8 *)hero)->f25C0, hero + 0x738, hero + 0x73C, 0.3f, 0.139626354f, -1.0f);
}
/* localdecomp:end func_L01_004E2DC8 */

/* localdecomp:start func_L01_004E2E30 */
extern void func_L01_0044EBA0(u8 *, f32 *, f32 *, f32, f32, f32);

/* In states 0x81 and 0x50 wobbles the body moby (phases at +0x740 and +0x744). Then, if the
   halfword at +0x65C is set and the word at +0x600 is 0, copies the value at +0x650 to the
   moby's pitch (+0xF4). */
void func_L01_004E2E30(void) {
    if ((*(S_4E2E30 *)&D_001A4BE0).f25C4 == 0x81 || (*(S_4E2E30 *)&D_001A4BE0).f25C4 == 0x50) {
        func_L01_0044EBA0((*(S_4E2E30 *)&D_001A4BE0).f25C0, (f32 *)((u8 *)&D_001A4BE0 + 0x740),
                          (f32 *)((u8 *)&D_001A4BE0 + 0x744), 0.1745329252f, 0.031415927f, 0.0418879053f);
    }
    if ((*(S_4E2E30 *)&D_001A4BE0).h65C == 0) {
        return;
    }
    if ((*(S_4E2E30 *)&D_001A4BE0).f600 != 0) {
        return;
    }
    *(f32 *)((*(S_4E2E30 *)&D_001A4BE0).f25C0 + 0xF4) = (*(S_4E2E30 *)&D_001A4BE0).f650;
}
/* localdecomp:end func_L01_004E2E30 */

/* localdecomp:start func_L01_004E2ED0 */
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_004E2ED0;
typedef struct {
    u8 p0[0x1200];
    u8 *parts[7][20];
    u8 p1430[0x22D0 - 0x1430];
    f32 sx, sy, sz;
    u8 p22DC[0x25C0 - 0x22DC];
    u8 *moby;
    u8 p25C4[0x25E4 - 0x25C4];
    u8 mode;
    u8 p25E5[0x2888 - 0x25E5];
    s16 active, index;
} H_004E2ED0;
extern H_004E2ED0 D_001A4BE0_004E2ED0;
extern f32 D_L01_002F4280[];
extern void func_0038D278(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D5F0(void *, void *, void *);
extern void func_0038D000(void *, void *, void *);

/* While +0x2888 is set, scales the hero's body moby by the hero's scale in his own frame and,
   when body kind is 0, moves and scales the attached item mobys about his position to match. A
   nonzero sequence index steps the scale through a table ending in -1; the scale is reset to 1
   every frame and the effect stops once it is 1 with no sequence. */
void func_L01_004E2ED0(void) {
    V_004E2ED0 scale_matrix[3], matrix[3], offset;
    s32 i, j;

    if (!D_001A4BE0_004E2ED0.active) {
        return;
    }
    if (D_001A4BE0_004E2ED0.index) {
        f32 next_scale = D_L01_002F4280[++D_001A4BE0_004E2ED0.index];
        if (next_scale == -1.0f) {
            D_001A4BE0_004E2ED0.active = 0;
            D_001A4BE0_004E2ED0.index = 0;
            return;
        }
        D_001A4BE0_004E2ED0.sx = next_scale;
        D_001A4BE0_004E2ED0.sz = 1.0f;
        D_001A4BE0_004E2ED0.sy = next_scale;
    }
    func_0038D278(scale_matrix);
    func_0038CF68(&scale_matrix[0], &scale_matrix[0], D_001A4BE0_004E2ED0.sx);
    func_0038CF68(&scale_matrix[1], &scale_matrix[1], D_001A4BE0_004E2ED0.sy);
    func_0038CF68(&scale_matrix[2], &scale_matrix[2], D_001A4BE0_004E2ED0.sz);
    func_0038D5F0(matrix, scale_matrix, (u8 *)&D_001A4BE0_004E2ED0 + 0x40);
    func_0038D5F0(matrix, &D_001A4BE0_004E2ED0, matrix);
    func_0038D5F0(D_001A4BE0_004E2ED0.moby + 0xC0, D_001A4BE0_004E2ED0.moby + 0xC0, scale_matrix);
    if (!D_001A4BE0_004E2ED0.mode) {
        for (i = 0; i < 7; i++) {
            for (j = 0; j < 3; j++) {
                u8 *slot_row = (u8 *)&D_001A4BE0_004E2ED0 + i * 80;
                u8 *item = *(u8 **)(slot_row + 0x1200);
                if (j == 1) {
                    item = *(u8 **)(slot_row + 0x1204);
                } else if (j == 2) {
                    item = *(u8 **)(slot_row + 0x1208);
                }
                if (item) {
                    func_0038D5F0(item + 0xC0, matrix, item + 0xC0);
                    vec_sub_ab(&offset, item + 0x10, (u8 *)&D_001A4BE0_004E2ED0 + 0x80);
                    func_0038D000(&offset, &offset, matrix);
                    vec_add_ab(item + 0x10, &offset, (u8 *)&D_001A4BE0_004E2ED0 + 0x80);
                }
            }
        }
    }
    if (!D_001A4BE0_004E2ED0.index && D_001A4BE0_004E2ED0.sx == 1.0f && D_001A4BE0_004E2ED0.sy == 1.0f && D_001A4BE0_004E2ED0.sz == 1.0f) {
        D_001A4BE0_004E2ED0.active = 0;
    }
    D_001A4BE0_004E2ED0.sx = 1.0f;
    D_001A4BE0_004E2ED0.sy = 1.0f;
    D_001A4BE0_004E2ED0.sz = 1.0f;
}
/* localdecomp:end func_L01_004E2ED0 */

/* localdecomp:start func_L01_004E3148 */
extern f32 D_L01_001DF950;
extern f32 D_L01_001DBD10[2];
extern s32 D_L01_001DBD18[2];
extern s32 D_L01_001DBD20[2];
__asm__(".extern D_L01_001DBD10, 8");
__asm__(".extern D_L01_001DBD18, 8");
__asm__(".extern D_L01_001DBD20, 8");
/* Runs a one-shot pulse on the value at D_L01_001DF950 (read by the camera code): while its
   active flag is set it eases up to 1, holds for a frame, eases back to 0 and clears the flag. */
void func_L01_004E3148(void) {
    extern f32 func_003C4138(f32 *,f32,f32);
    s32 i;
    for(i=0;i<1;i++) {
        if(D_L01_001DBD18[i]) {
            if(D_L01_001DBD20[i]==0) {
                func_003C4138((&D_L01_001DF950+i),1.0f,D_L01_001DBD10[i]);
                if((&D_L01_001DF950)[i]==1.0f) D_L01_001DBD20[i]=1;
            } else if(D_L01_001DBD20[i]==1) {
                D_L01_001DBD20[i]=2;
            } else if(D_L01_001DBD20[i]==2) {
                func_003C4138((&D_L01_001DF950+i),0.0f,D_L01_001DBD10[i]);
                if((&D_L01_001DF950)[i]==0.0f) D_L01_001DBD18[i]=0;
            }
        }
    }
}
/* localdecomp:end func_L01_004E3148 */

/* localdecomp:start func_L01_004E3268 */
extern G_4DD4B0 D_001A4BE0;
extern char func_L01_004E32A8_004E3268[];
extern void func_L01_00404808(char *, s32);
/* Registers func_L01_004E32A8 as a draw callback on the hero's body moby, once until the flag at
   +0x23D2 is cleared. */
void func_L01_004E3268(void) {
    u8 *hero = ((u8 *)&D_001A4BE0);
    if (*(s16 *)(hero + 9170) == 0) {
        *(s16 *)(hero + 9170) = 1;
        func_L01_00404808(func_L01_004E32A8_004E3268, *(s32 *)(hero + 9664));
    }
}
/* localdecomp:end func_L01_004E3268 */

/* localdecomp:start func_L01_004E32A8 */
extern s32 D_L01_001D6694;
extern u8 D_001D5464_004E32A8[] __attribute__((section(".sdata")));
extern u8 D_001A6EA0[];


extern void func_003C5458(void *, s32, f32, f32);
static inline void flush(void) {
    s32 i;
    for (i = 0; i < ((S_4DF808 *)&D_001A4BE0)->count; i++)
        func_003C5458(&((S_4DF808 *)&D_001A4BE0)->q[i], ((S_4DF808 *)&D_001A4BE0)->i[i],
                      ((S_4DF808 *)&D_001A4BE0)->a[i], ((S_4DF808 *)&D_001A4BE0)->b[i]);
}
/* Draw callback for the hero's glows. Outside game modes 2 and 6 it first draws a fading screen
   overlay while the halfword at +0x21C runs, then a glow at the point +0x22C0 chosen by body
   kind (probably Clank's antenna for kind 1); it always ends by drawing, or in kind 0 only
   there, the queued glow quads. */
void func_L01_004E32A8(void) {
    extern void func_003C5458(void *, s32, f32, f32);
    extern f32 func_0038D0B0(f32);
    extern void func_0038AE20(s32, s32, s32, s32);
    extern void func_003A9440(s32, unsigned long);
    extern s32 func_L01_004E9238(s32);
    extern s32 func_0038DBD8(s32, s32, f32);
    extern void func_L01_004C70A8(u8 *, u8 *, s32, s32, f32);
    extern f32 func_003C4138(f32 *, f32, f32);
    u8 *hero;
    s32 i;
    f32 glow_scale;
    if (D_L01_001D6694 == 2 || D_L01_001D6694 == 6) {
        flush();
    } else {
        hero = (u8 *)&D_001A4BE0;
        if (*(s16 *)(hero + 0x21C)) {
            func_0038AE20(170, 0, 0, (s32)((func_0038D0B0(*(s16 *)(hero + 0x21C) * 3.1415927f / 15.0f) * 0.5f + 0.5f) * 80.0f));
            func_003A9440(71, 0x5360B);
        }
        if (hero[0x25E4] == 0) {
            if ((func_L01_004E9238(3) == 3 || func_L01_004E9238(3) == 2) && !*(s16 *)(hero + 0x2884)) {
                if (*(s16 *)(hero + 0x2888)) {
                    glow_scale = 1.0f;
                    if (glow_scale < *(f32 *)(hero + 0x22D0)) glow_scale = *(f32 *)(hero + 0x22D0);
                    if (glow_scale < *(f32 *)(hero + 0x22D4)) glow_scale = *(f32 *)(hero + 0x22D4);
                    if (glow_scale < *(f32 *)(hero + 0x22D8)) glow_scale = *(f32 *)(hero + 0x22D8);
                    func_0038DBD8(0xC0000028, 40, glow_scale);
                }
                func_003C5458(D_001A6EA0, 0xC0000028, 0.057f, 0.08f);
            }
            flush();
        } else if (hero[0x25E4] == 2) {
            func_003C5458(hero + 0x22C0, 0x300000C0, 0.25f, 0.08f);
        } else if (hero[0x25E4] == 1) {
            if (*(s32 *)(hero + 0x1A54))
                func_L01_004C70A8(hero + 0x1A30, hero + 0x1A40, 0, 1, 0.5f);
            glow_scale = 0.07f;
            if (*(s16 *)(hero + 0x28A8)) glow_scale = 0.101500005f;
            if (D_001D5464_004E32A8[12]) glow_scale *= 1.7f;
            func_003C4138((f32 *)(hero + 0x1A2C), glow_scale, 0.00360000017f);
            func_003C5458(hero + 0x22C0, *(s32 *)(hero + 0x28AC), *(f32 *)(hero + 0x1A2C), 0.08f);
        }
    }
}
/* localdecomp:end func_L01_004E32A8 */

/* localdecomp:start func_L01_004E35D0 */
extern G_4DD4B0 D_001A4BE0;


extern void func_L01_004E3268(void);

/* Queues a glow quad (position, color, size, pull towards the camera) for this frame, at most 8,
   and makes sure the hero's draw callback is registered. */
void func_L01_004E35D0(u128_t *position, s32 color, f32 scale, f32 distance) {
    S_4DF808 *queue = &(*(S_4DF808 *)&D_001A4BE0);

    if (queue->count < 8) {
        queue->q[queue->count] = *position;
        queue->i[queue->count] = color;
        queue->a[queue->count] = scale;
        queue->b[queue->count] = distance;
        func_L01_004E3268();
        queue->count++;
    }
}
/* localdecomp:end func_L01_004E35D0 */

/* localdecomp:start func_L01_004E3650 */
#include "vu0.h"
/* log (best: MATCH):
 * v1 plain draft, switch of 18 case bodies: 645 diff
 * phase pointer local before the switch: 508; !(flags & 1) as a value (store-flag xori/andi)
 * qzero in cases 39/18 (retail's sq $0) + nested ifs for the level tests (no && range fold): 986 -> 57
 *   with qzero behind an inline vector-zero helper (its pointer param makes the &v pseudo kept in $s0)
 * callee prototype order (void *, void *, s32, f32, s32, s32, f32, ...) fixes arg-move order: 40
 * one variable for alpha -> colour: 18; per-arm min temp (no global pseudo): 8
 * func_L01_00470150 returns u8 * (its epilogue sets $v0; level 05 declares it so): MATCH
 */
typedef struct {
    u8 pad0[0x1200];
    u8 *attachment;
    u8 pad1204[0x1220 - 0x1204];
    s32 hand_ticks;
    u8 pad1224[4];
    s32 weapon;
    f32 phase;
    u8 pad1230[0x25C4 - 0x1230];
    s32 state;
    u8 pad25C8[0x25E9 - 0x25C8];
    u8 firing;
} Hero_004E3650;
typedef struct {
    u8 b0;
    u8 level;
    u8 pad2[0xF0 - 2];
} Gun_004E3650;
typedef struct {
    u8 pad0[0x34];
    u8 flags;
    u8 pad35[0x78 - 0x35];
    s32 color;
} Att_004E3650;
extern f32 func_0038DAB8(f32, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern u8 *func_L01_00470150(void *, void *, s32, f32, s32, s32, f32, s32, s32, s32, f32, s32, s32);

/* inlined vector zero: the pointer parameter is the &v pseudo retail keeps in $s0 */
static __inline__ void vzero_004E3650(u128_t *p) {
    qzero(p);
}

/* Once the hand item has been held for 19 frames, animates its glow color with a per-item pulse
   and for some items spawns glow particles on it; the choice depends on the item and its weapon
   level. The particles fade in with the frames held. */
void func_L01_004E3650(void) {
    Att_004E3650 *item_moby;
    s32 fade_mask;
    s32 visible;
    f32 *phase;
    union { u128_t q; f32 f[4]; } offset;

    item_moby = (Att_004E3650 *)(*(Hero_004E3650 *)&D_001A4BE0).attachment;
    if (item_moby == 0) return;
    if ((*(Hero_004E3650 *)&D_001A4BE0).state == 0x65) return;
    visible = !(item_moby->flags & 1);
    if (!visible) return;
    if ((*(Hero_004E3650 *)&D_001A4BE0).hand_ticks < 19) return;
    fade_mask = (*(Hero_004E3650 *)&D_001A4BE0).hand_ticks - 12;
    if (fade_mask > 64) fade_mask = 64;
    if (fade_mask < 0) fade_mask = 0;
    fade_mask = (fade_mask << 24) | 0xFFFFFF;
    phase = &(*(Hero_004E3650 *)&D_001A4BE0).phase;
    switch ((*(Hero_004E3650 *)&D_001A4BE0).weapon) {
    case 17:
        if (((Gun_004E3650 *)D_L01_002C5600)[D_001425C0[17]].level >= 4) {
            *phase = func_0038DAB8(*phase, 0.0488692224f);
            item_moby->color = func_0038DBD8(0xFFFF6060, 0xFF804020, func_0038D0B0(*phase) * 0.5f + 0.5f);
            offset.q = 0;
            offset.f[0] = -0.07f;
            offset.f[1] = -0.67f;
            func_L01_00470150(&offset, item_moby, item_moby->color & 0x30FFFFFF, 0.55f * 210000.0f, -1, 1, 0.15f, 2, 0, -1, 1.0f, 0, 0);
        } else {
            offset.q = 0;
            offset.f[0] = 0.06f;
            offset.f[1] = -0.509f;
            if ((*(Hero_004E3650 *)&D_001A4BE0).firing) {
                s32 max_mask;
                *phase = func_0038DAB8(*phase, 0.129154369f);
                item_moby->color = func_0038DBD8(0xFF00FFFF, 0xFF104080, func_0038D0B0(*phase) * 0.5f + 0.5f);
                max_mask = 0x28FFFFFF;
                if (fade_mask < max_mask) max_mask = fade_mask;
                func_L01_00470150(&offset, item_moby, item_moby->color & max_mask, 0.275f * 210000.0f, -1, 1, 0.1f, 2, 0, -1, 1.0f, 0, 0);
            } else {
                s32 max_mask;
                *phase = func_0038DAB8(*phase, 0.069813177f);
                item_moby->color = func_0038DBD8(0xFF00FFFF, 0xFF104080, func_0038D0B0(*phase) * 0.5f + 0.5f);
                max_mask = 0x30FFFFFF;
                if (fade_mask < max_mask) max_mask = fade_mask;
                func_L01_00470150(&offset, item_moby, item_moby->color & max_mask, 0.35f * 210000.0f, -1, 1, 0.1f, 2, 0, -1, 1.0f, 0, 0);
            }
        }
        break;
    case 16:
        if (((Gun_004E3650 *)D_L01_002C5600)[D_001425C0[16]].level != 0) {
            *phase = func_0038DAB8(*phase, 0.0488692224f);
            item_moby->color = func_0038DBD8(0xFF202020, 0xFFEFEFEF, func_0038D0B0(*phase) * 0.5f + 0.5f);
        } else {
            *phase = func_0038DAB8(*phase, 0.069813177f);
            item_moby->color = func_0038DBD8(0xFF202020, 0xFFEFEFEF, func_0038D0B0(*phase) * 0.5f + 0.5f);
        }
        break;
    case 21:
        if (((Gun_004E3650 *)D_L01_002C5600)[D_001425C0[21]].level != 0) {
            *phase = func_0038DAB8(*phase, 0.0488692224f);
            item_moby->color = func_0038DBD8(0xFF505050, 0xFFEFEFEF, func_0038D0B0(*phase) * 0.5f + 0.5f);
        } else {
            *phase = func_0038DAB8(*phase, 0.059341196f);
            item_moby->color = func_0038DBD8(0xFF505050, 0xFFEFEFEF, func_0038D0B0(*phase) * 0.5f + 0.5f);
        }
        break;
    case 95:
        if (((Gun_004E3650 *)D_L01_002C5600)[D_001425C0[95]].level >= 4) {
            *phase = func_0038DAB8(*phase, 0.0558505394f);
            item_moby->color = func_0038DBD8(0xFF4F4F4F, 0xFFBFBFBF, func_0038D0B0(*phase) * 0.5f + 0.5f);
            offset.q = 0;
            offset.f[1] = -0.5f;
            func_L01_00470150(&offset, item_moby, item_moby->color & 0x1EFF0040, 0.7f * 210000.0f, -1, 1, 0.15f, 2, 0, -1, 1.0f, 0, 0);
        } else {
            *phase = func_0038DAB8(*phase, 0.0488692224f);
            item_moby->color = func_0038DBD8(0xFF2F2F2F, 0xFFAFAFAF, func_0038D0B0(*phase) * 0.5f + 0.5f);
        }
        break;
    case 47:
        if (((Gun_004E3650 *)D_L01_002C5600)[D_001425C0[47]].level >= 4) {
            *phase = func_0038DAB8(*phase, 0.0453785658f);
            item_moby->color = func_0038DBD8(0xFF0028C8, 0xFF10B4B4, func_0038D0B0(*phase) * 0.5f + 0.5f);
            offset.q = 0;
            offset.f[1] = -0.5f;
            func_L01_00470150(&offset, item_moby, item_moby->color & 0x1AFFFFFF, 0.75f * 210000.0f, -1, 1, 0.15f, 2, 0, -1, 1.0f, 0, 0);
        } else {
            *phase = func_0038DAB8(*phase, 0.0663225204f);
            item_moby->color = func_0038DBD8(0xFF0028C8, 0xFF10B4B4, func_0038D0B0(*phase) * 0.5f + 0.5f);
            offset.q = 0;
            offset.f[0] = 0.15f;
            offset.f[1] = -0.2f;
            func_L01_00470150(&offset, item_moby, item_moby->color & 0x1AFFFFFF, 0.5f * 210000.0f, -1, 1, 0.15f, 2, 0, -1, 1.0f, 0, 0);
        }
        break;
    case 55:
        *phase = func_0038DAB8(*phase, 0.0558505394f);
        item_moby->color = func_0038DBD8(0xFF2F4F2F, 0xFF8FBF8F, func_0038D0B0(*phase) * 0.5f + 0.5f);
        break;
    case 119:
        *phase = func_0038DAB8(*phase, 0.0488692224f);
        item_moby->color = func_0038DBD8(0xFF2F2F2F, 0xFFAFAFAF, func_0038D0B0(*phase) * 0.5f + 0.5f);
        break;
    case 135:
        *phase = func_0038DAB8(*phase, 0.0488692224f);
        item_moby->color = func_0038DBD8(0xFF2F2F2F, 0xFFAFAFAF, func_0038D0B0(*phase) * 0.5f + 0.5f);
        break;
    case 63:
        *phase = func_0038DAB8(*phase, 0.0488692224f);
        item_moby->color = func_0038DBD8(0xFF2F2F2F, 0xFFAFAFAF, func_0038D0B0(*phase) * 0.5f + 0.5f);
        break;
    case 151:
        *phase = func_0038DAB8(*phase, 0.0488692224f);
        item_moby->color = func_0038DBD8(0xFF2F2F2F, 0xFFAFAFAF, func_0038D0B0(*phase) * 0.5f + 0.5f);
        break;
    case 79:
        *phase = func_0038DAB8(*phase, 0.0488692224f);
        item_moby->color = func_0038DBD8(0xFF2F2F2F, 0xFFAFAFAF, func_0038D0B0(*phase) * 0.5f + 0.5f);
        break;
    case 71:
        *phase = func_0038DAB8(*phase, 0.0488692224f);
        item_moby->color = func_0038DBD8(0xFF2F2F2F, 0xFFAFAFAF, func_0038D0B0(*phase) * 0.5f + 0.5f);
        break;
    case 103:
        *phase = func_0038DAB8(*phase, 0.0488692224f);
        item_moby->color = func_0038DBD8(0xFF2F2F2F, 0xFFAFAFAF, func_0038D0B0(*phase) * 0.5f + 0.5f);
        break;
    case 143:
        *phase = func_0038DAB8(*phase, 0.0488692224f);
        item_moby->color = func_0038DBD8(0xFF2F2F2F, 0xFFAFAFAF, func_0038D0B0(*phase) * 0.5f + 0.5f);
        break;
    case 39:
        *phase = func_0038DAB8(*phase, 0.0558505394f);
        item_moby->color = func_0038DBD8(0xFF3F3F3F, -1, func_0038D0B0(*phase) * 0.5f + 0.5f);
        vzero_004E3650(&offset.q);
        offset.f[0] = 0.31f;
        offset.f[1] = 0.12f;
        func_L01_00470150(&offset, item_moby, 0x3F804020, 0.275f * 210000.0f, -1, 1, 0.2f, 2, 0, -1, 1.0f, 0, 0);
        if (((Gun_004E3650 *)D_L01_002C5600)[D_001425C0[39]].level != 0) {
            if (((Gun_004E3650 *)D_L01_002C5600)[D_001425C0[39]].level < 4) {
                vzero_004E3650(&offset.q);
                offset.f[0] = 0.27f;
                offset.f[1] = -1.1f;
                offset.f[2] = 0.2f;
                func_L01_00470150(&offset, item_moby, 0x2F806020, 0.2f * 210000.0f, -1, 1, 0.2f, 2, 0, -1, 1.0f, 0, 0);
                offset.f[2] = -0.15f;
                func_L01_00470150(&offset, item_moby, 0x2F806020, 0.2f * 210000.0f, -1, 1, 0.2f, 2, 0, -1, 1.0f, 0, 0);
            }
        }
        if (((Gun_004E3650 *)D_L01_002C5600)[D_001425C0[39]].level >= 2) {
            if (((Gun_004E3650 *)D_L01_002C5600)[D_001425C0[39]].level < 4) {
                vzero_004E3650(&offset.q);
                offset.f[0] = 0.5f;
                offset.f[1] = -0.4f;
                func_L01_00470150(&offset, item_moby, 0x3F804020, 0.2f * 210000.0f, -1, 1, 0.2f, 2, 0, -1, 1.0f, 0, 0);
            }
        }
        if (((Gun_004E3650 *)D_L01_002C5600)[D_001425C0[39]].level >= 4) {
            offset.f[0] = 0.27f;
            offset.f[1] = -1.08f;
            offset.f[2] = 0.2f;
            func_L01_00470150(&offset, item_moby, 0x3F806020, 0.2f * 210000.0f, -1, 1, 0.2f, 2, 0, -1, 1.0f, 0, 0);
            offset.f[2] = -0.15f;
            func_L01_00470150(&offset, item_moby, 0x3F806020, 0.2f * 210000.0f, -1, 1, 0.2f, 2, 0, -1, 1.0f, 0, 0);
        }
        break;
    case 18:
        *phase = func_0038DAB8(*phase, 0.0558505394f);
        item_moby->color = func_0038DBD8(0xFF4F4F4F, 0xFFBFBFBF, func_0038D0B0(*phase) * 0.5f + 0.5f);
        vzero_004E3650(&offset.q);
        offset.f[0] = -0.23f;
        offset.f[1] = -0.52f;
        func_L01_00470150(&offset, item_moby, item_moby->color & 0x1E40FF40, 0.3f * 210000.0f, -1, 1, 0.2f, 2, 0, -1, 1.0f, 0, 0);
        offset.f[0] = 0.23f;
        offset.f[1] = -0.3f;
        offset.f[2] = 0.17f;
        func_L01_00470150(&offset, item_moby, item_moby->color & 0x1E40FF40, 0.1f * 210000.0f, -1, 1, 0.1f, 2, 0, -1, 1.0f, 0, 0);
        offset.f[2] = -offset.f[2];
        func_L01_00470150(&offset, item_moby, item_moby->color & 0x1E40FF40, 0.1f * 210000.0f, -1, 1, 0.1f, 2, 0, -1, 1.0f, 0, 0);
        break;
    case 35:
        *phase = func_0038DAB8(*phase, 0.0558505394f);
        item_moby->color = func_0038DBD8(0xFF4F4F4F, 0xFFBFBFBF, func_0038D0B0(*phase) * 0.5f + 0.5f);
        offset.f[0] = 0.42f;
        offset.f[1] = -0.24f;
        offset.f[2] = -0.05f;
        func_L01_00470150(&offset, item_moby, item_moby->color & 0x4F0000FF, 0.075f * 210000.0f, -1, 1, 0.2f, 2, 0, -1, 1.0f, 0, 0);
        break;
    case 31:
        *phase = func_0038DAB8(*phase, 0.0558505394f);
        item_moby->color = func_0038DBD8(0x4F4F4F4F, 0xFFBFBFBF, func_0038D0B0(*phase) * 0.5f + 0.5f);
        break;
    }
}
/* localdecomp:end func_L01_004E3650 */

/* localdecomp:start func_L01_004E45C8 */
extern G_4DD4B0 D_001A4BE0;


extern void func_L01_004E2DC8(void);
extern void func_L01_004E2E30(void);
extern void func_0038CC88(void *, void *, s32);
extern void func_003C7C38(void *);
extern void func_L01_00511158(s128 *, s128 *, f32);
extern void func_L01_00439790(void *, s32, s128 *, f32, f32);
extern s32 func_L01_004E9308(void);

/* Places the hero's body moby on the hero: position, rotation, surface bob and wobble, matrix
   and bounds. Unless the timer at +0x1F0 runs, it also fits the moby's two collision shapes
   between the hero's bottom and top, the second raised by the radius plus a margin (the first is
   used instead in swimming states). */
void func_L01_004E45C8(void) {
    s128 point;
    u8 *moby;
    f32 height;
    f32 lift;

    (*(S_001A4BE0 *)&D_001A4BE0).obj[168] = 255;
    *(s128 *)((*(S_001A4BE0 *)&D_001A4BE0).obj + 16) = (*(S_001A4BE0 *)&D_001A4BE0).v128;
    func_L01_004E2DC8();
    *(s128 *)((*(S_001A4BE0 *)&D_001A4BE0).obj + 240) = (*(S_001A4BE0 *)&D_001A4BE0).v144;
    func_L01_004E2E30();
    func_0038CC88((*(S_001A4BE0 *)&D_001A4BE0).obj + 192, &(*(S_001A4BE0 *)&D_001A4BE0), 48);
    func_003C7C38((*(S_001A4BE0 *)&D_001A4BE0).obj);
    moby = (*(S_001A4BE0 *)&D_001A4BE0).obj;
    if (*(u8 **)(moby + 36) != 0 && (*(u8 **)(moby + 36))[6] != 0) {
        moby[99] = 16;
    } else {
        (*(S_001A4BE0 *)&D_001A4BE0).obj[99] = 16;
    }
    if ((*(S_001A4BE0 *)&D_001A4BE0).h496 != 0) {
        return;
    }
    if (*(s32 *)((*(S_001A4BE0 *)&D_001A4BE0).obj + 152) == 0) {
        return;
    }
    point = (*(S_001A4BE0 *)&D_001A4BE0).v128;
    func_L01_00511158(&point, &point, (*(S_001A4BE0 *)&D_001A4BE0).f628);
    height = (*(S_001A4BE0 *)&D_001A4BE0).f624 - (*(S_001A4BE0 *)&D_001A4BE0).f628;
    if (height < 0.05f) {
        height = 0.05f;
    }
    func_L01_00439790((*(S_001A4BE0 *)&D_001A4BE0).obj, 0, &point, (*(S_001A4BE0 *)&D_001A4BE0).f644, height);
    lift = (*(S_001A4BE0 *)&D_001A4BE0).f644 + 0.05f;
    if ((*(S_001A4BE0 *)&D_001A4BE0).w9676 == 4) {
        lift += 0.15f;
    }
    if (func_L01_004E9308() != 0) {
        lift = (*(S_001A4BE0 *)&D_001A4BE0).f628;
    }
    point = (*(S_001A4BE0 *)&D_001A4BE0).v128;
    func_L01_00511158(&point, &point, lift);
    height = (*(S_001A4BE0 *)&D_001A4BE0).f624 - lift;
    if (height < 0.05f) {
        height = 0.05f;
    }
    func_L01_00439790((*(S_001A4BE0 *)&D_001A4BE0).obj, 1, &point, (*(S_001A4BE0 *)&D_001A4BE0).f644, height);
}
/* localdecomp:end func_L01_004E45C8 */

/* localdecomp:start func_L01_004E4770 */
extern void func_L01_00439790(void *, s32, s128 *, f32, f32);
extern void func_003C7C38(void *);
extern G_4DD4B0 D_001A4BE0;
extern void func_L01_00510C28(void);
extern void func_L01_00510C60(void);
extern void func_0038CC88(void *, void *, s32);
extern void func_L01_00511158(u128_t *, u128_t *, f32);
/* The same as func_L01_004E45C8 for the other body kinds: first sets or clears a flag bit on the
   body moby according to +0x25E5, then copies position, rotation and matrix and places its two
   collision shapes (state 163 moves the first one up as well). */
void func_L01_004E4770(void) {
    S_4E09A8 *hero;
    u128_t point;
    f32 lift;

    if ((*(S_4E09A8 *)&D_001A4BE0).b25E5 != 0) {
        func_L01_00510C28();
    } else {
        func_L01_00510C60();
    }
    hero = &(*(S_4E09A8 *)&D_001A4BE0);
    hero->f25C0->bA8 = 255;
    hero->f25C0->q10 = hero->q80;
    hero->f25C0->qF0 = hero->q90;
    func_0038CC88(hero->f25C0->fC0, hero, 48);
    ((void (*)(Obj_4E09A8 *))func_003C7C38)(hero->f25C0);
    if (hero->h1F0 != 0) {
        return;
    }
    if (hero->f25C0->f98 == 0) {
        return;
    }
    point = hero->q80;
    func_L01_00511158(&point, &point, hero->f274);
    ((void (*)(Obj_4E09A8 *, s32, u128_t *, f32, f32))func_L01_00439790)(hero->f25C0, 0, &point, hero->f284, hero->f270 - hero->f274);
    lift = hero->f284 + 0.05f;
    point = hero->q80;
    func_L01_00511158(&point, &point, lift);
    ((void (*)(Obj_4E09A8 *, s32, u128_t *, f32, f32))func_L01_00439790)(hero->f25C0, 1, &point, hero->f284, hero->f270 - lift);
    if (hero->f25C4 == 163) {
        ((void (*)(Obj_4E09A8 *, s32, u128_t *, f32, f32))func_L01_00439790)(hero->f25C0, 0, &point, hero->f284, hero->f270 - lift);
    }
}
/* localdecomp:end func_L01_004E4770 */

/* localdecomp:start func_L01_004E48C8 */
#include "vu0.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_4E48C8;

typedef struct {
    V4_4E48C8 f00;
    V4_4E48C8 f10;
    u8 pad20[0x14];
    u16 f34;
    u8 pad36[0x3A];
    f32 f70;
    f32 f74;
    u8 pad78[0x45];
    u8 fBD;
    u8 padBE[0x22];
    V4_4E48C8 fE0;
} M_4E48C8;

typedef struct {
    u8 pad0[0x80];
    V4_4E48C8 pos;
    u8 pad90[0x238];
    f32 f2C8;
    u8 pad2CC[0x6C];
    f32 ground_height;
    u8 pad33C[0x14];
    f32 f350;
    f32 f354;
    u8 pad358[0x16];
    s16 f36E;
    u8 pad370[0xB20];
    f32 light_pitch;
    f32 shadow_z;
    f32 shadow_range;
    u8 padE9C[0x1724];
    M_4E48C8 *f25C0;
    s32 f25C4;
    u8 pad25C8[4];
    s32 state_type;
} H_4E48C8;

typedef struct {
    u8 pad0[0x20];
    V4_4E48C8 f20;
} C_4E48C8;

extern s32 D_L01_001D673C;
extern C_4E48C8 D_L01_001EAA00;
extern u128_t D_L01_001E0080;
extern f32 D_L01_001DBFC8[] __attribute__((section(".sdata")));
extern f32 D_L01_001DBFD8[] __attribute__((section(".sdata")));
__asm__(".extern D_L01_001DBFC8, 4");
__asm__(".extern D_L01_001DBFD8, 4");

extern int func_003D3CB0(char *, char *, int, int, int);
extern f32 func_0038CE68(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern void func_L01_0043BA48(void *, void *);

/* Updates the body moby's shadow. With level gravity that can turn, or a tilted up axis, it
   probes straight along the up axis; otherwise it casts four probes along the light direction
   and eases the shadow's center height and half-range (+0x70, +0x74) towards the ground found.
   Clears the shadow flag in a few states. */
void func_L01_004E48C8(void) {
    extern void func_0038CE20(void *, void *, f32);
    V4_4E48C8 light_dir, from, to;
    f32 target_pitch, pitch_step, f0, f1, f2, half_range, centre_z, bottom_z;
    f32 f20, f21, ground_z, lowest_z, highest_z, light_yaw;
    s32 i, overhead;

    if ((*(H_4E48C8 *)&D_001A4BE0).state_type == 0x12 || (*(H_4E48C8 *)&D_001A4BE0).f25C4 == 0x7F || (*(H_4E48C8 *)&D_001A4BE0).f25C4 == 0x31) {
        if ((*(H_4E48C8 *)&D_001A4BE0).state_type == 0x12) {
            (*(H_4E48C8 *)&D_001A4BE0).light_pitch = 1.56f;
        }
        (*(H_4E48C8 *)&D_001A4BE0).f25C0->f34 &= ~0x400;
        return;
    }

    (*(H_4E48C8 *)&D_001A4BE0).f25C0->f34 |= 0x400;
    if (D_L01_001D673C != 0 || ((*(H_4E48C8 *)&D_001A4BE0).f25C0->fE0.z < 0.99f && (*(H_4E48C8 *)&D_001A4BE0).state_type != 0x11)) {
        (*(H_4E48C8 *)&D_001A4BE0).f25C0->fBD = 0xFF;
        func_0038CE20(&light_dir, &(*(H_4E48C8 *)&D_001A4BE0).f25C0->f00, 0.0009765625f);
        func_0038CE20(&from, &(*(H_4E48C8 *)&D_001A4BE0).f25C0->fE0, -16.0f);
        vec_add_ab(&from, &light_dir, &from);
        if (func_003D3CB0((char *)&light_dir, (char *)&from, 0x22, 0, 0)) {
            vec_sub_ba(&to, &D_L01_001EAA00.f20, &(*(H_4E48C8 *)&D_001A4BE0).f25C0->f10);
            (*(H_4E48C8 *)&D_001A4BE0).f25C0->f70 = func_0038CE68(&to, &(*(H_4E48C8 *)&D_001A4BE0).f25C0->fE0);
            (*(H_4E48C8 *)&D_001A4BE0).f25C0->f74 = (*(H_4E48C8 *)&D_001A4BE0).f25C0->f00.w * 0.000244140625f;
        } else {
            (*(H_4E48C8 *)&D_001A4BE0).f25C0->f70 = 0.0f;
            (*(H_4E48C8 *)&D_001A4BE0).f25C0->f74 = 0.0f;
        }
        (*(H_4E48C8 *)&D_001A4BE0).light_pitch = 1.56f;
        (*(H_4E48C8 *)&D_001A4BE0).shadow_z = (*(H_4E48C8 *)&D_001A4BE0).pos.z;
        (*(H_4E48C8 *)&D_001A4BE0).shadow_range = 0.12f;
        return;
    }

    (*(H_4E48C8 *)&D_001A4BE0).f25C0->fBD = 1;
    target_pitch = 1.15f;
    if ((*(H_4E48C8 *)&D_001A4BE0).f36E != 0 || (*(H_4E48C8 *)&D_001A4BE0).state_type == 4) {
        target_pitch = 1.56f;
    }
    pitch_step = func_0038DB00(target_pitch, (*(H_4E48C8 *)&D_001A4BE0).light_pitch);
    if (pitch_step > 0.052f) {
        pitch_step = 0.052f;
    } else if (pitch_step < -0.052f) {
        pitch_step = -0.052f;
    }
    (*(H_4E48C8 *)&D_001A4BE0).light_pitch = func_0038DAB8((*(H_4E48C8 *)&D_001A4BE0).light_pitch, pitch_step);
    func_L01_0043BA48((*(H_4E48C8 *)&D_001A4BE0).f25C0, &light_dir);
    light_yaw = func_0038D160(light_dir.x, light_dir.y);
    f21 = func_0038D098(light_yaw);
    f20 = func_0038D0B0(light_yaw);
    f0 = func_0038D098((*(H_4E48C8 *)&D_001A4BE0).light_pitch);
    f21 *= f0;
    f20 *= f0;
    light_dir.y = f20;
    light_dir.x = f21;
    light_dir.z = -func_0038D0B0((*(H_4E48C8 *)&D_001A4BE0).light_pitch);
    *(V4_4E48C8 *)&D_L01_001E0080 = light_dir;
    ground_z = (*(H_4E48C8 *)&D_001A4BE0).ground_height;
    if (ground_z < 1.0f) {
        if ((*(H_4E48C8 *)&D_001A4BE0).f350 >= 1.0f) {
            ground_z = (*(H_4E48C8 *)&D_001A4BE0).f350;
        } else if ((*(H_4E48C8 *)&D_001A4BE0).f354 > 1.0f) {
            ground_z = (*(H_4E48C8 *)&D_001A4BE0).f354;
        } else {
            (*(H_4E48C8 *)&D_001A4BE0).f25C0->f70 = 0.0f;
            (*(H_4E48C8 *)&D_001A4BE0).f25C0->f74 = 0.0f;
            (*(H_4E48C8 *)&D_001A4BE0).shadow_range = 0.0f;
            (*(H_4E48C8 *)&D_001A4BE0).shadow_z = (*(H_4E48C8 *)&D_001A4BE0).pos.z;
            return;
        }
    }

    overhead = 0;
    if (fabs_asm((*(H_4E48C8 *)&D_001A4BE0).light_pitch - 1.56f) < 0.1f) {
        overhead = 1;
    }
    if (!overhead) {
        highest_z = ground_z;
        lowest_z = ground_z;
        for (i = 0; i < 4; i++) {
            f21 = (*(H_4E48C8 *)&D_001A4BE0).f25C0->f00.w;
            from = (*(H_4E48C8 *)&D_001A4BE0).pos;
            f21 *= 0.0009765625f;
            from.z += f21;
            f20 = func_0038DAB8(light_yaw, D_L01_001DBFD8[i]);
            from.x += func_0038D098(f20) * 0.35f * f21;
            from.y += func_0038D0B0(f20) * 0.35f * f21;
            from.z += D_L01_001DBFC8[i] * f21;
            func_0038CF68(&to, &light_dir, (from.z - ground_z + 0.4f) / -light_dir.z);
            vec_add_ab(&to, &from, &to);
            if (func_003D3CB0((char *)&from, (char *)&to, 0x22, 0, 0)) {
                f0 = D_L01_001EAA00.f20.z;
                lowest_z = fmin_asm(lowest_z, f0);
                highest_z = fmax_asm(highest_z, f0);
            }
        }
        half_range = (highest_z - lowest_z) * 0.5f + 0.12f;
        centre_z = (lowest_z + highest_z) * 0.5f;
    } else {
        f2 = 1.0f - (*(H_4E48C8 *)&D_001A4BE0).f2C8 * (*(H_4E48C8 *)&D_001A4BE0).f2C8;
        if (f2 > 1.0f) {
            f2 = 1.0f;
        } else if (f2 < 0.0f) {
            f2 = 0.0f;
        }
        centre_z = ground_z;
        half_range = f2 * 0.6f + 0.2f;
    }

    bottom_z = centre_z - half_range;
    (*(H_4E48C8 *)&D_001A4BE0).shadow_z += (centre_z - (*(H_4E48C8 *)&D_001A4BE0).shadow_z) * 0.125f;
    (*(H_4E48C8 *)&D_001A4BE0).shadow_range += (half_range - (*(H_4E48C8 *)&D_001A4BE0).shadow_range) * 0.125f;
    f2 = (*(H_4E48C8 *)&D_001A4BE0).shadow_z - (*(H_4E48C8 *)&D_001A4BE0).shadow_range;
    if (bottom_z < f2) {
        f2 = bottom_z;
    }
    f1 = (*(H_4E48C8 *)&D_001A4BE0).shadow_z + (*(H_4E48C8 *)&D_001A4BE0).shadow_range;
    if (f1 < centre_z + half_range) {
        f1 = centre_z + half_range;
    }
    (*(H_4E48C8 *)&D_001A4BE0).f25C0->f70 = (f1 + f2) * 0.5f - (*(H_4E48C8 *)&D_001A4BE0).f25C0->f10.z;
    (*(H_4E48C8 *)&D_001A4BE0).f25C0->f74 = (f1 - f2) * 0.5f;
    if ((*(H_4E48C8 *)&D_001A4BE0).f25C0->f74 > 1.0f) {
        (*(H_4E48C8 *)&D_001A4BE0).f25C0->f74 = 1.0f;
    }
}
/* localdecomp:end func_L01_004E48C8 */

/* localdecomp:start func_L01_004E4F30 */
extern G_4DD4B0 D_001A4BE0;


extern f32 func_003C4138(f32 *, f32, f32);

/* Eases a two-axis stick value towards the negated left stick by at most step a frame, keeps it
   within -1 to 1 and writes it to out_axes. */
void func_L01_004E4F30(f32 *out_axes, f32 *state, f32 step) {
    f32 target[2];

    target[0] = -(*(S_004E1168 *)&D_001A4BE0).x2260;
    target[1] = -(*(S_004E1168 *)&D_001A4BE0).x2264;
    func_003C4138(&state[2], target[0], step);
    if (state[2] > 1.0f) {
        state[2] = 1.0f;
    }
    if (state[2] < -1.0f) {
        state[2] = -1.0f;
    }
    out_axes[0] = state[2];
    func_003C4138(&state[1], target[1], step);
    if (state[1] > 1.0f) {
        state[1] = 1.0f;
    }
    if (state[1] < -1.0f) {
        state[1] = -1.0f;
    }
    out_axes[1] = state[1];
}
/* localdecomp:end func_L01_004E4F30 */

/* localdecomp:start func_L01_004E5030 */
typedef struct {
    u8 pad0[0x10];
    u8 frames;
} AnimSeq_4E5030;
typedef struct {
    u8 pad0[0x48];
    AnimSeq_4E5030 *seqs[1];
} AnimClass_4E5030;
typedef struct {
    u8 pad0[0x24];
    AnimClass_4E5030 *cls;
    u8 pad28[0x43 - 0x28];
    u8 seq;
    u8 pad44[0x5C - 0x44];
    f32 *blend_rate;
} Moby_4E5030;
typedef struct {
    u8 pad0[0xC00];
    f32 anim_rate;
    f32 anim_key_rate;
    s32 anim_flags;
    s32 anim_blending;
    u8 padC10[0xC18 - 0xC10];
    f32 anim_frame;
    u8 padC1C[0x25C0 - 0xC1C];
    Moby_4E5030 *moby;
} H_4E5030;
extern f32 func_003C4138(f32 *, f32, f32);

/* hero_anim_rate_to_frame: the animation rate that reaches `frame` in `ticks`: factor x
   frames left / (ticks x the keyframe's rate), a frame passed counting round the sequence's
   end; with a step other than -1 the rate approaches it by that much a tick. */
void func_L01_004E5030(f32 frame, f32 ticks, f32 factor, f32 step) {
    f32 now = (*(H_4E5030 *)&D_001A4BE0).anim_frame;
    f32 left;
    f32 key_rate;
    f32 rate;
    if (now < frame) {
        left = frame - now;
    } else {
        /* a frame passed: round the sequence's end, its keyframes in frames */
        f32 scale = 2.0f;
        if ((*(H_4E5030 *)&D_001A4BE0).anim_blending == 0) {
            scale = 0.5f / (*(H_4E5030 *)&D_001A4BE0).anim_key_rate;
        }
        left = frame + (scale * (*(H_4E5030 *)&D_001A4BE0).moby->cls->seqs[(*(H_4E5030 *)&D_001A4BE0).moby->seq]->frames - now);
    }
    if (ticks > 0.0f) {
        key_rate = (*(H_4E5030 *)&D_001A4BE0).anim_key_rate;
        if ((*(H_4E5030 *)&D_001A4BE0).anim_blending != 0) {
            key_rate = *(*(H_4E5030 *)&D_001A4BE0).moby->blend_rate;
        }
        rate = (factor * left) / (ticks * key_rate);
        if (step == -1.0f) {
            (*(H_4E5030 *)&D_001A4BE0).anim_rate = rate;
        } else {
            func_003C4138(&(*(H_4E5030 *)&D_001A4BE0).anim_rate, rate, step);
        }
    }
}
/* localdecomp:end func_L01_004E5030 */

/* localdecomp:start func_L01_004E5130 */
#include "vu0.h"
/* The hero's animation fields (include/structs/hero.h; this file declares D_001A4BE0 as G_4DD4B0). */
typedef struct {
    u8 pad_0[0xC08];
    s32 anim_flags;                /* 0xC08: & 2 probably the sequence's end (structs/hero.h) */
    u8 pad_C0C[0xC18 - 0xC0C];
    f32 anim_frame;                /* 0xC18 */
    f32 anim_step;                 /* 0xC1C: last tick's step */
} HeroAnim_4E5130;
extern G_4DD4B0 D_001A4BE0;
/* anim_table_over_step: frac(frame) x table[frame] + (step - frac(frame)) x table[frame - 1], from
   the hero's animation frame and last tick's step; frame - 1 wraps to the table's end, or is the
   last entry while anim_flags has 2. */
f32 func_L01_004E5130(f32 *table, s32 length) {
    HeroAnim_4E5130 *hero = (HeroAnim_4E5130 *)&D_001A4BE0;
    f32 frame = hero->anim_frame;
    f32 frac = frame - cvtsw_asm(cvtws_asm(frame));
    s32 key = (s32)frame;
    s32 last = length - 1;
    s32 prev = (key + last) % length;
    if (hero->anim_flags & 2) {
        prev = last;
    }
    return frac * table[key] + (hero->anim_step - frac) * table[prev];
}
/* localdecomp:end func_L01_004E5130 */

/* localdecomp:start func_L01_004E51A0 */
#include "vu0.h"
typedef struct { f32 v[4]; } __attribute__((aligned(16))) Vec_004E51A0;
extern Vec_004E51A0 D_001A4C70;
/* NOTE: file prototype at L01_004E2988.c:669 is void(void *); needs (void *, f32, f32, f32) */
void func_L01_004E51A0(void *pivot, f32 roll, f32 pitch, f32 yaw) {
    extern void func_0038D328(void *, void *);
    extern void func_0038D028(void *, void *, void *);
    extern void func_0038D640(void *, void *, void *);
    extern void func_003C48A8(void *, void *);
    Vec_004E51A0 local_pivot;
    Vec_004E51A0 pivot_before, pivot_after, shift;
    Vec_004E51A0 a[4], turn[4], angles;
    Vec_004E51A0 *matrix = a;
    *(u128_t *)&local_pivot = *(u128_t *)pivot;
    func_0038D328(matrix, &D_001A4C70);
    func_0038D028(&pivot_before, &local_pivot, matrix);
    angles.v[0]=roll; angles.v[1]=pitch; angles.v[2]=yaw;
    func_0038D328(turn, &angles);
    func_0038D640(matrix, matrix, turn);
    func_0038D028(&pivot_after, &local_pivot, matrix);
    vec_sub_ab(&shift, &pivot_before, &pivot_after);
    vec_add_ab((u8 *)&D_001A4C70 - 16, (u8 *)&D_001A4C70 - 16, &shift);
    func_003C48A8(matrix, &D_001A4C70);
}
/* localdecomp:end func_L01_004E51A0 */

/* localdecomp:start func_L01_004E5290 */
#include "vu0.h"
extern u8 D_001A71C4[];
extern void func_L01_004E51A0_004E5290(void *);

/* Turns the hero about a point above his position (0.6 u, or 0.35 u as body kind 1), using the
   angles the caller left in the float registers. */
void func_L01_004E5290(void) {
    vu0_v4 pivot;
    f32 pivot_height = 0.6f;
    qzero(&pivot);
    if (D_001A71C4[0] == 1) {
        pivot_height = 0.35f;
    }
    pivot.z = pivot_height;
    func_L01_004E51A0_004E5290(&pivot);
}
/* localdecomp:end func_L01_004E5290 */

/* localdecomp:start func_L01_004E52E0 */
/* Ps2EeAs reaches the joint numbers through $gp only if it knows before the use that the
   symbol is small data (retail's own file defined it there); gcc gives no size for it. */
__asm__(".extern D_L01_001DBFE8, 0");
typedef int u128_4E52E0 __attribute__((mode(TI)));
typedef struct {
    s32 count;
    u8 *joints[1];
} JointList_4E52E0;
typedef struct {
    u8 pad0[8];
    u8 joint_count;
    u8 pad9[0x1C - 9];
    JointList_4E52E0 *joint_list;
} MobyClass_4E52E0;
typedef struct {
    u8 pad0[0x10];
    u128_4E52E0 pos;
    u8 pad20[0x24 - 0x20];
    MobyClass_4E52E0 *cls;
    u8 pad28[0x2C - 0x28];
    f32 scale;
    u8 pad30[0xC0 - 0x30];
    u8 rotation[0x30];
} Moby_4E52E0;
typedef struct {
    u128_4E52E0 rows[4];
} Mtx_4E52E0;
extern s32 D_001A71A0[];
extern s32 D_L01_001E14E0[9] __attribute__((section(".sdata")));
extern s32 D_L01_001DBFE8[] __attribute__((section(".sdata")));
extern s32 D_L01_001D6694;
extern Mtx_4E52E0 D_L01_00251420[];
extern u128_4E52E0 D_L01_002F4820[];
extern E_4E1758 D_L01_00251A80[];
extern Mtx_4E52E0 D_001A5810[];
extern void func_L01_0040E388(void *mtx);
extern void func_L01_00440AD8(Moby_4E52E0 *moby);
extern void func_L01_00441740(void *anim, void *out, s32 joint_count);
extern void func_L01_00441558(s32 joint_count, Mtx_4E52E0 *world, f32 scale);
extern void func_0038CF68(void *dst, void *src, f32 scale);
extern void func_0038D570(void *dst, void *src);

/* hero_attach_matrices: poses the hero (his moby, or `moby`) into the scratchpad and copies
   nine of its joint matrices (joints 56, 55, 99, 93, 7, 5, 54, 3, 5, from D_L01_001DBFE8) to
   hero_attach_mats (D_001A5810), where his item mobys are placed. */
void func_L01_004E52E0(Moby_4E52E0 *moby) {
    u128_4E52E0 saved[2];
    Mtx_4E52E0 world;
    s32 i;

    if (moby == 0) {
        moby = (Moby_4E52E0 *)D_001A71A0[0];
    }
    /* the joints' matrix numbers, looked up once */
    if (D_L01_001E14E0[0] == 0) {
        u8 **joints = moby->cls->joint_list->joints;
        s32 j;
        for (j = 0; j < 9; j++) {
            u8 *joint = joints[D_L01_001DBFE8[j]];
            D_L01_001E14E0[j] = joint[joint[0] + 4];
        }
    }
    if (D_L01_001D6694 == 2 || D_L01_001D6694 == 6 || D_L01_001D6694 == 5) {
        func_L01_0040E388(&D_L01_00251420[0]);
        func_L01_0040E388(&D_L01_00251420[1]);
    } else {
        u128_4E52E0 *first = &D_L01_002F4820[0];
        u128_4E52E0 *second = &D_L01_002F4820[11];
        saved[0] = *first;
        saved[1] = *second;
        func_L01_0040E388(first);
        func_L01_0040E388(second);
    }
    func_L01_00440AD8(moby);
    /* his joint matrices, into the scratchpad */
    func_L01_00441740(D_L01_00251A80, (void *)0x70000000, moby->cls->joint_count);
    if (D_L01_001D6694 == 2 || D_L01_001D6694 == 6 || D_L01_001D6694 == 5) {
        func_0038CF68(&D_L01_00251420[0], &D_L01_00251420[0], 0.00999999978f);
        func_0038CF68(&D_L01_00251420[1], &D_L01_00251420[1], 0.00999999978f);
    } else {
        D_L01_002F4820[0] = saved[0];
        D_L01_002F4820[11] = saved[1];
    }
    /* to the world: his rotation, his position, his scale (1/1024 units) */
    func_0038D570(&world, moby->rotation);
    world.rows[3] = moby->pos;
    func_L01_00441558(moby->cls->joint_count, &world, moby->scale * 0.0009765625f);
    for (i = 0; i < 9; i++) {
        func_0038CD28((s32)&D_001A5810[i], (S_4DBFE8_Ent *)((Mtx_4E52E0 *)0x70000000 + D_L01_001E14E0[i]),
                      0x40);
    }
}
/* localdecomp:end func_L01_004E52E0 */

/* localdecomp:start func_L01_004E5520 */



extern E_4E1758 D_L01_00251A80[];
extern E_4E1758 D_L01_00251A88[];
extern E_4E1758 D_L01_00251A90[];
extern u64l func_L01_0040E8B0(u8 *, f32);

/* Builds a one-frame animation pose from the joints named in a negative-terminated list:
   rotations first (with extra_rotations identity entries appended), then scales that are not 1,
   then translations that differ from the class's own, and fills in the header counts and
   offsets. Entry 0 of the list is skipped. */
void func_L01_004E5520(s32 *joint_list, H_4E1758 *frame, u8 *moby_class, s32 extra_rotations) {
    u64l *dst;
    u64l *q;
    s32 rotation_count, scale_count, offset_count, j, k, rotation_bytes, i, scaled_count;
    u64l offset;

    frame->x10 = 0x7FFF000000000000;
    dst = frame->data;
    for (rotation_count = 1; joint_list[rotation_count] >= 0; rotation_count++) {
        *dst++ = D_L01_00251A80[joint_list[rotation_count]].a;
    }
    for (i = 0; i < extra_rotations; i++, rotation_count++) {
        *dst++ = 0x7FFF000000000000;
    }
    scale_count = 0;
    k = 1;
    rotation_bytes = rotation_count * 8;
    for (; joint_list[k] >= 0; k++) {
        u64l scale = D_L01_00251A88[joint_list[k]].a;
        if (scale != 0x100010001000) {
            *dst = scale;
            scale_count++;
            ((u16 *)dst)[3] = k | 0x8000;
            dst++;
        }
    }
    scaled_count = rotation_count + scale_count;
    offset_count = 0;
    for (j = 1; joint_list[j] >= 0; j++) {
        offset = D_L01_00251A90[joint_list[j]].a;
        if (offset != (func_L01_0040E8B0(*(u8 **)(moby_class + 24) + j * 16, 1.0f) & 0xFFFFFFFFFFFF)) {
            *dst = offset;
            offset_count++;
            ((u16 *)dst)[3] = j;
            dst++;
        }
    }
    if ((s32)dst & 0xF) {
        *dst++ = 0;
    }
    frame->h0 = 0;
    frame->h2 = 0;
    frame->h4 = 0;
    q = dst - 2;
    frame->h6 = ((s32)q - (s32)frame) >> 4;
    frame->h8 = rotation_bytes;
    frame->hA = scale_count;
    frame->hC = scaled_count * 8;
    frame->hE = offset_count;
}
/* localdecomp:end func_L01_004E5520 */

/* localdecomp:start func_L01_004E5748 */
typedef struct {
 u8 pad0[0x80]; f32 x; f32 y;
 u8 pad88[0x350-0x88]; f32 z;
 u8 pad354[0x9C4-0x354]; s16 counter;
} Hero_004E5748;
extern G_4DD4B0 D_001A4BE0;
/* Counts frames and, when the count passes the threshold, spawns a ripple on the water near the
   hero, then restarts the count at a random value below period. */
void func_L01_004E5748(s32 period, s32 threshold) {
 extern f32 func_003824E0(f32, f32);
 extern s32 func_00382468(s32);
 extern void func_L01_0046A938(f32 *, f32 *, s32, f32, f32);
 f32 position[4];
 f32 size;

 Hero_004E5748 *hero = (Hero_004E5748 *)&D_001A4BE0;
 hero->counter++;
 if (threshold < hero->counter) {
  f32 low = -0.05f;
  f32 high = 0.05f;
  position[0] = hero->x + func_003824E0(low, high);
  position[1] = hero->y + func_003824E0(low, high);
  position[2] = hero->z;
  size = func_003824E0(0.4f, 0.6f);
  func_L01_0046A938(position, &hero->z, -1, size, 5250.0f);
  hero->counter = func_00382468(period);
 }
}
/* localdecomp:end func_L01_004E5748 */

/* localdecomp:start func_L01_004E5840 */
extern G_4DD4B0 D_001A4BE0;
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern void func_L01_0046ABC0(f32 *, f32 *, f32 *, f32, f32);

/* Every time the frame count passes the threshold, spawns a particle on each side of the hero at
   the water surface, 45 degrees off his facing, drifting outward and back: probably a swimming
   wake. */
void func_L01_004E5840(char *period, int threshold)
{
    f32 velocity[4] __attribute__((aligned(16)));
    f32 position[4] __attribute__((aligned(16)));
    f32 side_angle;
    f32 size;
    f32 spin;
    int ticks;
    int i;

    ticks = (*(G_004E5840 *)&D_001A4BE0).counter + 1;
    (*(G_004E5840 *)&D_001A4BE0).counter = ticks;
    if (threshold < (s16)ticks) {
        for (i = 0; i < 2; i++) {
            if (i == 0)
                side_angle = func_0038DAB8((*(G_004E5840 *)&D_001A4BE0).angle, 0.785398006f);
            else
                side_angle = func_0038DB00((*(G_004E5840 *)&D_001A4BE0).angle, 0.785398006f);
            velocity[0] = func_0038D098(side_angle) * 0.0120000007f;
            velocity[1] = func_0038D0B0(side_angle) * 0.0120000007f;
            position[0] = (*(G_004E5840 *)&D_001A4BE0).x + velocity[0] * 18.0f;
            position[1] = (*(G_004E5840 *)&D_001A4BE0).y + velocity[1] * 18.0f;
            position[2] = (*(G_004E5840 *)&D_001A4BE0).z;
            velocity[2] = 0.0f;
            velocity[0] = velocity[0] - func_0038D098((*(G_004E5840 *)&D_001A4BE0).angle) * 0.0300000012f;
            velocity[1] = velocity[1] - func_0038D0B0((*(G_004E5840 *)&D_001A4BE0).angle) * 0.0300000012f;
            size = func_003824E0(0.4f, 0.5f);
            spin = i == 0 ? 2.0f : -2.0f;
            func_L01_0046ABC0(position, velocity, &(*(G_004E5840 *)&D_001A4BE0).z, size, spin);
            (*(G_004E5840 *)&D_001A4BE0).counter = period == 0 ? 0 : func_00382468((int)period);
        }
    }
}
/* localdecomp:end func_L01_004E5840 */

/* localdecomp:start func_L01_004E5A20 */
extern Emit_004E5A20 D_001A4BE0_004E5A20;
extern f32 func_003824E0(f32, f32);
extern f32 func_00382538(void);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern s32 func_00382498(s32, s32);
extern s32 func_00382468(s32);
extern void func_L01_00468A68(f32 *, f32 *, s32, s32);

/* When the frame count passes the threshold, throws one falling drop up from just ahead of the
   hero with part of his velocity, then restarts the count at a random value below period. The
   drop's mode depends on whether the water is shallower than 0.25 u. */
void func_L01_004E5A20(int period, int threshold)
{
    Emit_004E5A20 *hero = &D_001A4BE0_004E5A20;
    f32 position[4];
    f32 velocity[4];
    f32 angle;
    f32 spread_speed;
    int lifetime;
    hero->counter++;
    if (threshold < hero->counter) {
        position[0] = hero->x + func_003824E0(-0.15f, 0.15f) + hero->vx * 8.0f;
        position[1] = hero->y + func_003824E0(-0.15f, 0.15f) + hero->vy * 8.0f;
        position[2] = hero->z + 0.1f;
        angle = func_00382538();
        spread_speed = func_003824E0(0.0f, 0.0600000024f);
        velocity[0] = func_0038D098(angle) * spread_speed + hero->vx * 0.75f;
        velocity[1] = func_0038D0B0(angle) * spread_speed + hero->vy * 0.75f;
        velocity[2] = func_003824E0(0.0600000024f,0.1300000101f);
        lifetime = func_00382498(90, 120);
        if (hero->water_depth < 0.25f)
            func_L01_00468A68(position, velocity, 3, lifetime);
        else
            func_L01_00468A68(position, velocity, 1, lifetime);
        D_001A4BE0_004E5A20.counter = func_00382468(period);
    }
}
/* localdecomp:end func_L01_004E5A20 */

/* localdecomp:start func_L01_004E5C08 */
typedef struct {
    u8 pad0[0x80]; f32 pos[4];
    u8 pad90[0x110-0x90]; f32 velocity[4];
    u8 pad120[0x170-0x120]; f32 speed;
    u8 pad174[0x25C0-0x174]; u8 *moby; s32 state;
} Hero_004E5C08;
/* Spawns count particles at the hero with a share of his velocity plus jitter: around his
   position (source 0), or alternately at two points of his moby (source 1 or 2). use_sparks
   picks a warm-tinted spark instead of a bubble. */
void func_L01_004E5C08(s32 count, s32 source, s32 use_sparks)
{
    extern f32 func_003824E0(f32, f32);
    extern void func_003C2F58(u8 *, s32, u128_t *);
    extern void func_0038CE20(f32 *, f32 *, f32);
    extern void func_L01_00467688(f32 *, void *, f32);
    extern void func_L01_00468678(f32 *, f32 *, f32, f32, s32);
    f32 position[4];
    f32 velocity[4];
    s32 i = 0;
    Hero_004E5C08 *hero;
    f32 *velocity_ptr;
    for (; i < count; i++) {
        hero = (Hero_004E5C08 *)&D_001A4BE0;
        if (source == 0) {
            position[0] = hero->pos[0] + func_003824E0(-0.1f, 0.1f);
            position[1] = hero->pos[1] + func_003824E0(-0.1f, 0.1f);
            position[2] = hero->pos[2] + func_003824E0(-0.5f, 0.1f);
        } else if (source == 1) {
            if ((i & 1) == 0) func_003C2F58(hero->moby, 0, (u128_t *)position);
            else func_003C2F58(hero->moby, 14, (u128_t *)position);
        } else if (source == 2) {
            if ((i & 1) == 0) func_003C2F58(hero->moby, 23, (u128_t *)position);
            else func_003C2F58(hero->moby, 22, (u128_t *)position);
        }
        *(u128_t *)velocity = *(u128_t *)((u8 *)&D_001A4BE0 + 0x110);
        if (hero->state == 51) func_0038CE20(velocity, velocity, 1.15f);
        else func_0038CE20(velocity, velocity, 0.7f);
        velocity_ptr = velocity;
        velocity[0] += func_003824E0(-0.008f, 0.008f);
        velocity[1] += func_003824E0(-0.008f, 0.008f);
        velocity[2] += func_003824E0(-0.020000001f, 0.0f);
        if (use_sparks) {
            void *matrix = hero->moby + 0xC0;
            f32 speed = func_003824E0(0.7f, 1.1f);
            func_L01_00467688(position, matrix, hero->speed * speed);
        } else {
            f32 speed = func_003824E0(4200.0f, 7350.0f);
            func_L01_00468678(position, velocity_ptr, speed, -1.0f, 0x88A0A0A0);
        }
    }
}
/* localdecomp:end func_L01_004E5C08 */

/* localdecomp:start func_L01_004E5EB8 */
typedef struct { f32 x,y,z,w; } __attribute__((aligned(16))) Vec_004E5EB8;
extern G_4DD4B0 D_001A4BE0;
/* Water splash around the hero: optionally a ring at the water height, then ripples within 0.3 u
   of him and drops thrown upward at random angles. */
void func_L01_004E5EB8(s32 ripple_count, s32 drop_count, s32 ring) {
    extern void func_L01_003016B0(void *, s32, f32, f32);
    extern f32 func_003824E0(f32, f32);
    extern f32 func_00382538(void);
    extern f32 func_0038D098(f32);
    extern f32 func_0038D0B0(f32);
    extern s32 func_00382468(s32);
    extern s32 func_00382498(s32, s32);
    extern void func_L01_0046A938(f32 *, f32 *, s32, f32, f32);
    extern void func_L01_00468A68(f32 *, f32 *, s32, s32);
    f32 v[4] __attribute__((aligned(16)));
    Vec_004E5EB8 position;
    f32 angle, radius, size;
    s32 mode, life;
    s32 n;
    if(ring) {
        f32 *hero_pos=(f32 *)((u8 *)&D_001A4BE0+0x80);
        *(u128_t *)v=*(u128_t *)hero_pos;
        v[2]=hero_pos[0x2D0/4];
        func_L01_003016B0(v,3,2.25f,1.025f);
    }
    if(ripple_count>0) {
        G_004E5840 *hero=(G_004E5840 *)&D_001A4BE0;
        do {
            v[0]=hero->x+func_003824E0(-0.3f,0.3f);
            v[1]=hero->y+func_003824E0(-0.3f,0.3f);
            v[2]=hero->z;
            size=func_003824E0(0.3f,0.6f);
            func_L01_0046A938(v,&hero->z,-1,size,5250.0f);
            ripple_count--;
        } while(ripple_count);
    }
    {
        for(n=0;n<drop_count;n++) {
            G_004E5840 *hero=(G_004E5840 *)&D_001A4BE0;
            angle=func_00382538();
            radius=func_003824E0(0.0f,0.0600000024f);
            v[0]=func_0038D098(angle)*radius;
            v[1]=func_0038D0B0(angle)*radius;
            v[2]=func_003824E0(0.0600000024f,0.1600000113f);
            position.x=hero->x+v[0]*8.0f;
            position.y=hero->y+v[0]*8.0f;
            position.z=hero->z-func_003824E0(0.0f,0.2f);
            mode=func_00382468(2);
            life=func_00382498(90,120);
            func_L01_00468A68((f32 *)&position,v,mode,life);
        }
    }
}
/* localdecomp:end func_L01_004E5EB8 */

/* localdecomp:start func_L01_004E60E8 */
typedef struct {
    u8 p0[0x80]; s128 position; f32 rotation[4];
    u8 pA0[0x1B8-0xA0]; s32 timer;
    u8 p1BC[0x4EC-0x1BC]; s16 puff_timer; s16 spark_timer;
} Hero_004E60E8;
extern s16 D_001A50CE[];
/* Effects on two countdown timers: the first throws a falling spark sideways from the hero every
   2 or 3 frames; the second bursts 57 orange smoke puffs from him every 2 to 6 frames, fading
   over the first 33 frames of the state. Probably the burning effect. */
void func_L01_004E60E8(void) {
    extern s32 func_0038CB00(void *);
    extern f32 func_L01_00443A18(f32, f32);
    extern void func_L01_00466F50(f32 *, f32 *, s32, f32, f32);
    extern void func_00382760(f32 *, f32, f32, f32);
    extern void func_L01_004637C8(f32 *, f32 *, s32, s32, s32, s32, s32, s32);
    f32 position[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    s16 *spark_timer = D_001A50CE;
    f32 angle, radius, fade, alpha, r1, r2;
    s32 color, a, b, i;
    s32 intensity;
    if (func_0038CB00(spark_timer)) {
        Hero_004E60E8 *hero = (Hero_004E60E8 *)((u8 *)spark_timer - 0x4EE);
        *(s128 *)position = *(s128 *)((u8 *)spark_timer - 0x46E);
        angle = func_0038DAB8(hero->rotation[2], 1.5707964f);
        radius = func_L01_00443A18(0.004f, 0.014f);
        velocity[0] = func_0038D098(angle) * radius;
        velocity[1] = func_0038D0B0(angle) * radius;
        velocity[2] = 0.0f;
        velocity[3] = -0.003200000152f;
        func_L01_00466F50(position, velocity, 0, -1.0f, velocity[2]);
        hero->spark_timer = func_00382498(2, 3);
    }
    if (func_0038CB00(spark_timer - 1)) {
        s128 *hero_pos;
        f32 *puff_velocity;
        fade = (f32)(33 - *(s32 *)((u8 *)spark_timer - 0x336)) / 33.0f;
        if (fade > 1.0f) fade = 1.0f;
        if (fade < 0.0f) fade = 0.0f;
        intensity = (s32)(fade * 240.0f);
        if (intensity > 160) intensity = 160;
        if (intensity < 32) intensity = 32;
        color = (intensity << 24) | 0xC0F0;
        hero_pos = (s128 *)((u8 *)spark_timer - 0x46E);
        puff_velocity = velocity;
        for (i = 56; i >= 0; i--) {
            a = (s32)(func_003824E0(4200.0f, 7350.0f) / 1000.0f);
            b = (s32)(func_003824E0(21000.0f, 31500.001953125f) / 1000.0f);
            alpha = func_003824E0(0.003000000259f, 0.01140000112f);
            *(s128 *)position = *hero_pos;
            r1 = func_00382538();
            r2 = func_00382538();
            func_00382760(puff_velocity, alpha, r1, r2);
            func_L01_004637C8(position, puff_velocity, color, 0x70F0, 33, a, b, 1);
        }
        ((Hero_004E60E8 *)&D_001A4BE0)->puff_timer = func_00382498(2, 6);
    }
}
/* localdecomp:end func_L01_004E60E8 */

/* localdecomp:start func_L01_004E6390 */
extern S_4DC790 D_L01_002F4540[];
/* Sets the gain and damping of the hero's root joint spring. */
void func_L01_004E6390(f32 gain, f32 damping) {
    (*(S_004E25C8 *)&D_L01_002F4540).a = gain;
    (*(S_004E25C8 *)&D_L01_002F4540).b = damping;
}
/* localdecomp:end func_L01_004E6390 */

/* localdecomp:start func_L01_004E63A8 */
extern S_4DC790 D_L01_002F4540[];
/* Sets the gain and damping of the hero's waist joint spring. */
void func_L01_004E63A8(f32 gain, f32 damping) {
    (*(S_004E25E0 *)&D_L01_002F4540).a = gain;
    (*(S_004E25E0 *)&D_L01_002F4540).b = damping;
}
/* localdecomp:end func_L01_004E63A8 */

/* localdecomp:start func_L01_004E63C0 */
extern S_4DC790 D_L01_002F4540[];
/* Sets the gain and damping of the hero's chest joint spring. */
void func_L01_004E63C0(f32 gain, f32 damping) {
    (*(S_004E25F8 *)&D_L01_002F4540).a = gain;
    (*(S_004E25F8 *)&D_L01_002F4540).b = damping;
}
/* localdecomp:end func_L01_004E63C0 */

/* localdecomp:start func_L01_004E63D8 */
extern S_4DC790 D_L01_002F4540[];
/* Sets the gain and damping of the hero's neck joint spring. */
void func_L01_004E63D8(f32 gain, f32 damping) {
    (*(S_004E2610 *)&D_L01_002F4540).a = gain;
    (*(S_004E2610 *)&D_L01_002F4540).b = damping;
}
/* localdecomp:end func_L01_004E63D8 */

/* localdecomp:start func_L01_004E63F0 */
extern void func_L01_00511038(char *target, int mode, float value, float zero, float scale);
extern int func_003D3CB0(char *first, char *second, int mode, int flag, int extra);
extern float func_0038CF00(char *source, short *table);
extern short D_L01_001EAA20[];
extern float D_001A4E64 __attribute__((section(".data")));

/* from rac2-decomp's func_L00_002AB108, renamed */
int func_L01_004E63F0(float *distance, float height, float reach)
{
    char line[32];
    func_L01_00511038(line, 1, D_001A4E64 - 0.02f, 0.0f, height);
    func_L01_00511038(line + 16, 1, reach, 0.0f, height);
    if (func_003D3CB0(line, line + 16, 2, 0, 0)) {
        if (distance)
            *distance = func_0038CF00(line, D_L01_001EAA20);
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L01_004E63F0 */

/* localdecomp:start func_L01_004E64C0 */
typedef struct {
    u8 pad0[0x60];
    f32 target_x;
    f32 target_y;
    f32 target_z;
    u8 pad6C[0xA4 - 0x6C];
    f32 gain;
    f32 damping;
    f32 one;
} Spring_4E64C0;
/* the hero's joint springs (43, from D_L01_002F4540) */
typedef struct {
    Spring_4E64C0 root;
    Spring_4E64C0 waist;
    Spring_4E64C0 others[6];
    Spring_4E64C0 other_clavicle;
    Spring_4E64C0 gun_clavicle;
} Springs_4E64C0;
typedef struct {
    u8 pad0[0x204];
    f32 radius;
} HeroPos_4E64C0;
typedef struct {
    u8 pad0[0x222];
    s16 no_gun_raise;
    u8 pad224[0x15A0 - 0x224];
    f32 look_cam_pitch;
    u8 pad15A4[0x16B0 - 0x15A4];
    s32 camera_mode;
    u8 pad16B4[0x25E9 - 0x16B4];
    u8 firing;
    u8 pad25EA[0x25EC - 0x25EA];
    u8 hold_type; /* 0 none, 1 one hand, 2 both */
    u8 pad25ED[0x25F0 - 0x25ED];
    u8 no_hold; /* on ledges */
    u8 pad25F1[0x2874 - 0x25F1];
    s16 gun_arm_raised;
} H_4E64C0;
extern HeroPos_4E64C0 D_001A4C60;
extern s32 D_L01_001EAA18[];
extern s32 func_003C4B50(s32 moby);
extern int func_L01_004E63F0(float *out, float scale, float amount);

/* hero_gun_arm_raise: with a gun in hand, a ray 0.57 u up (0.7 firing) to 1.3 u ahead; a hit
   raises the gun arm by -70 deg x 1.25 x (1.3 - d) / 1.3, clamped to -30..-70 deg, and sets
   gun_arm_raised. In lock-strafe the arm follows the camera pitch (-80..45 deg) instead. Past
   35 deg the waist bends back for the rest; items 0x3F and 0x97 roll the arm too. */
void func_L01_004E64C0(void) {
    f32 pitch;
    f32 roll;
    f32 height;
    s32 item;

    (*(H_4E64C0 *)&D_001A4BE0).gun_arm_raised = 0;
    if ((*(H_4E64C0 *)&D_001A4BE0).hold_type == 0 || (*(H_4E64C0 *)&D_001A4BE0).no_gun_raise != 0 ||
        (*(H_4E64C0 *)&D_001A4BE0).no_hold != 0) {
        return;
    }
    /* the ray: 0.57 u up, 0.7 firing, to 1.3 u ahead */
    height = (*(H_4E64C0 *)&D_001A4BE0).firing ? 0.699999988f : 0.569999993f;
    pitch = 0.0f;
    if (func_L01_004E63F0(0, height, 1.29999995f)) {
        /* firing with a target that passes func_003C4B50, the arm stays level but raised */
        if (!(*(H_4E64C0 *)&D_001A4BE0).firing || D_L01_001EAA18[0] == 0 || !func_003C4B50(D_L01_001EAA18[0])) {
            f32 d = func_0038CF00((char *)&D_001A4C60, D_L01_001EAA20) - D_001A4C60.radius;
            pitch = (1.29999995f - d) / 1.29999995f * 1.25f * -1.22173047f;
            if (pitch > -0.52359879f) {
                pitch = -0.52359879f;
            }
            if (pitch < -1.22173047f) {
                pitch = -1.22173047f;
            }
        }
        (*(H_4E64C0 *)&D_001A4BE0).gun_arm_raised = 1;
    }
    /* lock-strafe: the camera's pitch, where it raises the arm more */
    if ((*(H_4E64C0 *)&D_001A4BE0).camera_mode == 1) {
        f32 down = -1.39626336f;
        f32 up = 0.785398185f;
        f32 camera = (*(H_4E64C0 *)&D_001A4BE0).look_cam_pitch;
        if ((*(H_4E64C0 *)&D_001A4BE0).gun_arm_raised == 0 || camera < pitch) {
            pitch = camera;
            if (pitch > up) {
                pitch = up;
            } else if (pitch < down) {
                pitch = down;
            }
            (*(H_4E64C0 *)&D_001A4BE0).gun_arm_raised = 0;
        }
    }
    if (pitch == 0.0f) {
        return;
    }
    /* past 35 deg up the waist bends back for the rest */
    if (pitch < -0.610865235f) {
        (*(Springs_4E64C0 *)D_L01_002F4540).waist.gain = 0.0720000044f;
        (*(Springs_4E64C0 *)D_L01_002F4540).waist.damping = 0.432000041f;
        (*(Springs_4E64C0 *)D_L01_002F4540).waist.target_y = func_0038DB00(pitch, -0.610865235f);
        pitch = -0.610865235f;
    }
    (*(Springs_4E64C0 *)D_L01_002F4540).gun_clavicle.gain = 0.0720000044f;
    (*(Springs_4E64C0 *)D_L01_002F4540).gun_clavicle.damping = 0.432000041f;
    roll = 0.0f;
    item = func_L01_004E9238(0);
    /* items 0x3F and 0x97 roll the arm too */
    if (item == 0x3F || item == 0x97) {
        roll = pitch * 0.00997330993f;
        if (roll > 0.69813168f) {
            roll = 0.69813168f;
        }
    }
    (*(Springs_4E64C0 *)D_L01_002F4540).gun_clavicle.target_y = pitch;
    (*(Springs_4E64C0 *)D_L01_002F4540).gun_clavicle.target_x = roll;
    /* a gun in both hands: the other clavicle too */
    if ((*(H_4E64C0 *)&D_001A4BE0).hold_type == 2) {
        (*(Springs_4E64C0 *)D_L01_002F4540).other_clavicle.gain = (*(Springs_4E64C0 *)D_L01_002F4540).gun_clavicle.gain;
        (*(Springs_4E64C0 *)D_L01_002F4540).other_clavicle.damping = (*(Springs_4E64C0 *)D_L01_002F4540).gun_clavicle.damping;
        (*(Springs_4E64C0 *)D_L01_002F4540).other_clavicle.target_y = pitch;
        (*(Springs_4E64C0 *)D_L01_002F4540).other_clavicle.target_x = roll;
    }
}
/* localdecomp:end func_L01_004E64C0 */

/* localdecomp:start func_L01_004E67C0 */
/* Clears the hero's glance pitch and yaw and the four pairs of values at +0x1194. */
void func_L01_004E67C0(void) {
    u8 *hero = (u8 *)&D_001A4BE0;
    u8 *pair;
    s32 i;

    *(s32 *)(hero + 0x1174) = 0;
    *(s32 *)(hero + 0x1178) = 0;
    pair = hero;
    for (i = 3; i >= 0; i--) {
        *(s32 *)(pair + 0x1194) = 0;
        *(s32 *)(pair + 0x1198) = 0;
        pair += 0x10;
    }
}
/* localdecomp:end func_L01_004E67C0 */

/* localdecomp:start func_L01_004E67F8 */
typedef struct {
    u8 pad0[0x60];
    f32 target_x;
    f32 target_y;
    f32 target_z;
    u8 pad6C[0xA4 - 0x6C];
    f32 gain;
    f32 damping;
    f32 one; /* the joint's scale */
} Spring_4E67F8;
/* the hero's joint springs (43, from D_L01_002F4540) */
typedef struct {
    Spring_4E67F8 root;
    Spring_4E67F8 waist;
    Spring_4E67F8 chest;
    Spring_4E67F8 neck;
    Spring_4E67F8 others[13];
    Spring_4E67F8 head;
    Spring_4E67F8 clank;
} Springs_4E67F8;
typedef struct {
    u8 pad0[0x43];
    u8 sequence;
} Moby_4E67F8;
typedef struct {
    u8 pad0[0x1E8];
    s32 idle_time;
    u8 pad1EC[0x208 - 0x1EC];
    s16 fidget_gap;
    u8 pad20A[0x298 - 0x20A];
    f32 wall_height;
    u8 pad29C[0x2A8 - 0x29C];
    f32 wall_distance;
    f32 wall_clearance;
    s32 wall_valid;
    u8 pad2B4[0xBD8 - 0x2B4];
    s32 gun_target;
    u8 padBDC[0x1174 - 0xBDC];
    f32 glance_pitch;
    f32 glance_yaw;
    u8 pad117C[0x1180 - 0x117C];
    s32 glance_timer;
    f32 glance_gain;
    f32 glance_damping;
    u8 pad118C[0x12F4 - 0x118C];
    s32 back_clank;
    u8 pad12F8[0x25C0 - 0x12F8];
    Moby_4E67F8 *hero_moby;
    s32 state;
    u8 pad25C8[0x25E9 - 0x25C8];
    u8 firing;
    u8 pad25EA[0x27FC - 0x25EA];
    s32 look_at;
} H_4E67F8;
extern u8 D_001D5470; /* a cheat: a big Clank */
extern u8 D_001D5472; /* a cheat: a big head */
__asm__(".extern D_L01_001DBD38, 4");
extern f32 D_L01_001DBD38 __attribute__((section(".sdata"))); /* the head's scale */
extern f32 D_L01_001DBD3C __attribute__((section(".sdata"))); /* Clank's scale */
extern f32 func_003C4138(f32 *, f32, f32);
extern void func_L01_004E67C0(void);
extern void func_L01_004E63A8(f32 a, f32 b);
extern void func_L01_004E63D8(f32 a, f32 b);
extern s32 func_00382498(s32, s32);
extern s32 func_L01_004E9238(s32 slot);
extern s32 func_0038CAD0(s32 *timer);
extern f32 func_003824E0(f32, f32);
extern f32 func_L01_00443A18(f32 a, f32 b);
extern f32 func_003C4088(f32 a, f32 b, f32 t);

/* hero_idle_glance: idle glances on the neck and waist springs at random targets and times;
   firing or with a gun target, zeroes them (gains 0.0432, 0.288); facing a wall close ahead,
   looks up at it. */
void func_L01_004E67F8(void) {
    s32 turn_waist;
    f32 pitch;
    f32 cap;
    f32 t;
    s32 timer;

    if (D_001D5470 != 0 && (*(H_4E67F8 *)&D_001A4BE0).back_clank != 0) {
        (*(Springs_4E67F8 *)D_L01_002F4540).clank.one = D_L01_001DBD3C;
    }
    (*(Springs_4E67F8 *)D_L01_002F4540).head.one = D_L01_001DBD38;
    if (D_001D5472 != 0) {
        func_003C4138(&D_L01_001DBD38, 1.57000005f, 0.0500000007f);
    } else {
        func_003C4138(&D_L01_001DBD38, 0.875f, 0.0500000007f);
    }
    if ((*(H_4E67F8 *)&D_001A4BE0).idle_time <= 16) {
        return;
    }
    if ((*(H_4E67F8 *)&D_001A4BE0).firing != 0 || (*(H_4E67F8 *)&D_001A4BE0).gun_target != 0) {
        func_L01_004E67C0();
        func_L01_004E63D8(0.0432000011f, 0.288000017f);
        func_L01_004E63A8(0.0432000011f, 0.288000017f);
        (*(H_4E67F8 *)&D_001A4BE0).glance_timer = func_00382498(75, 100);
        (*(H_4E67F8 *)&D_001A4BE0).fidget_gap = func_00382498(75, 100);
        return;
    }
    /* a wall close ahead: looks up at it */
    if ((*(H_4E67F8 *)&D_001A4BE0).wall_valid != 0 && (*(H_4E67F8 *)&D_001A4BE0).wall_distance > 1.39999998f &&
        (*(H_4E67F8 *)&D_001A4BE0).wall_height > 1.0f) {
        func_L01_004E63D8(0.0216000006f, 0.432000041f);
        /* 11 deg and 1.5 deg a unit away, at most 27 deg */
        pitch = (*(H_4E67F8 *)&D_001A4BE0).wall_distance * 1.5f * 0.0174532924f + 0.191986218f;
        if (pitch > 0.471238881f) {
            pitch = 0.471238881f;
        }
        cap = (1.0f - (*(H_4E67F8 *)&D_001A4BE0).wall_clearance) * 35.0f * 0.0174532924f;
        if (cap < pitch) {
            pitch = cap;
        }
        (*(Springs_4E67F8 *)D_L01_002F4540).neck.target_y = pitch;
        func_L01_004E63A8(0.0115200011f, 0.432000041f);
        (*(Springs_4E67F8 *)D_L01_002F4540).waist.target_y = (*(Springs_4E67F8 *)D_L01_002F4540).neck.target_y * 0.699999988f;
        return;
    }
    turn_waist = func_L01_004E9238(0) != 0x2F;
    if ((*(H_4E67F8 *)&D_001A4BE0).state != 0) {
        return;
    }
    if (!((*(H_4E67F8 *)&D_001A4BE0).hero_moby->sequence < 3 || (*(H_4E67F8 *)&D_001A4BE0).hero_moby->sequence == 0x35) ||
        (*(H_4E67F8 *)&D_001A4BE0).look_at != 0) {
        return;
    }
    if ((*(H_4E67F8 *)&D_001A4BE0).hero_moby->sequence == 1 || (*(H_4E67F8 *)&D_001A4BE0).hero_moby->sequence == 2) {
        (*(H_4E67F8 *)&D_001A4BE0).glance_timer = func_00382498(33, 58);
    }
    /* a new glance when the timer runs out */
    if (func_0038CAD0(&(*(H_4E67F8 *)&D_001A4BE0).glance_timer) != 0) {
        (*(H_4E67F8 *)&D_001A4BE0).glance_pitch = -func_003824E0(-0.157079637f, 0.436332315f);
        if ((*(H_4E67F8 *)&D_001A4BE0).wall_height < 1.5f) {
            (*(H_4E67F8 *)&D_001A4BE0).glance_yaw = func_L01_00443A18(0.872664630f, 1.22173047f);
        } else {
            (*(H_4E67F8 *)&D_001A4BE0).glance_yaw = func_L01_00443A18(0.349065840f, 0.994837642f);
        }
        t = func_003824E0(0.0f, 1.0f);
        (*(H_4E67F8 *)&D_001A4BE0).glance_gain = func_003C4088(0.0149999997f, 0.00700000022f, t);
        (*(H_4E67F8 *)&D_001A4BE0).glance_damping = func_003C4088(0.289999992f, 0.300000012f, t);
        /* 75-167 frames to the next, and up to 67 more the longer it lasts */
        timer = func_00382498(75, 167);
        t *= 67.0f;
        (*(H_4E67F8 *)&D_001A4BE0).glance_timer = timer + (s32)t;
    }
    if ((*(H_4E67F8 *)&D_001A4BE0).hero_moby->sequence == 1 || (*(H_4E67F8 *)&D_001A4BE0).hero_moby->sequence == 2) {
        if ((*(H_4E67F8 *)&D_001A4BE0).glance_yaw > 0.349065840f) {
            (*(H_4E67F8 *)&D_001A4BE0).glance_yaw = 0.349065840f;
        } else if ((*(H_4E67F8 *)&D_001A4BE0).glance_yaw < -0.349065840f) {
            (*(H_4E67F8 *)&D_001A4BE0).glance_yaw = -0.349065840f;
        }
        if ((*(H_4E67F8 *)&D_001A4BE0).glance_pitch > 0.261799395f) {
            (*(H_4E67F8 *)&D_001A4BE0).glance_pitch = 0.261799395f;
        }
        if ((*(H_4E67F8 *)&D_001A4BE0).glance_pitch < 0.0f) {
            (*(H_4E67F8 *)&D_001A4BE0).glance_pitch = 0.0f;
        }
    }
    func_L01_004E63D8((*(H_4E67F8 *)&D_001A4BE0).glance_gain, (*(H_4E67F8 *)&D_001A4BE0).glance_damping);
    (*(Springs_4E67F8 *)D_L01_002F4540).neck.target_z = (*(H_4E67F8 *)&D_001A4BE0).glance_yaw;
    (*(Springs_4E67F8 *)D_L01_002F4540).neck.target_y = (*(H_4E67F8 *)&D_001A4BE0).glance_pitch;
    if (turn_waist) {
        func_L01_004E63A8(0.0115200011f, 0.432000041f);
        (*(Springs_4E67F8 *)D_L01_002F4540).waist.target_z = (*(Springs_4E67F8 *)D_L01_002F4540).neck.target_z * 0.519999981f;
        (*(Springs_4E67F8 *)D_L01_002F4540).waist.target_y = (*(Springs_4E67F8 *)D_L01_002F4540).neck.target_y * 0.550000012f;
    }
}
/* localdecomp:end func_L01_004E67F8 */

/* localdecomp:start func_L01_004E6D10 */
/* Does nothing. */
void func_L01_004E6D10(void) {

}
/* localdecomp:end func_L01_004E6D10 */

/* localdecomp:start func_L01_004E6D18 */
/* The pitch's fabs is the game's fabs_asm (include/vu0.h): retail loads the 50 deg limit before
   the abs.s and keeps it out of the delay slot. */
#include "vu0.h"
typedef union {
    s128 q;
    struct {
        f32 x;
        f32 y;
        f32 z;
        f32 w;
    } v;
} V_4E6D18;
typedef struct {
    u8 pad0[0x60];
    f32 target_x;
    f32 target_y;
    f32 target_z;
    u8 pad6C[0xB0 - 0x6C];
} Spring_4E6D18;
/* the hero's joint springs (43, from D_L01_002F4540) */
typedef struct {
    Spring_4E6D18 root;
    Spring_4E6D18 waist;
    Spring_4E6D18 chest;
    Spring_4E6D18 neck;
} Springs_4E6D18;
/* a moby's damage record (func_00382348) */
typedef struct {
    u8 pad0[0x10];
    f32 height;
    u8 pad14[0x28 - 0x14];
    u8 range;
    u8 priority;
    u8 height8; /* in eighths of a unit */
} Damage_4E6D18;
typedef struct {
    u8 pad0[0x10];
    V_4E6D18 pos;
    u8 pad20[0x43 - 0x20];
    u8 sequence;
} Moby_4E6D18;
typedef struct {
    u8 pad0[0x80];
    V_4E6D18 pos;
    V_4E6D18 rot;
    u8 padA0[0x1DC - 0xA0];
    s16 timer_1fc;
    u8 pad1DE[0xBD8 - 0x1DE];
    Moby_4E6D18 *gun_target;
    u8 padBDC[0x1430 - 0xBDC];
    Moby_4E6D18 *lockon_target;
    u8 pad1434[0x25C0 - 0x1434];
    Moby_4E6D18 *hero_moby;
    s32 state;
    u8 pad25C8[0x25CC - 0x25C8];
    s32 state_type;
    u8 pad25D0[0x25E9 - 0x25D0];
    u8 firing;
    u8 pad25EA[0x27FC - 0x25EA];
    Moby_4E6D18 *look_at;
} H_4E6D18;
extern s32 D_L01_001DFB40; /* the frame counter */
extern Moby_4E6D18 *D_L01_0021E860[]; /* what he may look at, to a 0 */
extern Damage_4E6D18 *func_00382348(Moby_4E6D18 *moby);
extern f32 func_0038CF38(void *a, void *b);
extern f32 func_0038D160(f32 x, f32 y);
extern f32 func_0038DBA0(f32 a, f32 b);
extern f32 func_0038DB00(f32, f32);
extern void func_L01_005110E8(f32 forward, f32 left, f32 up, V_4E6D18 *out, s32 add_position);
extern void func_L01_00511158(s128 *, s128 *, f32);
extern int func_003D3CB0(char *first, char *second, int mode, int flag, int extra);
extern void func_L01_004E63A8(f32 a, f32 b);
extern void func_L01_004E63C0(f32 a, f32 b);
extern void func_L01_004E63D8(f32 a, f32 b);

/* hero_head_look: in state types 0, 1, 2, 4 and 7, turns the upper chest and waist to the
   gun's target (yaw within 59 deg, pitch from 25 deg up to 35 deg down), or the neck to the
   nearest thing on the look-at list, picked every 7th frame. */
void func_L01_004E6D18(void) {
    s32 gun;
    s32 i;
    Moby_4E6D18 *moby;
    Moby_4E6D18 *best;
    Damage_4E6D18 *record;
    Moby_4E6D18 *aim;
    Damage_4E6D18 *aim_record;
    f32 best_score;
    f32 best_priority;
    f32 distance;
    f32 yaw;
    f32 pitch;
    f32 score;
    f32 turn;
    f32 tilt;
    f32 priority;
    V_4E6D18 target;
    V_4E6D18 eye;

    /* a gun target, unless locked on to something */
    gun = (*(H_4E6D18 *)&D_001A4BE0).gun_target != 0 && (*(H_4E6D18 *)&D_001A4BE0).lockon_target == 0;
    if ((*(H_4E6D18 *)&D_001A4BE0).state_type != 1 && (*(H_4E6D18 *)&D_001A4BE0).state_type != 4 &&
        (*(H_4E6D18 *)&D_001A4BE0).state_type != 2 && (*(H_4E6D18 *)&D_001A4BE0).state_type != 7 &&
        (*(H_4E6D18 *)&D_001A4BE0).state_type != 0) {
        (*(H_4E6D18 *)&D_001A4BE0).gun_target = 0;
        (*(H_4E6D18 *)&D_001A4BE0).look_at = 0;
        return;
    }
    if ((*(H_4E6D18 *)&D_001A4BE0).state == 0x2E) {
        return;
    }
    if ((*(H_4E6D18 *)&D_001A4BE0).firing != 0) {
        (*(H_4E6D18 *)&D_001A4BE0).look_at = 0;
    }
    if (!gun) {
        if ((*(H_4E6D18 *)&D_001A4BE0).hero_moby->sequence == 0x4A) {
            return;
        }
        /* every 7th frame, the best thing to look at */
        if (D_L01_001DFB40 % 7 == 0) {
            best_score = 100000000.0f;
            best_priority = 0.0f;
            best = 0;
            for (i = 0; (moby = D_L01_0021E860[i]) != 0; i++) {
                record = func_00382348(moby);
                if (record == 0) {
                    continue;
                }
                distance = func_0038CF38(&(*(H_4E6D18 *)&D_001A4BE0).pos, &moby->pos);
                if (distance > record->range) {
                    continue;
                }
                /* within 90 deg of where he faces */
                yaw = func_0038DBA0(func_0038D160(moby->pos.v.x - (*(H_4E6D18 *)&D_001A4BE0).pos.v.x,
                                                  moby->pos.v.y - (*(H_4E6D18 *)&D_001A4BE0).pos.v.y),
                                    (*(H_4E6D18 *)&D_001A4BE0).rot.v.z);
                if (yaw > 1.57079637f) {
                    continue;
                }
                /* and 50 deg up or down */
                pitch = func_0038D160(func_0038CF38(&moby->pos, &(*(H_4E6D18 *)&D_001A4BE0).pos),
                                      (*(H_4E6D18 *)&D_001A4BE0).pos.v.z - moby->pos.v.z);
                if (fabs_asm(pitch) > 0.872664630f) {
                    continue;
                }
                score = yaw * distance + distance;
                /* the one he looks at already is 1.5 u nearer */
                if (moby == (*(H_4E6D18 *)&D_001A4BE0).look_at) {
                    score -= 1.5f;
                    if (score < 0.0f) {
                        score = 0.0f;
                    }
                }
                priority = record->priority;
                if (priority > best_priority || score < best_score) {
                    if (best_priority < priority) {
                        best_priority = priority;
                    }
                    best_score = score;
                    best = moby;
                }
            }
            (*(H_4E6D18 *)&D_001A4BE0).look_at = best;
        }
        /* within 50 u, and nothing between */
        if ((*(H_4E6D18 *)&D_001A4BE0).look_at != 0 &&
            func_0038CF38(&(*(H_4E6D18 *)&D_001A4BE0).pos, &(*(H_4E6D18 *)&D_001A4BE0).look_at->pos) < 50.0f) {
            func_L01_005110E8(0.0f, 0.0f, 1.20000005f, &target, 1);
            eye = (*(H_4E6D18 *)&D_001A4BE0).look_at->pos;
            func_L01_00511158(&eye.q, &eye.q, 0.5f);
            if (func_003D3CB0((char *)&target, (char *)&eye, 2, 0, 0) != 0) {
                (*(H_4E6D18 *)&D_001A4BE0).look_at = 0;
            }
        }
    }
    if ((*(H_4E6D18 *)&D_001A4BE0).look_at != 0 || gun) {
        aim = (*(H_4E6D18 *)&D_001A4BE0).look_at;
        if (gun) {
            aim = (*(H_4E6D18 *)&D_001A4BE0).gun_target;
        }
        target = aim->pos;
        /* raised by its damage record's height */
        aim_record = func_00382348(aim);
        if (aim_record != 0) {
            if (gun) {
                target.v.z += aim_record->height;
            } else {
                target.v.z += aim_record->height8 * 0.125f;
            }
        }
        if (gun) {
            func_L01_005110E8(0.5f, 0.0f, 0.550000012f, &eye, 1);
        } else {
            func_L01_005110E8(0.300000012f, 0.0f, 0.850000024f, &eye, 1);
        }
        turn = func_0038DB00(func_0038D160(target.v.x - eye.v.x, target.v.y - eye.v.y), (*(H_4E6D18 *)&D_001A4BE0).rot.v.z);
        tilt = func_0038D160(func_0038CF38(&target, &eye), eye.v.z - target.v.z);
        if (turn > 1.02974427f) {
            turn = 1.02974427f; /* 59 deg */
        } else if (turn < -1.02974427f) {
            turn = -1.02974427f;
        }
        if (tilt > 0.610865235f) {
            tilt = 0.610865235f; /* 35 deg down */
        }
        if (tilt < -0.436332315f) {
            tilt = -0.436332315f; /* 25 deg up */
        }
        if ((*(H_4E6D18 *)&D_001A4BE0).timer_1fc >= 23) {
            if (turn > 0.296705961f) {
                turn = 0.296705961f; /* 17 deg */
            } else if (turn < -0.296705961f) {
                turn = -0.296705961f;
            }
            tilt = 0.0f;
        }
        if (gun) {
            func_L01_004E63C0(0.0532800034f, 0.432000041f);
            (*(Springs_4E6D18 *)D_L01_002F4540).chest.target_z = turn;
            func_L01_004E63A8(0.0532800034f, 0.432000041f);
            (*(Springs_4E6D18 *)D_L01_002F4540).waist.target_y = tilt;
        } else {
            func_L01_004E63D8(0.0302400012f, 0.388800025f);
            (*(Springs_4E6D18 *)D_L01_002F4540).neck.target_y = tilt;
            (*(Springs_4E6D18 *)D_L01_002F4540).neck.target_z = turn * 0.75f;
            func_L01_004E63C0(0.0201600008f, 0.432000041f);
            (*(Springs_4E6D18 *)D_L01_002F4540).chest.target_z = (*(Springs_4E6D18 *)D_L01_002F4540).neck.target_z * 0.25f;
        }
    }
    (*(H_4E6D18 *)&D_001A4BE0).gun_target = 0;
}
/* localdecomp:end func_L01_004E6D18 */
