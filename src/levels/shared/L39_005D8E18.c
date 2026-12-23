#include "common.h"

/* localdecomp:start func_L39_005D8E18 */
extern s32 D_001D7F18_sda;
__asm__(".extern D_001D7F18_sda, 4");
extern f32 D_001D7F20_sda;
__asm__(".extern D_001D7F20_sda, 4");
extern s32 D_001D7F24_sda;
__asm__(".extern D_001D7F24_sda, 4");
extern s32 *D_001D5A10_sda;
__asm__(".extern D_001D5A10_sda, 4");
extern s32 *D_L39_00241120;
__asm__(".extern D_L39_00241120, 16");
extern u8 *D_L39_00241640;
__asm__(".extern D_L39_00241640, 16");
extern f32 D_L39_0024C2A8;
extern f32 D_L39_0024C2AC;
extern f32 D_L39_0024C2B0;
extern f32 D_L39_0024C2B4;
extern char D_L39_0024C2B8[8];
extern char D_L39_0024C2C0[8];
extern char D_L39_00243638[];
extern char D_L39_00243640[];

typedef struct {
    u8 pad0[8];
    s32 f8;
    s32 fC;
} T_005D8E18;

typedef struct {
    u8 pad0[0x1F8];
    f32 f1F8[2];
    u8 pad200[0x10];
    T_005D8E18 *f210;
} S_005D8E18;
extern S_005D8E18 D_L39_00352940;

extern s32 func_L01_005169C8(s32, f32);
extern s32 func_L01_00516470(s32, f32, f32);
extern s32 func_L01_00517538(s32, f32, f32);
extern s32 func_L01_005170B8(s32, s32);
extern s32 func_L01_00516AA0(s32, s32, s32);
extern s32 func_L01_00517190(s32, s32);
extern u8 *func_L39_0061BF38(s32);
extern void func_L39_005D7C18(s32 *mode, f32 *a, f32 *b, f32 *c, s32 *n0, s32 *n1);
extern void func_L39_005D7D80(void);
extern s32 func_0038DBD8(s32, s32, f32);
extern s32 func_00120048(char *, char *, ...);

/* sets the two score strings and their size */
static __inline__ void setScore_005D8E18(char *fmt, f32 w, f32 h) {
    func_00120048(D_L39_0024C2C0, fmt, D_L39_00352940.f210->f8);
    func_00120048(D_L39_0024C2B8, fmt, D_L39_00352940.f210->fC);
    func_L01_00517538(0x70018, w, h);
    func_L01_00517538(0x70019, w, h);
}

/* Per-frame update of the match HUD: lays out the elements, switches groups by player count and
   game state, colors the node markers for the viewing player's team, and updates the bars and
   the two scores. Hides the screen when D_001D7F18 runs out. */
void func_L39_005D8E18(void) {
    s32 node_count;
    f32 marker_y;
    f32 marker_height;
    f32 marker_step;
    s32 team0_nodes;
    s32 team1_nodes;
    u8 *hero;
    s32 i;
    s32 color;
    s32 team;
    f32 fraction;
    f32 text_width;
    f32 y_offset;
    s32 player_count;

    if (D_001D7F18_sda != 0) {
        func_L01_005169C8(0x70002, D_001D7F20_sda);
        func_L01_005169C8(0x70003, D_001D7F20_sda);
        func_L01_005169C8(0x70014, 0.4f);
        func_L01_005169C8(0x70013, 0.4f);
        func_L01_00516470(0x70002, 0.92f, 0.25f);
        func_L01_00516470(0x70003, 0.92f, 0.25f);
        func_L01_00516470(0x70008, 0.934f, 0.315f);
        func_L01_00516470(0x70005, 0.95f, 0.256f);
        func_L01_00516470(0x70004, 0.923000038f, 0.256f);
        func_L01_00516470(0x70007, 0.95f, 0.256f);
        func_L01_00516470(0x70006, 0.92f, 0.256f);
        func_L01_00517538(0x70008, 0.044f, 0.044f);
        func_L01_00517538(0x70005, 0.016f, 0.184f);
        func_L01_00517538(0x70004, 0.016f, 0.184f);
        func_L01_00517538(0x70007, 0.022f, 0.184f);
        func_L01_00517538(0x70006, 0.022f, 0.184f);
        func_L01_00516470(0x70009, 0.935f, 0.36f);
        func_L01_00516470(0x7000A, 0.935f, 0.36f);
        func_L01_00516470(0x70013, 0.93f, 0.2f);
        func_L01_00516470(0x70014, 0.93f, 0.2f);
        func_L01_00516470(0x70015, 0.933f, 0.265f);
        func_L01_00516470(0x70016, 0.93f, 0.13f);
        func_L01_00516470(0x70017, 0.932f, 0.210000008f);
        func_L01_00517538(0x70013, 1.0f, 1.0f);
        func_L01_00517538(0x70014, 1.0f, 1.0f);
        func_L01_00517538(0x70015, 0.044f, 0.044f);
        func_L01_00517538(0x70016, 0.05f, 0.075f);
        func_L01_00517538(0x70017, 0.05f, 0.075f);

        if (D_L39_00241640 != 0) {
            if (*(s32 *)(D_L39_00241640 + 0x180) != 1) {
                func_L01_00516AA0(0x70001, 1, 1);
                func_L01_00516AA0(0x70012, 1, 0);
                func_L01_00517190(0x70015, 0xED33);
                player_count = *D_001D5A10_sda;
            } else {
                func_L01_00516AA0(0x70012, 1, 1);
                func_L01_00516AA0(0x70001, 1, 0);
                func_L01_00517190(0x70015, 0xED5B);
                player_count = *D_L39_00241120;
            }
            if (player_count >= 3) {
                func_L01_00516AA0(0x70001, 1, 0);
                func_L01_00516AA0(0x70012, 1, 0);
                func_L01_00516AA0(0x7001A, 1, 1);
            }
        }

        hero = func_L39_0061BF38(0);
        func_L39_005D7C18(&node_count, &marker_y, &marker_height, &marker_step, &team0_nodes, &team1_nodes);
        y_offset = 0.25f;
        for (i = 0; i < 7; i++) {
            if (i < node_count) {
                func_L01_00516AA0(i + 0x7000B, 1, 1);
                func_L01_00516470(i + 0x7000B, 0.887f, marker_y + y_offset);
                func_L01_00517538(i + 0x7000B, 0.02f, marker_height);
                if ((*(s32 *)(hero + 0x2548) == 0 && i < team0_nodes) || (*(s32 *)(hero + 0x2548) == 1 && node_count - i <= team0_nodes)) {
                    color = 0x40FF0000;
                } else if ((*(s32 *)(hero + 0x2548) == 1 && i < team1_nodes) || (*(s32 *)(hero + 0x2548) == 0 && node_count - i <= team1_nodes)) {
                    color = 0x400000FF;
                } else {
                    color = D_001D7F24_sda;
                }
                func_L01_005170B8(i + 0x7000B, color);
                marker_y += marker_step;
            } else {
                func_L01_00516AA0(i + 0x7000B, 1, 0);
            }
        }

        team = *(s32 *)(hero + 0x2548);
        color = 0x40FF0000;
        if (team != 0) {
            color = 0x400000FF;
        }
        fraction = D_L39_00352940.f1F8[team];
        if (fraction > 1.0f) {
            fraction = 1.0f;
        }
        if (fraction < 0.001f) {
            fraction = 0.001f;
        }
        func_L01_00517538(0x7000A, 0.048f, fraction * 0.086f);
        func_L01_005170B8(0x7000A, color);
        if (D_L39_00241640 != 0 && *(s8 *)(D_L39_00241640 + 0x196) != 0) {
            func_L01_00516AA0(0x7000A, 1, 1);
        } else {
            func_L01_00516AA0(0x7000A, 1, 0);
        }

        color = func_0038DBD8(0x40FF0000, 0x80F9C908, D_L39_0024C2B0);
        fraction = D_L39_0024C2A8;
        if (fraction > 1.0f) {
            fraction = 1.0f;
        }
        if (fraction < 0.001f) {
            fraction = 0.001f;
        }
        func_L01_005170B8(0x70004, color);
        func_L01_00517538(0x70004, 0.016f, fraction * 0.184f);

        color = func_0038DBD8(0x400000FF, 0x8003C5FD, D_L39_0024C2B4);
        fraction = D_L39_0024C2AC;
        if (fraction > 1.0f) {
            fraction = 1.0f;
        }
        if (fraction < 0.001f) {
            fraction = 0.001f;
        }
        func_L01_005170B8(0x70005, color);
        func_L01_00517538(0x70005, 0.016f, fraction * 0.184f);

        if (D_L39_00352940.f210->f8 >= 100 || D_L39_00352940.f210->fC >= 100) {
            text_width = 0.646f;
            setScore_005D8E18(D_L39_00243638, text_width, 0.68f);
        } else {
            text_width = 0.95f;
            setScore_005D8E18(D_L39_00243640, text_width, 1.0f);
        }
        func_L39_005D7D80();
        D_001D7F18_sda--;
    } else {
        func_L01_00516AA0(0x70000, 1, 0);
    }
}
/* localdecomp:end func_L39_005D8E18 */
