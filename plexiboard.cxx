//----------------------------------------------------------------
//
// Raspberry Pico
// Target : Arduino
//
// CFPT Électronique
//
//----------------------------------------------------------------

#include "plexiboard.h"

//----------------------------------------------------------------
// I/O

// leds

constexpr uint GPIO_PLEXIBOARD_LEDS[] {
	GPIO_PLEXIBOARD_LED_0, GPIO_PLEXIBOARD_LED_1, GPIO_PLEXIBOARD_LED_2, GPIO_PLEXIBOARD_LED_3,
	GPIO_PLEXIBOARD_LED_4, GPIO_PLEXIBOARD_LED_5, GPIO_PLEXIBOARD_LED_6, GPIO_PLEXIBOARD_LED_7
};

// buttons

constexpr uint GPIO_PLEXIBOARD_BUTTONS[] {
	GPIO_PLEXIBOARD_BUTTON_0, GPIO_PLEXIBOARD_BUTTON_1, GPIO_PLEXIBOARD_BUTTON_2, GPIO_PLEXIBOARD_BUTTON_3,
	GPIO_PLEXIBOARD_BUTTON_4, GPIO_PLEXIBOARD_BUTTON_5, GPIO_PLEXIBOARD_BUTTON_6, GPIO_PLEXIBOARD_BUTTON_7
};

// switches

constexpr uint GPIO_PLEXIBOARD_SWITCHES[] {
	GPIO_PLEXIBOARD_SWITCH_0, GPIO_PLEXIBOARD_SWITCH_1, GPIO_PLEXIBOARD_SWITCH_2, GPIO_PLEXIBOARD_SWITCH_3,
	GPIO_PLEXIBOARD_SWITCH_4, GPIO_PLEXIBOARD_SWITCH_5, GPIO_PLEXIBOARD_SWITCH_6, GPIO_PLEXIBOARD_SWITCH_7
};

//----------------------------------------------------------------

int plexiboard_init() {
	// leds

	for ( uint gpio : GPIO_PLEXIBOARD_LEDS ) {
		pinMode( gpio, OUTPUT );
		digitalWrite( gpio, LOW );
	}

	// buttons

	for ( uint gpio : GPIO_PLEXIBOARD_BUTTONS ) {
		pinMode( gpio, INPUT_PULLDOWN );
	}

	// switches

	for ( uint gpio : GPIO_PLEXIBOARD_SWITCHES ) {
		pinMode( gpio, INPUT );
	}

	return PICO_OK;
}

//----------------------------------------------------------------

uint bob_get_led_count() {
	return sizeof( GPIO_PLEXIBOARD_LEDS ) / sizeof( GPIO_PLEXIBOARD_LEDS[0] );
}

//----------------------------------------------------------------

uint32_t bob_get_leds() {
	uint32_t obits = 0; // output
	uint obit = 0;

	for ( uint gpio : GPIO_PLEXIBOARD_LEDS ) {
		obits |= (uint32_t)digitalRead( gpio ) << obit;
		++ obit;
	}

	return obits;
}

//----------------------------------------------------------------

bool bob_get_led( uint num ) {
	if ( num >= bob_get_led_count() ) return false;

	return !!(bob_get_leds() & (1 << num));
}

//----------------------------------------------------------------

void bob_put_leds( uint32_t bits ) {
	uint ibit = 0;

	for ( uint gpio : GPIO_PLEXIBOARD_LEDS ) {
		digitalWrite( gpio, !!(bits & (1 << ibit)) );
		++ ibit;
	}
}

//----------------------------------------------------------------

void bob_put_led( uint num, bool on ) {
	if ( num >= bob_get_led_count() ) return;

	const uint32_t mask = 1 << num;
	bob_put_leds( (bob_get_leds() & ~mask) | (on << num) );
}

//----------------------------------------------------------------

void bob_set_led( uint num ) {
	if ( num >= bob_get_led_count() ) return;

	const uint32_t mask = 1 << num;
	bob_put_leds( bob_get_leds() | mask );
}

//----------------------------------------------------------------

void bob_clr_led( uint num ) {
	if ( num >= bob_get_led_count() ) return;

	const uint32_t mask = 1 << num;
	bob_put_leds( bob_get_leds() & ~mask );
}

//----------------------------------------------------------------

void bob_xor_led( uint num ) {
	if ( num >= bob_get_led_count() ) return;

	const uint32_t mask = 1 << num;
	bob_put_leds( bob_get_leds() ^ mask );
}

//----------------------------------------------------------------

uint bob_get_button_count() {
	return sizeof( GPIO_PLEXIBOARD_BUTTONS ) / sizeof( GPIO_PLEXIBOARD_BUTTONS[0] );
}

//----------------------------------------------------------------

uint32_t bob_get_buttons() {
	uint32_t obits = 0; // output
	uint obit = 0;

	for ( uint gpio : GPIO_PLEXIBOARD_BUTTONS ) {
		obits |= (uint32_t)digitalRead( gpio ) << obit;
		++ obit;
	}

	return obits;
}

//----------------------------------------------------------------

uint32_t bob_get_buttons_value( uint32_t mask ) {
	uint32_t obits = 0; // output
	uint ibit = 0;
	uint obit = 0;

	for ( uint gpio : GPIO_PLEXIBOARD_BUTTONS ) {
		if ( !!(mask & (1 << ibit)) ) {
			obits |= (uint32_t)digitalRead( gpio ) << obit;
			++ obit;
		}
		++ ibit;
	}

	return obits;
}

//----------------------------------------------------------------

bool bob_get_button( uint num ) {
	if ( num >= bob_get_button_count() ) return false;

	const uint32_t mask = 1 << num;
	return !!(bob_get_buttons() & mask);
}

//----------------------------------------------------------------

uint bob_get_switch_count() {
	return sizeof( GPIO_PLEXIBOARD_SWITCHES ) / sizeof( GPIO_PLEXIBOARD_SWITCHES[0] );
}

//----------------------------------------------------------------

uint32_t bob_get_switches() {
	uint32_t obits = 0; // output
	uint obit = 0;

	for ( uint gpio : GPIO_PLEXIBOARD_SWITCHES ) {
		obits |= (uint32_t)digitalRead( gpio ) << obit;
		++ obit;
	}

	return obits;
}

//----------------------------------------------------------------

uint32_t bob_get_switches_value( uint32_t mask ) {
	uint32_t obits = 0; // output
	uint ibit = 0;
	uint obit = 0;

	for ( uint gpio : GPIO_PLEXIBOARD_SWITCHES ) {
		if ( !!(mask & (1 << ibit)) ) {
			obits |= (uint32_t)digitalRead( gpio ) << obit;
			++ obit;
		}
		++ ibit;
	}

	return obits;
}

//----------------------------------------------------------------

bool bob_get_switch( uint num ) {
	if ( num >= bob_get_switch_count() ) return false;

	const uint32_t mask = 1 << num;
	return !!(bob_get_switches() & mask);
}

//----------------------------------------------------------------

uint bob_get_input_count() {
	return bob_get_button_count() + bob_get_switch_count();
}

//----------------------------------------------------------------

uint32_t bob_get_inputs() {
	uint32_t obits = 0; // output
	uint obit = 0;

	for ( uint gpio : GPIO_PLEXIBOARD_BUTTONS ) {
		obits |= (uint32_t)digitalRead( gpio ) << obit;
		++ obit;
	}

	for ( uint gpio : GPIO_PLEXIBOARD_SWITCHES ) {
		obits |= (uint32_t)digitalRead( gpio ) << obit;
		++ obit;
	}

	return obits;
}

//----------------------------------------------------------------
