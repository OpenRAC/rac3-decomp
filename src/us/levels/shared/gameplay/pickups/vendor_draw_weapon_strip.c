#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/weapon.h"

/*
 * NTSC-U version of `vendor_draw_weapon_strip`: the two text draws' second scale 0.80769235 ->
 * 0.75.
 */
/* localdecomp:start func_L01_004BB1B8 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ s32 type;
    /* 0x04 */ u8 unk_04;
    /* 0x05 */ u8 unk_05[11];
    /* 0x10 */ u8 b16;
    /* 0x11 */ u8 b17;
    /* 0x12 */ u8 b18;
    /* 0x13 */ u8 b19;
} VendorStripEntry;
typedef struct {
    /* 0x000 */ u8 unk_00[4];
    /* 0x004 */ s32 timer;
    /* 0x008 */ u8 unk_08[0x64];
    /* 0x06C */ s32 offset;
    /* 0x070 */ u8 unk_70[0x10];
    /* 0x080 */ s32 selected;
    /* 0x084 */ u8 unk_84[0xBC];
    /* 0x140 */ VendorStripEntry e[76];
    /* 0x730 */ u8 unk_730[0x10];
    /* 0x740 */ s32 count;
} VendorStripMenu;
extern VendorStripMenu D_L01_00244740_004BB1B8; /* the menu at `vendor_screen_us` under its own name, as the PAL file does */
extern f32 vendor_y_scale_us;
extern f32 gui_screen_width_l01_us;
extern f32 gui_screen_height_l01_us;
extern f32 D_L01_001DC144;
/* .extern size hints: gas sees 4-byte objects and keeps retail's $gp-relative lw under -G8. */
__asm__(".extern D_L01_001DAE1C_004BB1B8, 4");
__asm__(".extern D_L01_001DAE20_004BB1B8, 4");
extern s32 D_L01_001DAE1C_004BB1B8;
extern s32 D_L01_001DAE20_004BB1B8;
extern s32 display_is_50hz_us[];
extern s32 screen_width_us, screen_height_us;
extern u8 item_weapon_rows_us[];
extern struct WeaponRow weapon_table_l01_us[];
/* Retail saves $s0 with a 128-bit sq (frame 0xA0): SN cc1's register_precision attribute sets that save width
   (rac2 src/levels/shared/L01_00324550-narrowsave.c; `particle_spawn_flame` in L01_0046A938.c). */
void vendor_draw_weapon_strip_us(void) __attribute__((register_precision(s0, 128)));
/* Draws the weapons-mode item strip: a highlight box for the selected entry and a row of icons
   that scrolls sideways and fades toward the edges, with a label over special-row and rounds
   entries. */
void vendor_draw_weapon_strip_us(void) {
    extern void sound_volume_us(s32,s32,s32,s32);
    extern s32 colour_lerp_us(s32,s32,f32);
    extern void DrawFramebufferRect(s32,s32,s32,s32,s32,s32,s32);
    extern s32 hud_get_texture_us(s32,s32);
    extern void hud_draw_sprite_gradient_us(s32,s32,s32,s32,s32,u32 *);
    extern char *text_get_us(s32);
    extern s32 func_L01_00410190_004BB1B8(char *, f32, s32);
    extern void func_00389920(s32);
    /* argument order of the matched callers (L39_0066FC08.c, L39_006702A0.c, L39_005E31D8.c): load_register_parameters
       emits the moves in prototype order, which gives retail's move order in both arms. */
    extern void font_draw_string_us(f32, f32, unsigned long, char *, s32, f32, f32, s32, s32, unsigned long, f32, f32);
    VendorStripMenu *m;
    s32 id, pulse, col, i, y, text, a, b, kind, yy, sy, neg1;
    u32 mid;
    u32 colors[4];
    f64 d;
    sound_volume_us(58,456,(s32)(vendor_y_scale_us*299.0f+0.5f),
       (s32)(vendor_y_scale_us*361.0f+0.5f)+(*(s32 *)display_is_50hz_us?4:0));
    { VendorStripMenu *o=&D_L01_00244740_004BB1B8;
    if(o->offset<0) o->offset+=4;
    else if(o->offset>0) o->offset-=4; }
    m=&D_L01_00244740_004BB1B8;
    /* abs_asm (include/vu0.h): retail's blezl/neg. */
    pulse=abs_asm(((m->timer*4)&63)-32);
    pulse+=64;
    col=colour_lerp_us(0x331465B7,0,0.8f);
    DrawFramebufferRect(229,(s32)(vendor_y_scale_us*304.0f+0.5f)+(*(s32 *)display_is_50hz_us?4:0),285,(s32)(vendor_y_scale_us*360.0f+0.5f)+(*(s32 *)display_is_50hz_us?4:0),screen_width_us,screen_height_us,(pulse*0x10202)|0x80000000);
    DrawFramebufferRect(231,(s32)(vendor_y_scale_us*306.0f+0.5f)+(*(s32 *)display_is_50hz_us?4:0),283,(s32)(vendor_y_scale_us*358.0f+0.5f)+(*(s32 *)display_is_50hz_us?4:0),screen_width_us,screen_height_us,col);
    y=m->offset-44;
    for(i=-5;i<7;i++,y+=56) {
        s32 n=i+D_L01_00244740_004BB1B8.selected;
        /* FAKEMATCH: stand-in -1 for the clamps; loop opt hoists it, reload rematerialises it in the block (retail li $a0,-1, 20 in $v1). */
        neg1=-1;
        if(n>=0 && n<D_L01_00244740_004BB1B8.count) {
            u32 rgb;
            if(D_L01_00244740_004BB1B8.e[n].b18) id=0xED41;
            else if(D_L01_00244740_004BB1B8.e[n].b19) id=0x755D;
            else id=(weapon_table_l01_us+item_weapon_rows_us[D_L01_00244740_004BB1B8.e[n].type])->icon;
            text=hud_get_texture_us(id,0);
            /* Dead store (kind is set again below): the rac2 twin's kind (src/pal/game/002FACD0-cc.c), whose colour use
               rac3 dropped. flow1 deletes both stores; the branch survives to jump2, and delete_computation after sched2
               removes only the jump, so retail's lbu 0x151 stays. Precedents: func_L01_004E1638 (L01_004DF428.c),
               rac2 src/pal/game/00335118-g8.c. */
            if(D_L01_00244740_004BB1B8.e[n].b17) kind=2; else kind=item_weapon_rows_us[D_L01_00244740_004BB1B8.e[n].type];
            rgb=0x66CCFF;
            yy=y+2;
            d=256.0f-(f32)yy;
            if(d<0.0) d=0.0-d;
            a=128-(s32)(d*0.75);
            d=256.0f-(f32)(y+40);
            if(d<0.0) d=0.0-d;
            b=128-(s32)(d*0.75);
            /* sy = the twin's screen_y(308) without the PAL +4, computed before the clamps (sched1 LUID tie-breaks
               give retail's slt/movz order); the PAL +4 is added in the call: kind + (sy + (`display_is_50hz_us` ? 4 : 0)). */
            /* FAKEMATCH: clamps through neg1, a first, sy after them: retail's slt/movz registers. */
            if(!(neg1<a)) a=0;
            if(!(neg1<b)) b=0;
            /* FAKEMATCH: kind=5 set early (global kind lands in $t0, li $t0,5 + movn). */
            kind=5;
            /* FAKEMATCH: pin the sy factors to $f0/$f1/$f2 and add two empty asms on the 0.5 const: keeps retail's float regs and raises the 0.5 load above the b subu in sched2 (retail lui/mtc1 $f2 before mul.s). */
            sy=(s32)(({register f32 ff0 __asm__("$f0") = vendor_y_scale_us; ff0;})*({register f32 ff1 __asm__("$f1") = 308.0f; ff1;})+({register f32 ff2 __asm__("$f2") = 0.5f; __asm__("" : "+f"(ff2)); __asm__("" : "+f"(ff2)); ff2;}));
            a<<=24;
            b<<=24;
            /* FAKEMATCH: e[n] address pinned to $a2 (retail) through an empty asm (a plain pin is CSE'd to the madd pseudo).
               FAKEMATCH: b+a pinned to $a1 (retail's sum register), passed through an empty asm that also reads the b4 value:
               the lbu gets the sum chain as a dependent, so sched2 puts it after the two sll and before the sum addu, and the
               movn/lw order is retail's. */
            { register u8 *q6 __asm__("$6") = (u8 *)&D_L01_00244740_004BB1B8+n*20; __asm__("" : "+r"(q6)); { s32 t4 = ((VendorStripMenu *)q6)->e[0].unk_04; { register s32 s5 __asm__("$5") = b+a; __asm__("" : "+r"(s5) : "r"(t4)); mid=(s5>>1)&0xFF000000; } if(t4) kind=1; } }
            colors[0]=a|rgb;
            colors[1]=b|rgb;
            colors[2]=a|rgb;
            colors[3]=b|rgb;
            /* FAKEMATCH: pin the `display_is_50hz_us` load to $v1 (retail lw $v1 / beqz $v1). */
            hud_draw_sprite_gradient_us(text,yy,kind+(sy+(({register s32 v3 __asm__("$3") = *(s32 *)display_is_50hz_us; v3;})?4:0)),38,(s32)(vendor_y_scale_us*38.0f+0.5f),colors);
            /* per-arm locals as in the rac2 twin (char *text; int tx; per arm): block-local pseudos for local-alloc. */
            if(D_L01_00244740_004BB1B8.e[n].b17) {
                char *s;
                s32 w, x, ty;
                f32 fx, fy;
                s=text_get_us(0x583);
                w=func_L01_00410190_004BB1B8(s,0.75f,-1);
                func_00389920(1);
                x=y+D_L01_001DAE1C_004BB1B8-(w>>1);
                ty=(s32)((f32)(D_L01_001DAE20_004BB1B8+0x134)*vendor_y_scale_us+0.5f);
                fx=(f32)x/gui_screen_width_l01_us;
                fy=(*(s32 *)display_is_50hz_us?(f32)(ty+4):(f32)ty)/gui_screen_height_l01_us;
                font_draw_string_us((f32)(s32)(fx*gui_screen_width_l01_us),(f32)(s32)((fy-D_L01_001DC144*0.75f)*gui_screen_height_l01_us),(u32)(mid|0x66CCFF),s,-1,0.75f,0.75f,1,0,0x80808080,0.0f,0.0f);
            } else if(D_L01_00244740_004BB1B8.e[n].unk_04==1) {
                char *str;
                s32 x, ty;
                f32 fx, fy;
                str=text_get_us(0x178);
                func_L01_00410190_004BB1B8(str,0.75f,-1);
                func_00389920(1);
                x=y+D_L01_001DAE1C_004BB1B8-15;
                ty=(s32)((f32)(D_L01_001DAE20_004BB1B8+0x134)*vendor_y_scale_us+0.5f);
                fx=(f32)x/gui_screen_width_l01_us;
                fy=(f32)(*(s32 *)display_is_50hz_us?ty+2:ty-2)/gui_screen_height_l01_us;
                font_draw_string_us((f32)(s32)(fx*gui_screen_width_l01_us),(f32)(s32)((fy-D_L01_001DC144*0.75f)*gui_screen_height_l01_us),(u32)(mid|0x66CCFF),str,-1,0.75f,0.75f,1,0,0x80808080,0.0f,0.0f);
            }
        }
    }
}
/* localdecomp:end func_L01_004BB1B8 */
