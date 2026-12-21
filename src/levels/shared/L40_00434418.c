#include "common.h"

/* localdecomp:start func_L40_00434418 */
typedef union { u8 b[8]; u16 h[4]; u32 w[2]; } B_00434418;
typedef struct { s32 a, valid; s16 item; u8 kind, pad; } E_00434418;
typedef struct {
    s32 pad0, stamp, last, player;
    u8 pad10[0x20]; s32 values[8]; u8 flags[8]; E_00434418 entries[8];
} P_00434418;
extern s32 D_001A5CD0[];
extern s32 D_001A6A80[];
extern u8 D_L40_00240410, D_L40_00240418, D_L40_00240420;
__asm__(".extern D_L40_00240410, 16");
__asm__(".extern D_L40_00240418, 16");
__asm__(".extern D_L40_00240420, 16");
extern u8 D_L40_002410C0, D_L40_002410C1;
__asm__(".extern D_L40_002410C0, 16");
__asm__(".extern D_L40_002410C1, 16");
extern u8 D_001D59B0_sda;
extern u32 D_L40_00247EC8;
__asm__(".extern D_L40_00247EC8, 16");
extern u8 D_L40_00247B48[];
extern void func_L39_00662B18(void *, void *, s32);
extern s32 func_L40_00449B20(s32);
extern s32 func_L40_0044A430(s32);
extern void *func_0011D534(void *, s32, s32);
extern void func_00196208(void);
extern void func_L01_00475AB0(void *, s32, s32);

static __inline__ u32 get_00434418(u8 *q, B_00434418 *bp) {
    s32 n,k,m,i;
    u8 *d;
    u32 a,w0,w1;
    if (*q == 0) return 0;
    n=*q; k=((u32)q-n)&7; m=n+1; d=bp->b;
    for(i=0;i<40;i+=5) { s32 o=((k+i)&7)*4; *d++=(&D_L40_002410C0)[m + o]; }
    w0=bp->w[0]; w1=bp->w[1];
    w0^=(u32)q;
    w1^=w0;
    bp->w[0]=w0;
    a=w1>>16;
    w1^=a;
    w1=~(a|w1);
    bp->w[1]=w1;
    return w1;
}

static __inline__ void hide_00434418(u8 *slot, B_00434418 *buf, u32 v, s32 size, s32 step) {
    u8 *q = slot;
    u32 z = v;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*slot == 0) {
        *slot = D_001D59B0_sda = D_L40_002410C0 + 1;
    } else {
        s32 t = *slot;
        *slot = D_L40_002410C1;
        D_L40_002410C1 = t;
    }
    key = ((u32 *)&D_L40_002410C0)[((u32)slot * D_L40_00247EC8) % 8];
    k = ((u32)q - *q) & 7;
    if (size == 1) {
        buf->b[4] = z;
        v = buf->w[1];
    } else {
        v = ~v;
    }
    buf->w[0] = (u32)q ^ key;
    buf->w[1] = ((v & 0xFFFF) | (v << 16)) ^ key;
    m = *q + 1;
    d = buf->b;
    for (i = 0; i < step * 8; i += step) {
        s32 o = ((k + i) & 7) * 4;

        (&D_L40_002410C0)[m + o] = *d++;
    }
}

/* check_event_handler: Handles a network event of the consistency check. Consistency check between consoles (the consoles ask each other for the value at a random place in the game data and compare the answers; it reads like a tamper check). Kind 0 is a request (reads the place code and kind, remembers it for the sender's slot and, when it is not this console's own request, resolves it); kind 1 is an answer (stores the value for its sender);
 * kind 2 is a mismatch report: it raises two scrambled counters (D_L40_00240410 and 00240418), asks for a player report and optionally shows a message.
 * The static helpers read and write the scrambled bytes.
 * @param m the check moby.
 * @param msg the event.
 */
void func_L40_00434418(u8 *moby, s32 *event) {
    u8 b[16];
    B_00434418 sb;
    s32 item, value;
    P_00434418 *rec=*(P_00434418 **)(moby+0x68);
    s32 state=event[0]&15;
    s32 index, result;
    if(state==1) goto one;
    if(state==0) goto zero;
    if(state==2) goto two;
    return;
zero:
        index=(u32)event[0]>>10;
        func_L39_00662B18(event,&item,4);
        index &= 7;
        func_L39_00662B18(event,b,1);
        rec->stamp=event[1]+((u32)event[0]>>13);
        if(index==D_001A5CD0[2]) goto end;
        if(!b[0]) result=func_L40_00449B20(item);
        else result=func_L40_0044A430(item);
        if(result) {
            func_0011D534(&rec->entries[index],0,12);
            rec->entries[index].a=0;
            rec->entries[index].valid=1;
            rec->entries[index].item=result;
            rec->entries[index].kind=b[0];
        }
        rec->player=index;
        rec->last=D_001A5CD0[0x128/4];
        goto end;
    one:
        func_L39_00662B18(event,&value,4);
        rec->values[((u32)event[0]>>10)&7]=value;
        rec->flags[((u32)event[0]>>10)&7]=1;
        goto end;
    two:
        hide_00434418(&D_L40_00240410,&sb,get_00434418(&D_L40_00240410,&sb)+1,4,5);
        hide_00434418(&D_L40_00240418,&sb,get_00434418(&D_L40_00240418,&sb)+1,4,5);
        hide_00434418(&D_L40_00240420,&sb,0,1,3);
        func_00196208();
        if(D_001A6A80[2]) func_L01_00475AB0(D_L40_00247B48,500,0);
        goto end;
end:;
}
/* localdecomp:end func_L40_00434418 */
