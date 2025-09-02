/*
 * access_system_interrupts.c
 *
 * Created: 25/08/2025 19:14:26
 * Author : Envy
 */ 

#define F_CPU 8000000UL
#include <avr/io.h>
#include <util/delay.h>
#include <avr/interrupt.h>

void setup(void);
void success(void);
void fail(void);

volatile int count = 0;
int ACCESS [3] = {3,2,1};
volatile int USER_IN[3] = {0,0,0};

// Interrupt service routine for INT0 TO INT2
ISR(INT0_vect){
	// update user input
	if(count< 3){
		USER_IN[count] = 1; //button press
		PORTC |=(1 << PC0); // light on
		count++;
	} 
}
	
ISR(INT1_vect){
	if(count < 3){
		USER_IN[count] = 2;
		PORTC |=(1 << PC1);
		count++	;
	}
}

ISR(INT2_vect){
	if(count < 3){
			USER_IN[count] = 3;
			PORTC |=(1 << PC2);
			count++;
	}
}



int main(void)
{
    /* Replace with your application code */
	setup();
    while (1) 
    {
		while (!(count >= 3)); //wait for user input
		for(int i =0; i<3; i++){
			if(USER_IN[i] != ACCESS[i]) {
				fail();
			}
		}
		success();
		count = 0;
		for(int i =0; i<3; i++){
			USER_IN[i] = 0;
		}
		PORTC = 0x00;
}

void setup(void){
	// button setup
	DDRB = 0x00;
	PORTB |= 0x07;   // enable pull-ups on PB0–PB2
	
	// bi-color LED on PD0, PD1 outputs
	DDRD |= (1<<PD0)|(1<<PD1);
	// led for button press
	DDRC = 0xFF;
	PORTC = 0x00;
	// Interrupt setup
	GICR = 1<<INT0 |1<<INT1 | 1<<INT2; // enabling interrupt
	MCUCR = 1<<ISC00 | 1 <<ISC01 | 1<<ISC10 |1<<ISC11; // int0, int1 trigger setup(rising edge)
	MCUCSR = 1<<ISC2; // int2 trigger setup(rising edge)
	sei(); //enabling global interrupt
}
void success(void){
	for(int i=0;i<4;i++){
		PORTD |=(1 << PD0);
		PORTD &= ~(1 << PD1);
		_delay_ms(500);
		PORTD &= ~(1 << PD0);
		_delay_ms(500);	
	}
}
void fail(void){
	for(int i=0;i<4;i++){
		PORTD |=(1 << PD1);
		PORTD &= ~(1 << PD0);
		_delay_ms(500);
		PORTD &= ~(1 << PD1);
		_delay_ms(500);
	}
}
}

