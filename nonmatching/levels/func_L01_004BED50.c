/* w12n (2026-12-02): rewritten in the style of the matched sister func_L01_004C3EB8 (L01_004C21D0.c).
 * Needs the line '-O2 -G8 -fopt-stack -mno-check-zero-division @ps2as' (file cut 0x4BED50-0x4BF4D0, 8-aligned at all 34
 * places) and divs row 'func_L01_004BED50 0 2 0 0'. check.py: 353 (L01) / 351 (L02, L14, L36); was 449. Aligned diff
 * lines 231 (was 468); 10 of them are the unresolved soft-double jal targets.
 * Fixed: tex id as its own variable set in an if/else chain (each arm sets $a0, as retail); table row as
 * (D_L01_002C5600 + k)->f38 (keeps lhu 0x38); 358.0f (not 359) and 0.80769235f (0x3F4EC4ED); func_0038E7E8 with the
 * frontbin prototype (unsigned long col, char *, s32, s32, s32, unsigned long, six floats): 0x80808080 now built as
 * retail (ori/dsll/ori); branch 1 y as (flag ? (f32)(ty+4) : (f32)ty) / D_L01_001DC0EC, a fresh ty (not yy), gives
 * retail's real branch, the DC0EC load in the beqz slot, the DC0E8 reload and the 0.75 arg as lui/mtc1 $f12, f22=0.75;
 * branch 2 divides and multiplies by D_L01_001DC0EC directly (retail's mov.s copy); a separate string variable per
 * branch; n = i + selected; b clamp before a clamp and (b + a) >> 1 (retail's slt/movz order and addu operands).
 * Still differs: (1) sq $s0 (frame 0xA0): every retail level function whose blezl/neg abs runs on an $s register saves
 * it with sq (scan of asm/levels: 3 distinct functions, 118 places, no exception), so the original abs macro's operand
 * was 128-bit; SN v1.36 gives sq only for a global-allocated TImode pseudo and every operand form tried adds por or
 * dsll32/dsra32 (u128 "+r", "=r"(TI) : "0"(int), "=r"(int) : "0"((TI)x), *(int *)&t subregs, union): not reachable
 * in plain C. (2) retail's dead lbu 0x151 (e[n].b17 through a fresh lui of D_L01_002446C0) right after the
 * func_00396968 call, with 0x66CCFF set after it: looks like a conditional on b17 whose arms became equal after
 * reload; identical arms / ternaries fold away earlier (434). (3) the lui of D_L01_002446C0 is rematerialized
 * after the offset if/else in retail (ours keeps the high part in $s1). (4) kind + 4 vs v308 + 4 in the PAL
 * offset arms; D_00143950 load placement; loop register choice follows from (2). */
/* localdecomp:start func_L01_004BED50 */
#include "vu0.h"
typedef struct { s32 type; u8 b4; u8 p5[11]; u8 b16; u8 b17; u8 b18; u8 b19; } E_004BED50;
typedef struct { u8 p0[4]; s32 timer; u8 p8[0x64]; s32 offset; u8 p70[0x10]; s32 selected; u8 p84[0xBC]; E_004BED50 e[76]; u8 p730[0x10]; s32 count; } Menu_004BED50;
typedef struct { u8 p0[0x38]; u16 f38; u8 p3A[0xB6]; } Info_004BED50;
extern f32 D_L01_001E0FD0;
extern f32 D_L01_001DC0E8;
extern f32 D_L01_001DC0EC;
extern f32 D_L01_001DC104;
__asm__(".extern D_L01_001DAD9C, 4");
__asm__(".extern D_L01_001DADA0, 4");
extern s32 D_L01_001DAD9C;
extern s32 D_L01_001DADA0;
extern s32 D_00143950[];
extern s32 D_001D4BC0, D_001D4BC4;
extern u8 D_001425C0[];
extern Info_004BED50 D_L01_002C5600[];
void func_L01_004BED50(void) {
    extern void func_003A9500(s32,s32,s32,s32);
    extern s32 func_0038DBD8(s32,s32,f32);
    extern void func_L01_00415A58(s32,s32,s32,s32,s32,s32,s32);
    extern s32 func_00396968(s32,s32);
    extern void func_00396E50(s32,s32,s32,s32,s32,u32 *);
    extern char *func_00381FF0(s32);
    extern s32 func_L01_004127C0_004BED50(char *, f32, s32);
    extern void func_0038E150(s32);
    extern void func_0038E7E8(unsigned long, char *, s32, s32, s32, unsigned long, f32, f32, f32, f32, f32, f32);
    Menu_004BED50 *m;
    s32 id, pulse, col, i, y, text, a, b, kind, w, x, yy, ty;
    u32 mid;
    u32 colors[4];
    char *s, *str;
    f32 fx, fy, sy;
    f64 d;
    func_003A9500(58,456,(s32)(D_L01_001E0FD0*299.0f+0.5f),
       (s32)(D_L01_001E0FD0*361.0f+0.5f)+(*(s32 *)D_00143950?4:0));
    { Menu_004BED50 *o=(Menu_004BED50 *)&D_L01_002446C0;
    if(o->offset<0) o->offset+=4;
    else if(o->offset>0) o->offset-=4; }
    m=(Menu_004BED50 *)&D_L01_002446C0;
    pulse=abs_asm(((m->timer*4)&63)-32);
    pulse+=64;
    col=func_0038DBD8(0x331465B7,0,0.8f);
    func_L01_00415A58(229,(s32)(D_L01_001E0FD0*304.0f+0.5f)+(*(s32 *)D_00143950?4:0),285,(s32)(D_L01_001E0FD0*360.0f+0.5f)+(*(s32 *)D_00143950?4:0),D_001D4BC0,D_001D4BC4,(pulse*0x10202)|0x80000000);
    func_L01_00415A58(231,(s32)(D_L01_001E0FD0*306.0f+0.5f)+(*(s32 *)D_00143950?4:0),283,(s32)(D_L01_001E0FD0*358.0f+0.5f)+(*(s32 *)D_00143950?4:0),D_001D4BC0,D_001D4BC4,col);
    y=m->offset-44;
    for(i=-5;i<7;i++,y+=56) {
        s32 n=i+((Menu_004BED50 *)&D_L01_002446C0)->selected;
        if(n>=0 && n<((Menu_004BED50 *)&D_L01_002446C0)->count) {
            u32 rgb;
            if(((Menu_004BED50 *)&D_L01_002446C0)->e[n].b18) id=0xED41;
            else if(((Menu_004BED50 *)&D_L01_002446C0)->e[n].b19) id=0x755D;
            else id=(D_L01_002C5600+D_001425C0[((Menu_004BED50 *)&D_L01_002446C0)->e[n].type])->f38;
            text=func_00396968(id,0);
            rgb=0x66CCFF;
            yy=y+2;
            d=256.0f-(f32)yy;
            if(d<0.0) d=0.0-d;
            a=128-(s32)(d*0.75);
            d=256.0f-(f32)(y+40);
            if(d<0.0) d=0.0-d;
            b=128-(s32)(d*0.75);
            if(b<0) b=0;
            if(a<0) a=0;
            a<<=24;
            b<<=24;
            kind=((Menu_004BED50 *)&D_L01_002446C0)->e[n].b4?1:5;
            mid=((b+a)>>1)&0xFF000000;
            colors[2]=a|rgb;
            colors[3]=b|rgb;
            colors[0]=a|rgb;
            colors[1]=b|rgb;
            func_00396E50(text,yy,kind+(*(s32 *)D_00143950?4:0)+(s32)(D_L01_001E0FD0*308.0f+0.5f),38,(s32)(D_L01_001E0FD0*38.0f+0.5f),colors);
            if(((Menu_004BED50 *)&D_L01_002446C0)->e[n].b17) {
                s=func_00381FF0(0x583);
                w=func_L01_004127C0_004BED50(s,0.75f,-1);
                func_0038E150(1);
                x=y+D_L01_001DAD9C-(w>>1);
                ty=(s32)((f32)(D_L01_001DADA0+0x134)*D_L01_001E0FD0+0.5f);
                fx=(f32)x/D_L01_001DC0E8;
                fy=(*(s32 *)D_00143950?(f32)(ty+4):(f32)ty)/D_L01_001DC0EC;
                func_0038E7E8((u32)(mid|0x66CCFF),s,-1,1,0,0x80808080,(f32)(s32)(fx*D_L01_001DC0E8),(f32)(s32)((fy-D_L01_001DC104*0.75f)*D_L01_001DC0EC),0.75f,0.80769235f,0.0f,0.0f);
            } else if(((Menu_004BED50 *)&D_L01_002446C0)->e[n].b4==1) {
                str=func_00381FF0(0x178);
                func_L01_004127C0_004BED50(str,0.75f,-1);
                func_0038E150(1);
                x=y+D_L01_001DAD9C-15;
                ty=(s32)((f32)(D_L01_001DADA0+0x134)*D_L01_001E0FD0+0.5f);
                fx=(f32)x/D_L01_001DC0E8;
                fy=(f32)(*(s32 *)D_00143950?ty+2:ty-2)/D_L01_001DC0EC;
                func_0038E7E8((u32)(mid|0x66CCFF),str,-1,1,0,0x80808080,(f32)(s32)(fx*D_L01_001DC0E8),(f32)(s32)((fy-D_L01_001DC104*0.75f)*D_L01_001DC0EC),0.75f,0.80769235f,0.0f,0.0f);
            }
        }
    }
}
/* localdecomp:end func_L01_004BED50 */
