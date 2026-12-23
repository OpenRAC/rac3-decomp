#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/pickups/vendor_draw_weapon_strip.h"
/* localdecomp:start func_L01_004BED50 */
#include "vu0.h"
typedef struct { s32 type; u8 b4; u8 p5[11]; u8 b16; u8 b17; u8 b18; u8 b19; } VendorStripEntry;
typedef struct { u8 p0[4]; s32 timer; u8 p8[0x64]; s32 offset; u8 p70[0x10]; s32 selected; u8 p84[0xBC]; VendorStripEntry e[76]; u8 p730[0x10]; s32 count; } VendorStripMenu;
typedef struct { u8 p0[0x38]; u16 f38; u8 p3A[0xB6]; } VendorStripWeaponRow;
extern VendorStripMenu vendor_screen; /* the menu at `vendor_screen` under its own name: the file declares it as S_00244740[] */
extern f32 vendor_y_scale;
extern f32 gui_screen_width_l01;
extern f32 gui_screen_height_l01;
extern f32 D_L01_001DC104;
/* .extern size hints: gas sees 4-byte objects and keeps retail's $gp-relative lw under -G8. */
__asm__(".extern D_L01_001DAD9C, 4");
__asm__(".extern D_L01_001DADA0, 4");
extern s32 vendor_strip_label_offset_x;
extern s32 vendor_strip_label_offset_y;
extern s32 display_is_50hz[];
extern s32 screen_width, screen_height;
extern u8 item_weapon_rows[];
extern VendorStripWeaponRow weapon_table_l01[];
/* Retail saves $s0 with a 128-bit sq (frame 0xA0): SN cc1's register_precision attribute sets that save width
   (rac2 src/levels/shared/L01_00324550-narrowsave.c; `particle_spawn_flame` in L01_0046A938.c). */
void vendor_draw_weapon_strip(void) __attribute__((register_precision(s0, 128)));
/* Draws the weapons-mode item strip: a highlight box for the selected entry and a row of icons
   that scrolls sideways and fades toward the edges, with a label over special-row and rounds
   entries. */
void vendor_draw_weapon_strip(void) {
    extern void packet_set_scissor(s32,s32,s32,s32);
    extern s32 colour_lerp(s32,s32,f32);
    extern void DrawFramebufferRect(s32,s32,s32,s32,s32,s32,s32);
    extern s32 hud_get_texture(s32,s32);
    extern void hud_draw_sprite_gradient(s32,s32,s32,s32,s32,u32 *);
    extern char *text_get(s32);
    extern s32 func_L01_004127C0_004BED50(char *, f32, s32);
    extern void font_select(s32);
    /* argument order of the matched callers (L39_0066FC08.c, L39_006702A0.c, L39_005E31D8.c): load_register_parameters
       emits the moves in prototype order, which gives retail's move order in both arms. */
    extern void font_draw_string(f32, f32, unsigned long, char *, s32, f32, f32, s32, s32, unsigned long, f32, f32);
    VendorStripMenu *menu;
    s32 icon_id, glow, glow_color, i, row_x, icon, alpha_left, alpha_right, y_nudge, icon_x, icon_y, neg1;
    u32 mid;
    u32 colors[4];
    f64 d;
    packet_set_scissor(58,456,(s32)(vendor_y_scale*299.0f+0.5f),
       (s32)(vendor_y_scale*361.0f+0.5f)+(*(s32 *)display_is_50hz?4:0));
    { VendorStripMenu *o=&vendor_screen;
    if(o->offset<0) o->offset+=4;
    else if(o->offset>0) o->offset-=4; }
    menu=&vendor_screen;
    /* abs_asm (include/vu0.h): retail's blezl/neg. */
    glow=abs_asm(((menu->timer*4)&63)-32);
    glow+=64;
    glow_color=colour_lerp(0x331465B7,0,0.8f);
    DrawFramebufferRect(229,(s32)(vendor_y_scale*304.0f+0.5f)+(*(s32 *)display_is_50hz?4:0),285,(s32)(vendor_y_scale*360.0f+0.5f)+(*(s32 *)display_is_50hz?4:0),screen_width,screen_height,(glow*0x10202)|0x80000000);
    DrawFramebufferRect(231,(s32)(vendor_y_scale*306.0f+0.5f)+(*(s32 *)display_is_50hz?4:0),283,(s32)(vendor_y_scale*358.0f+0.5f)+(*(s32 *)display_is_50hz?4:0),screen_width,screen_height,glow_color);
    row_x=menu->offset-44;
    for(i=-5;i<7;i++,row_x+=56) {
        s32 n=i+vendor_screen.selected;
        /* FAKEMATCH: stand-in -1 for the clamps; loop opt hoists it, reload rematerialises it in the block (retail li $a0,-1, 20 in $v1). */
        neg1=-1;
        if(n>=0 && n<vendor_screen.count) {
            u32 rgb;
            if(vendor_screen.e[n].b18) icon_id=0xED41;
            else if(vendor_screen.e[n].b19) icon_id=0x755D;
            else icon_id=(weapon_table_l01+item_weapon_rows[vendor_screen.e[n].type])->f38;
            icon=hud_get_texture(icon_id,0);
            /* Dead store (kind is set again below): the rac2 twin's kind (src/pal/game/002FACD0-cc.c), whose colour use
               rac3 dropped. flow1 deletes both stores; the branch survives to jump2, and delete_computation after sched2
               removes only the jump, so retail's lbu 0x151 stays. Precedents: `hero_help_track` (L01_004DF428.c),
               rac2 src/pal/game/00335118-g8.c. */
            if(vendor_screen.e[n].b17) y_nudge=2; else y_nudge=item_weapon_rows[vendor_screen.e[n].type];
            rgb=0x66CCFF;
            icon_x=row_x+2;
            d=256.0f-(f32)icon_x;
            if(d<0.0) d=0.0-d;
            alpha_left=128-(s32)(d*0.75);
            d=256.0f-(f32)(row_x+40);
            if(d<0.0) d=0.0-d;
            alpha_right=128-(s32)(d*0.75);
            /* sy = the twin's screen_y(308) without the PAL +4, computed before the clamps (sched1 LUID tie-breaks
               give retail's slt/movz order); the PAL +4 is added in the call: kind + (sy + (`display_is_50hz` ? 4 : 0)). */
            /* FAKEMATCH: clamps through neg1, a first, sy after them: retail's slt/movz registers. */
            if(!(neg1<alpha_left)) alpha_left=0;
            if(!(neg1<alpha_right)) alpha_right=0;
            /* FAKEMATCH: kind=5 set early (global kind lands in $t0, li $t0,5 + movn). */
            y_nudge=5;
            /* FAKEMATCH: pin the sy factors to $f0/$f1/$f2 and add two empty asms on the 0.5 const: keeps retail's float regs and raises the 0.5 load above the b subu in sched2 (retail lui/mtc1 $f2 before mul.s). */
            icon_y=(s32)(({register f32 ff0 __asm__("$f0") = vendor_y_scale; ff0;})*({register f32 ff1 __asm__("$f1") = 308.0f; ff1;})+({register f32 ff2 __asm__("$f2") = 0.5f; __asm__("" : "+f"(ff2)); __asm__("" : "+f"(ff2)); ff2;}));
            alpha_left<<=24;
            alpha_right<<=24;
            /* FAKEMATCH: e[n] address pinned to $a2 (retail) through an empty asm (a plain pin is CSE'd to the madd pseudo).
               FAKEMATCH: b+a pinned to $a1 (retail's sum register), passed through an empty asm that also reads the b4 value:
               the lbu gets the sum chain as a dependent, so sched2 puts it after the two sll and before the sum addu, and the
               movn/lw order is retail's. */
            { register u8 *q6 __asm__("$6") = (u8 *)&vendor_screen+n*20; __asm__("" : "+r"(q6)); { s32 t4 = ((VendorStripMenu *)q6)->e[0].b4; { register s32 s5 __asm__("$5") = alpha_right+alpha_left; __asm__("" : "+r"(s5) : "r"(t4)); mid=(s5>>1)&0xFF000000; } if(t4) y_nudge=1; } }
            colors[0]=alpha_left|rgb;
            colors[1]=alpha_right|rgb;
            colors[2]=alpha_left|rgb;
            colors[3]=alpha_right|rgb;
            /* FAKEMATCH: pin the `display_is_50hz` load to $v1 (retail lw $v1 / beqz $v1). */
            hud_draw_sprite_gradient(icon,icon_x,y_nudge+(icon_y+(({register s32 v3 __asm__("$3") = *(s32 *)display_is_50hz; v3;})?4:0)),38,(s32)(vendor_y_scale*38.0f+0.5f),colors);
            /* per-arm locals as in the rac2 twin (char *text; int tx; per arm): block-local pseudos for local-alloc. */
            if(vendor_screen.e[n].b17) {
                char *s;
                s32 w, x, ty;
                f32 fx, fy;
                s=text_get(0x583);
                w=func_L01_004127C0_004BED50(s,0.75f,-1);
                font_select(1);
                x=row_x+vendor_strip_label_offset_x-(w>>1);
                ty=(s32)((f32)(vendor_strip_label_offset_y+0x134)*vendor_y_scale+0.5f);
                fx=(f32)x/gui_screen_width_l01;
                fy=(*(s32 *)display_is_50hz?(f32)(ty+4):(f32)ty)/gui_screen_height_l01;
                font_draw_string((f32)(s32)(fx*gui_screen_width_l01),(f32)(s32)((fy-D_L01_001DC104*0.75f)*gui_screen_height_l01),(u32)(mid|0x66CCFF),s,-1,0.75f,0.80769235f,1,0,0x80808080,0.0f,0.0f);
            } else if(vendor_screen.e[n].b4==1) {
                char *str;
                s32 x, ty;
                f32 fx, fy;
                str=text_get(0x178);
                func_L01_004127C0_004BED50(str,0.75f,-1);
                font_select(1);
                x=row_x+vendor_strip_label_offset_x-15;
                ty=(s32)((f32)(vendor_strip_label_offset_y+0x134)*vendor_y_scale+0.5f);
                fx=(f32)x/gui_screen_width_l01;
                fy=(f32)(*(s32 *)display_is_50hz?ty+2:ty-2)/gui_screen_height_l01;
                font_draw_string((f32)(s32)(fx*gui_screen_width_l01),(f32)(s32)((fy-D_L01_001DC104*0.75f)*gui_screen_height_l01),(u32)(mid|0x66CCFF),str,-1,0.75f,0.80769235f,1,0,0x80808080,0.0f,0.0f);
            }
        }
    }
}
/* localdecomp:end func_L01_004BED50 */
