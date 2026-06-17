#include <Arduino.h>
// https://docs.arduino.cc/language-reference/
// https://support.arduino.cc/hc/en-us/articles/4402771781522-Change-text-and-display-size-settings-in-Arduino-IDE#ide2

#include "picoboard.h"
#include "plexiboard.h"


void setup() {

	Serial.begin( 115200 );

	picoboard_init();
	pico_put_leds( 0b0000 );

	plexiboard_init();
	bob_put_leds( 0b00000000 );

	Serial.println( "Hello" );

}

void loop() {

	//Serial.println( "Hello" );
	String hello = "Hello";

	digitalWrite( GPIO_PICOBOARD_LED_0, !digitalRead( GPIO_PICOBOARD_LED_0 ) );
	pico_xor_led( GPIO_PICOBOARD_LED_1 );
	digitalWrite( GPIO_PICOBOARD_LED_2, !digitalRead( GPIO_PICOBOARD_BUTTON_0 ) );
	digitalWrite( GPIO_PICOBOARD_LED_3, !digitalRead( GPIO_PICOBOARD_BUTTON_1 ) );

	bob_put_leds( bob_get_buttons() ^ bob_get_switches() );

	delay( 1000 );

}
