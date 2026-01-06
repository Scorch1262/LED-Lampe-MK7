#define FCY 32000000UL
#include <assert.h>
#include <stdbool.h>
#include "mcc_generated_files/system.h"
#include "mcc_generated_files/mcc.h"
#include <stdio.h>
#include <stdlib.h>
#include <libpic30.h>
#include <xc.h>
#include <string.h>

#if defined(__dsPIC33E__)
	#include <p33exxxx.h>
#elif defined(__dsPIC33F__)
	#include <p33fxxxx.h>
#elif defined(__dsPIC30F__)
	#include <p30fxxxx.h>
#elif defined(__PIC24E__)
	#include <p24exxxx.h>
#elif defined(__PIC24H__)
	#include <p24hxxxx.h>
#elif defined(__PIC24F__) || defined(__PIC24FK__)
	#include <p24fxxxx.h>
#endif

void rainbowFade(void);
void rainbowFade(void);

/*
                         Main application
 */
int main(void){                                                         // "main"
    SYSTEM_Initialize();                                                // ruft "SYSTEM_Initialize" auf
    
    while (1){                                                          // Endloschleif
        rainbowFade();
    }                                                                   //
}                                                                       //

void setRGB(unsigned char r, unsigned char g, unsigned char b){
    unsigned char i;
    
    for(i = 0; i < 255; i++){
        if(i < r){
            Rot_SetHigh();
        } else {
            Rot_SetLow();
        }
        if(i < g){
            Gruen_SetHigh();
        } else {
            Gruen_SetLow();
        }
        if(i < b){
            Blau_SetHigh();
        } else {
            Blau_SetLow();
        }
        __delay_us(30);
    }
}

void rainbowFade(void){
    unsigned char r,g,b;
    
    // Rot > Gelb (Rot +Grün))
    for(g = 0; g < 255; g++){
        setRGB(255,g,0);
    }
    
    // Gelb > Grün
    for(r = 255; r > 0; r--){
        setRGB(r,255,0);
    }
    
    // Grün > Cyan (Grün + Blau)
    for(b = 0; b < 255;b++){
        setRGB(0,255,b);
    }
    
     // Cyan > Blau
    for(g = 255; g > 0; g--){
        setRGB(0,g,255);
    }
    
    // Blau > Magenta (Blau + Rot))
    for(r = 0; r < 255;r++){
        setRGB(r,0,255);
    }
    
      // Magenta > Rot
    for(b = 255; b > 0; b--){
        setRGB(255,0,b);
    }
}
 