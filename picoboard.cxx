//----------------------------------------------------------------
//
// Raspberry Pico
// Target : Arduino
//
// CFPT Électronique
//
//----------------------------------------------------------------

#include "picoboard.h"

//----------------------------------------------------------------
// I/O

// leds

constexpr uint GPIO_PICOBOARD_LEDS[] {
	GPIO_PICOBOARD_LED_0, GPIO_PICOBOARD_LED_1, GPIO_PICOBOARD_LED_2, GPIO_PICOBOARD_LED_3
};

// buttons

constexpr uint GPIO_PICOBOARD_BUTTONS[] {
	GPIO_PICOBOARD_BUTTON_0, GPIO_PICOBOARD_BUTTON_1
};

//----------------------------------------------------------------

int picoboard_init() {
	// leds

	for ( uint gpio : GPIO_PICOBOARD_LEDS ) {
		pinMode( gpio, OUTPUT );
		digitalWrite( gpio, LOW );
	}

	// buttons

	for ( uint gpio : GPIO_PICOBOARD_BUTTONS ) {
		pinMode( gpio, INPUT_PULLDOWN );
	}

	return PICO_OK;
}


//----------------------------------------------------------------

uint8_t pico_get_led_count() {
	return sizeof( GPIO_PICOBOARD_LEDS ) / sizeof( GPIO_PICOBOARD_LEDS[0] );
}

//----------------------------------------------------------------

uint8_t pico_get_leds() {
	uint8_t obits = 0; // output
	uint8_t obit = 0;

	for ( uint gpio : GPIO_PICOBOARD_LEDS ) {
		obits |= (uint8_t)digitalRead( gpio ) << obit;
		++ obit;
	}

	return obits;
}

//----------------------------------------------------------------

bool pico_get_led( int num ) {
	if ( num >= pico_get_led_count() ) return false;

	return !!(pico_get_leds() & (1 << num));
}

//----------------------------------------------------------------

void pico_put_leds( uint8_t bits ) {
	uint8_t ibit = 0;

	for ( uint gpio : GPIO_PICOBOARD_LEDS ) {
		digitalWrite( gpio, !!(bits & (1 << ibit)) );
		++ ibit;
	}
}

//----------------------------------------------------------------

void pico_put_led( uint num, bool on ) {
	if ( num >= pico_get_led_count() ) return;

	const uint32_t mask = 1 << num;
	pico_put_leds( (pico_get_leds() & ~mask) | (on << num) );
}

//----------------------------------------------------------------

void pico_set_led( uint num ) {
	if ( num >= pico_get_led_count() ) return;

	const uint32_t mask = 1 << num;
	pico_put_leds( pico_get_leds() | mask );
}

//----------------------------------------------------------------

void pico_clr_led( uint num ) {
	if ( num >= pico_get_led_count() ) return;

	const uint32_t mask = 1 << num;
	pico_put_leds( pico_get_leds() & ~mask );
}

//----------------------------------------------------------------

void pico_xor_led( uint num ) {
	if ( num >= pico_get_led_count() ) return;

	const uint32_t mask = 1 << num;
	pico_put_leds( pico_get_leds() ^ mask );
}

//----------------------------------------------------------------

uint8_t pico_get_button_count() {
	return sizeof( GPIO_PICOBOARD_BUTTONS ) / sizeof( GPIO_PICOBOARD_BUTTONS[0] );
}

//----------------------------------------------------------------

uint8_t pico_get_buttons() {
	uint8_t obits = 0; // output
	uint8_t obit = 0;

	for ( uint gpio : GPIO_PICOBOARD_BUTTONS ) {
		obits |= (uint8_t)digitalRead( gpio ) << obit;
		++ obit;
	}

	return obits;
}

//----------------------------------------------------------------

uint8_t pico_get_buttons_value( uint8_t mask ) {
	uint8_t obits = 0; // output
	uint ibit = 0;
	uint obit = 0;

	for ( uint gpio : GPIO_PICOBOARD_BUTTONS ) {
		if ( !!(mask & (1 << ibit)) ) {
			obits |= (uint8_t)digitalRead( gpio ) << obit;
			++ obit;
		}
		++ ibit;
	}

	return obits;
}

//----------------------------------------------------------------

bool pico_get_button( uint num ) {
	if ( num >= pico_get_button_count() ) return false;

	const uint32_t mask = 1 << num;
	return !!(pico_get_buttons() & mask);
}

//----------------------------------------------------------------
