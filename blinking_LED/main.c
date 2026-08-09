/*
 * main.c
 *
 * Created: 8/9/2026 8:26:41 PM
 *  Author: worbb
 */ 

#include <xc.h>
#include <avr/io.h>
#include <avr/interrupt.h>

volatile uint8_t event_flag = 0;


// Interrupt management
void tim0cb(){ // Timer 0 done callback function
	static uint16_t timer_calls = 0;
	if (timer_calls >= 8000){
		PORTB ^= 0x20; //Toggle PORTB5
		timer_calls = 0;
	}
	else{
		timer_calls++;
	}
	event_flag = 0;
	return;
}

ISR(TIMER0_COMPA_vect){
	event_flag = 1;
}

int main(void)
{
	
	//Set up led pin data direction
	DDRB = 0x20; //Set PORTB5 pin as output direction (L yellow LED is connected to this Pin)
	
	//Timer 0 control setting
	TCCR0A = (1 << 1); // Set mode of operation as CTC
	TCCR0B = (1 << 1); //Set prescaler to 8;
	TIMSK0 = (1 << 1); //Enable OC0A Interrupt
	OCR0A = 0xF9; // 249;
	
	sei(); //Enable interrupts
	
    while(1)
    {
		if (event_flag == 1){
			tim0cb();
		}
    }
}
