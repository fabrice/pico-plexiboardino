//----------------------------------------------------------------
//
// Raspberry Pico
// Target : Arduino
//
// CFPT Électronique
//
// API pour la carte microcontrôleur école
//
//----------------------------------------------------------------

#include <Arduino.h> // all the arduino base stuff

//----------------------------------------------------------------
// I/O

// leds

constexpr uint GPIO_PICOBOARD_LED_0 = 20;
constexpr uint GPIO_PICOBOARD_LED_1 = 21;
constexpr uint GPIO_PICOBOARD_LED_2 = 22;
constexpr uint GPIO_PICOBOARD_LED_3 = 23;

// buttons

constexpr uint GPIO_PICOBOARD_BUTTON_0 = 24;
constexpr uint GPIO_PICOBOARD_BUTTON_1 = 25;

// adc

constexpr uint GPIO_PICOBOARD_ADC_0 = 26;
constexpr uint GPIO_PICOBOARD_ADC_1 = 27;
constexpr uint GPIO_PICOBOARD_ADC_2 = 28;
constexpr uint GPIO_PICOBOARD_ADC_3 = 29;

//----------------------------------------------------------------

/*! picoboard_init()
 * \brief configure les entrées et sorties pour la carte microcontrôleur école.
 * \return PICO_OK ou un code d'erreur
 */
int picoboard_init();

//----------------------------------------------------------------

/*! pico_get_led_count()
 * \brief retourne le nombre de diodes.
 * \return nombre de diodes
 */
[[nodiscard]]
uint8_t pico_get_led_count();

//----------------------------------------------------------------

/*! pico_get_leds()
 * \brief retourne l'état des diodes.
 * \return état des diodes, LSB -> diode 0
 */
[[nodiscard]]
uint8_t pico_get_leds();

//----------------------------------------------------------------

/*! pico_get_led()
 * \brief retourne l'état de la diode num.
 * \param num numéro de diode ou bit
 * \return état de la diode num
 */
[[nodiscard]]
bool pico_get_led( uint num );

//----------------------------------------------------------------

/*! pico_put_leds()
 * \brief écrit l'état des diodes.
 * \param bits état des diodes, LSB -> diode 0
 */
void pico_put_leds( uint8_t bits );

//----------------------------------------------------------------

/*! pico_put_led()
 * \brief écrit l'état de la diode num.
 * \param num numéro de la diode ou bit
 * \param on état de la diode num
 */
void pico_put_led( uint num, bool on );

//----------------------------------------------------------------

/*! pico_set_led()
 * \brief allume la diode num.
 * \param num numéro de la diode ou bit
 */
void pico_set_led( uint num );

//----------------------------------------------------------------

/*! pico_clr_led()
 * \brief éteint la diode num.
 * \param num numéro de la diode ou bit
 */
void pico_clr_led( uint num );

//----------------------------------------------------------------

/*! pico_xor_led()
 * \brief inverse la diode num.
 * \param num numéro de la diode ou bit
 */
void pico_xor_led( uint num );

//----------------------------------------------------------------

/*! pico_get_button_count()
 * \brief retourne le nombre de boutons poussoirs.
 * \return nombre de boutons
 */
[[nodiscard]]
uint8_t pico_get_button_count();

//----------------------------------------------------------------

/*! pico_get_buttons()
 * \brief retourne l'état des boutons (actifs bas).
 * \return état des boutons, LSB -> bouton 0
 */
[[nodiscard]]
uint8_t pico_get_buttons();

//----------------------------------------------------------------

/*! pico_get_button()
 * \brief retourne l'état du bouton num.
 * \param num numéro de bouton ou bit
 * \return état du bouton num
 */
[[nodiscard]]
bool pico_get_button( uint num );

//----------------------------------------------------------------
