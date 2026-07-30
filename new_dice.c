#include <lpc21xx.h>
#include "diceheader.h"
#define seg_d 0xff<<23
#define sw 14
#define sw2 15
#define seg_1 1<<16
#define seg_2 1<<17
#define seg_3 1<<18
#define seg_4 1<<19
/*int main(){
	IODIR1 |=seg_d|seg_1|seg_2|seg_3|seg_4;
	display_plr1(56);
	delay_ms(2000);
	display_plr2(90);
	delay_ms(2000);
	}
	*/
int main(){
	  int n=0;
	  int player1=0;
	  int player2=0;
	  int i;
	  char num;	
	  IODIR1 |=seg_d|seg_1|seg_2|seg_3|seg_4;
	  T0PR=15000-1;
	  T0TCR=0X01;
	  INIT();
	  STR("SMART DIGITAL DICE :");
	  CMD(0XC0);
	  STR("A two player digital");
	  CMD(0X94);
	  STR("dice gaming system ");
	   while(((IOPIN0>>16)&1)==1);
	   CMD(0X01);
	  while(n<6){
	  	CMD(0X80);
	  	STR("ROUND");
		DATA(n+49);
		STR(" PLAYER 1 TURN");
	  	while(((IOPIN0>>sw)&1)==1);
		
		num=T0TC%6;
		CGRAM_WRITE(8);
		CMD(0XC0);
		for(i=0;i<num+1;i++){
			DATA(0);
			if(i==2)
			CMD(0X94);
			}
		player1 +=num+1;
		display_plr1(player1);
		CMD(0x01);
		STR("ROUND");
		DATA(n+49);
		STR(" PLAYER 2 TURN");
		while(((IOPIN0>>sw2)&1)==1);
		num=T0TC%6;
		CGRAM_WRITE(8);
		CMD(0XC0);
		for(i=0;i<num+1;i++){
			DATA(0);
			if(i==2)
			CMD(0X94);
			}
		player2 +=num+1;
		display_plr2(player2);
		n++;
		CMD(0X01);
		}
		T0TCR=0x00;
		CMD(0x01);
		if(player1<player2){
		STR("PLAYER 2 WIN");
		while(1)
		display_plr1(player2);
		}
		else {
		if(player1>player2){
		STR("PLAYER 1 WIN");
		while(1)
		display_plr1(player1);
		}
		else{
		STR("DRAW");
		while(1)
		display_plr1(player1);
		}

		
}
} 
