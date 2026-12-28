#include "common.h"
#include "version.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/globals_gameplay.h"
/* localdecomp:start func_L01_004BE2F8 */
typedef struct I {
    /* 0x000 */ int unk_00;
    /* 0x004 */ int unk_04;
    /* 0x008 */ int mode;
    /* 0x00C */ char pc[8];
    /* 0x014 */ int ready;
    /* 0x018 */ char unk_18[144];
    /* 0x0A8 */ int mode2;
    /* 0x0AC */ char pac[8];
    /* 0x0B4 */ int ready2;
    /* 0x0B8 */ char pb8[164];
    /* 0x15C */ int count;
    /* 0x160 */ int unk_160;
    /* 0x164 */ int timer;
    /* 0x168 */ int kind;
} I;
extern struct VendorScreen vendor_screen_us;
extern I memory_card_state;
extern int D_001426A8[];
extern void vendor_discount_messages_us(void);
extern int popup_close(void);
extern int vendor_popup_show_us(int);
extern int vendor_flags_refresh(void);
extern void vendor_weapon_list(int);

/* Steps a vendor dialogue state machine (probably the vendor's line sequencer): waits for the
 * speech timer, picks the message id by state and result, plays it, and ends in state 6; calls
 * vendor_weapon_list when needed. */
void vendor_lines_update_us(void) {
 int next;int message; int result;
 if(!vendor_screen_us.slots[77].item_weapon_row_index){vendor_discount_messages_us();return;}
 switch(vendor_screen_us.state) {
 case 0:case 1:
  if(vendor_screen_us.skip){vendor_screen_us.state=6;break;}
  if(memory_card_state.count<3 && memory_card_state.timer<0 && ASIA_OR(memory_card_state.mode==2, memory_card_state.mode==2 && memory_card_state.ready) && popup_close()) {
   if(memory_card_state.timer<0){memory_card_state.kind=0;memory_card_state.timer=24;}
   vendor_popup_show_us(0x17f4);next=vendor_screen_us.state==1 ? 3 : 2;vendor_screen_us.state=next;
  }else {
   if(vendor_screen_us.state==1)vendor_popup_show_us(0x17fc);
   vendor_screen_us.state=6;
  }break;
 case 2:case 3:
  if(memory_card_state.count<3 && memory_card_state.timer<0 && popup_close()) {
   if(vendor_flags_refresh())vendor_weapon_list(0);
   if(vendor_screen_us.state==3){
    if(!(D_001426A8[0]&128))vendor_popup_show_us(0x17fc);
    else if(!vendor_screen_us.result)vendor_popup_show_us(0x1800);
   }
   result=vendor_screen_us.result;
   if(result==1)vendor_popup_show_us(0x17ff);
   else if(result>=2)vendor_popup_show_us(0x17fe);
   vendor_screen_us.state=6;
  }break;
 case 4:
  if(memory_card_state.count<3 && memory_card_state.timer<0) {
   if(ASIA_OR(memory_card_state.mode2==2, memory_card_state.mode2==2 && memory_card_state.ready2)){memory_card_state.timer=24;memory_card_state.kind=1;vendor_popup_show_us(0x1b90);vendor_screen_us.state=5;}
   else vendor_screen_us.state=1;
  }break;
 case 6:break;
 case 5: {
  if(memory_card_state.count<3 && memory_card_state.timer<0 && popup_close()) {
   if(vendor_flags_refresh())vendor_weapon_list(0);
   if(!(D_001426A8[0]&128))vendor_screen_us.state=1;
   else {
    struct VendorScreen *s=&vendor_screen_us;
    if(s->result==0)message=0x1800;
    else if(s->result==1)message=0x17ff;
    else if(s->result>=2)message=0x17fe;
    else break;
    vendor_popup_show_us(message);
    s->state=6;
   }
  }break;
 }
 }
}
/* localdecomp:end func_L01_004BE2F8 */
