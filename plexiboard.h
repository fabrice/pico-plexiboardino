//----------------------------------------------------------------
//
// Raspberry Pico
// Target : Arduino
//
// CFPT Électronique
//
// API pour la carte plexiboard école
//
//----------------------------------------------------------------

#include <Arduino.h> // all the arduino base stuff

//----------------------------------------------------------------
// ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣀⣀⠤⠶⠿⠷⠶⣄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
// ⠀⠀⠀⠀⠀⠀⠀⠀⠀⣀⠀⠀⠀⠀⠀⠀⢀⣠⠶⠛⠉⠀⠀⠀⠀⠀⠀⠀⠀⠑⢦⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
// ⠀⠀⠀⠀⠀⠀⠀⠀⠀⡟⢦⡀⠀⠀⠀⣰⠏⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢀⣴⣾⠿⣦⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
// ⠀⠀⠀⠀⠀⠀⠀⠀⢠⠃⡜⠀⠀⠀⣸⠃⠀⠀⠀⠀⢀⡔⠒⡄⠀⠀⠀⠀⠎⣭⣾⣷⣾⣧⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
// ⠀⠀⠀⠀⠀⠀⠀⣠⠏⠚⠒⠦⣄⢠⣇⡴⣆⠀⠀⣀⣞⣀⣤⣽⣤⣤⣤⣶⡦⠼⢯⣭⡝⢹⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
// ⠀⠀⠀⠀⠀⠀⣴⠃⢀⠈⠲⢴⢣⣿⣽⠁⠘⡿⠟⠛⠉⢉⡽⠋⠀⠀⣀⣀⡈⠉⠙⠻⣯⢿⣢⣄⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
// ⠀⠀⠀⠀⢠⡞⡁⠀⠈⠉⢲⣾⡾⣿⠿⠖⠊⠀⠀⠀⠀⠈⢀⠤⠚⠉⠀⠀⠀⠉⠒⢄⠘⣆⠈⠙⢻⡆⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
// ⠀⠀⢀⡴⠋⣰⠛⠋⠙⠓⠋⢹⡿⠁⠀⠀⠀⠀⠀⠀⠀⣰⠋⠀⠀⢀⣀⣀⠀⠀⠀⠀⠱⡸⣶⠒⠉⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
// ⠀⣠⠟⠁⡼⠁⠀⠀⠀⠀⣰⠏⠀⠀⠀⠀⠀⠀⠀⠀⢀⠃⠀⢠⠞⢩⣤⣌⡑⣆⠀⠀⠀⢳⠘⣆⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
// ⢸⣇⠀⠘⠛⠒⠲⠦⠤⠴⠇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠸⠀⠀⢸⠀⢿⣿⣶⠇⢸⠀⠀⠀⢸⠀⠸⡆⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
// ⠀⠈⠙⠲⠶⣤⣀⣀⠀⠀⠀⠀⠀⠀⠀⣠⢤⡤⠀⠀⠀⢇⠀⠈⠣⣈⣉⣉⠤⠋⠀⠀⠀⡸⠀⠀⢿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
// ⠀⠀⠀⠀⠀⠀⠀⠉⣿⠁⠀⠀⠀⠀⠀⠀⢸⣷⡀⠀⠀⠈⢦⡀⠀⠀⠀⠀⠀⠀⠀⢀⡴⠃⠀⠀⢸⣧⣀⠀⠀⠀⠀⠀⢀⣀⠀⠀⠀⠀
// ⠀⠀⠀⠀⠀⠀⠀⠀⣿⠀⠀⠀⠀⠀⠀⠀⢸⣿⣷⣄⠀⠀⠀⠉⠒⠤⣄⣀⣠⠤⠖⠋⠀⠀⠀⠀⠀⣇⠈⢳⣤⠤⠖⣻⣧⠈⢆⠀⠀⠀
// ⠀⠀⠀⠀⠀⠀⠀⠀⢻⡀⠀⠀⠀⠀⠀⠀⠀⣿⣿⣿⠳⣄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢰⡟⢛⡩⠔⠚⠁⠲⡞⢻⣼⣦⣀⠀
// ⠀⠀⠀⠀⠀⠀⠀⠀⠘⣧⠀⠀⠀⠀⠀⠀⠀⠘⣆⠘⢦⠤⡍⠒⢤⣄⣀⡀⠀⠀⠀⢀⣀⡤⠀⢀⡾⠋⠁⠀⠀⠀⠀⠀⣏⡀⢽⣹⣿⠇
// ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠘⣧⡀⠀⠀⠀⠀⠀⠀⠈⢧⣄⡠⣌⠈⠉⢦⢤⣭⣉⣩⣍⡹⠋⠀⢀⡼⠁⠀⠀⠀⠀⠀⠀⠀⠀⡇⠐⢿⢳⠀
// ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠘⢷⣄⠀⠀⠀⠀⠀⠀⠀⠉⠓⠬⣅⣉⣉⠒⢛⣛⣿⠻⠦⠀⣠⡞⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠠⠆⢎⠈⢇
// ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠙⢷⣦⣀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠀⠀⢀⣠⠾⣏⢇⠀⠀⠀⠀⠀⣤⣰⡷⢄⣀⠤⣒⡩⠴⠋
// ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠸⣏⠙⠻⣶⣤⣄⣀⣀⣀⣀⣀⣀⣀⣤⡴⠶⢿⡁⠀⠘⣎⣆⠀⠀⠀⡿⢿⠙⢷⣄⣙⡟⠁⠀⠀⠀
// ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢻⡀⠀⣿⠀⠈⠉⠉⠉⠉⠉⠉⠉⠻⣦⠀⠘⣇⠀⠀⠹⡞⣄⣤⣾⠷⣌⣳⡤⠞⠁⠀⠀⠀⠀⠀
// ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢨⠇⠀⡿⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠘⢧⠀⢹⡆⠀⠀⠙⠛⠉⠀⠀⠀⠉⠀⠀⠀⠀⠀⠀⠀⠀
// ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢠⡟⠀⡼⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣸⠃⣰⠇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
// ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢠⡟⠀⣼⠁⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣰⠇⢠⡏⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
// ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢠⡟⠀⢸⡇⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢠⡏⠀⣾⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
// ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣠⡟⠀⠀⢸⡄⠀⣀⠀⠀⠀⠀⠀⠀⠀⠀⢠⡟⠀⠀⣏⠀⠀⢀⣀⣤⣤⣄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
// ⠀⠀⠀⠀⠀⠀⠀⠀⠀⣰⠏⠀⠠⢤⣌⣛⣯⡉⢷⡀⠀⠀⠀⠀⠀⢠⡿⠀⠀⠀⠉⠉⠉⠙⣛⠶⡌⠻⡛⣄⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
// ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠙⠳⢦⣴⠁⠹⡁⠈⣧⡀⢳⠀⠀⠀⠀⠀⠈⠙⠛⠒⠒⠶⠤⠤⢤⣯⣀⣘⣦⠿⠟⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
// ⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠉⠓⠾⠋⠓⠋⠈⠉⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀
//----------------------------------------------------------------
// I/O

/*
 -----                                                             -----
|  .  |                                                           |  .  |
|  x  |                                                           | GND |
|  .  |                                                           |  .  |
| SW7 | GPIO 0                                    ADC 3 / GPIO 29 | BT0 |
|  .  |                                                           |  .  |
| SW6 | GPIO 1                                    ADC 2 / GPIO 28 | BT1 |
|  .  |                                                           |  .  |
| SW5 | GPIO 2                                    ADC 1 / GPIO 27 | BT2 |
|  .  |                                                           |  .  |
| SW4 | GPIO 3                                    ADC 0 / GPIO 26 | BT3 |
|  .  |                                                           |  .  |
| SW3 | GPIO 4                                            GPIO 19 | BT4 |
|  .  |                                                           |  .  |
| SW2 | GPIO 5                                            GPIO 18 | BT5 |
|  .  |                                                           |  .  |
| SW1 | GPIO 6                                            GPIO 17 | BT6 |
|  .  |                                                           |  .  |
| SW0 | GPIO 7                                            GPIO 16 | BT7 |
|  .  |                                                           |  .  |
| GND |                                                           |  x  |
 -----         G     G     G     G     G     G     G     G         -----
               P     P     P     P     P     P     P     P
               I     I     I     I     I     I     I     I
               O     O     O     O     O     O     O     O
               8     9    1O    11    12    13    14    15
       -----------------------------------------------------------
      |  .  |  .  |  .  |  .  |  .  |  .  |  .  |  .  |  .  |  .  |
      |  x  | D7  | D6  | D5  | D4  | D3  | D2  | D1  | D0  | GND |
       -----------------------------------------------------------
 */

// leds

constexpr uint GPIO_PLEXIBOARD_LED_0 = 15;
constexpr uint GPIO_PLEXIBOARD_LED_1 = 14;
constexpr uint GPIO_PLEXIBOARD_LED_2 = 13;
constexpr uint GPIO_PLEXIBOARD_LED_3 = 12;
constexpr uint GPIO_PLEXIBOARD_LED_4 = 11;
constexpr uint GPIO_PLEXIBOARD_LED_5 = 10;
constexpr uint GPIO_PLEXIBOARD_LED_6 =  9;
constexpr uint GPIO_PLEXIBOARD_LED_7 =  8;

// buttons

constexpr uint GPIO_PLEXIBOARD_BUTTON_0 = 29; // ADC 3
constexpr uint GPIO_PLEXIBOARD_BUTTON_1 = 28; // ADC 2
constexpr uint GPIO_PLEXIBOARD_BUTTON_2 = 27; // ADC 1
constexpr uint GPIO_PLEXIBOARD_BUTTON_3 = 26; // ADC 0
constexpr uint GPIO_PLEXIBOARD_BUTTON_4 = 19;
constexpr uint GPIO_PLEXIBOARD_BUTTON_5 = 18;
constexpr uint GPIO_PLEXIBOARD_BUTTON_6 = 17;
constexpr uint GPIO_PLEXIBOARD_BUTTON_7 = 16;

// switches

constexpr uint GPIO_PLEXIBOARD_SWITCH_0 = 7;
constexpr uint GPIO_PLEXIBOARD_SWITCH_1 = 6;
constexpr uint GPIO_PLEXIBOARD_SWITCH_2 = 5;
constexpr uint GPIO_PLEXIBOARD_SWITCH_3 = 4;
constexpr uint GPIO_PLEXIBOARD_SWITCH_4 = 3;
constexpr uint GPIO_PLEXIBOARD_SWITCH_5 = 2;
constexpr uint GPIO_PLEXIBOARD_SWITCH_6 = 1;
constexpr uint GPIO_PLEXIBOARD_SWITCH_7 = 0;

// adc

constexpr uint GPIO_PLEXIBOARD_ADC_0 = 26; // BUTTON 3
constexpr uint GPIO_PLEXIBOARD_ADC_1 = 27; // BUTTON 2
constexpr uint GPIO_PLEXIBOARD_ADC_2 = 28; // BUTTON 1
constexpr uint GPIO_PLEXIBOARD_ADC_3 = 29; // BUTTON 0

//----------------------------------------------------------------

/*! plexiboard_init()
 * \brief configure les entrées et sorties pour la carte école.
 * \return PICO_OK ou un code d'erreur
 */
int plexiboard_init();

//----------------------------------------------------------------

/*! bob_get_led_count()
 * \brief retourne le nombre de diodes.
 * \return nombre de diodes
 */
[[nodiscard]]
uint bob_get_led_count();

//----------------------------------------------------------------

/*! bob_get_leds()
 * \brief retourne l'état des diodes.
 * \return état des diodes, LSB -> diode 0
 */
[[nodiscard]]
uint32_t bob_get_leds();

//----------------------------------------------------------------

/*! bob_get_led()
 * \brief retourne l'état de la diode num.
 * \param num numéro de diode ou bit
 * \return état de la diode num
 */
[[nodiscard]]
bool bob_get_led( uint num );

//----------------------------------------------------------------

/*! bob_put_leds()
 * \brief écrit l'état des diodes.
 * \param bits état des diodes, LSB -> diode 0
 */
void bob_put_leds( uint32_t bits );

//----------------------------------------------------------------

/*! bob_put_led()
 * \brief écrit l'état de la diode num.
 * \param num numéro de la diode ou bit
 * \param on état de la diode num
 */
void bob_put_led( uint num, bool on );

//----------------------------------------------------------------

/*! bob_set_led()
 * \brief allume la diode num.
 * \param num numéro de la diode ou bit
 */
void bob_set_led( uint num );

//----------------------------------------------------------------

/*! bob_clr_led()
 * \brief éteint la diode num.
 * \param num numéro de la diode ou bit
 */
void bob_clr_led( uint num );

//----------------------------------------------------------------

/*! bob_xor_led()
 * \brief inverse la diode num.
 * \param num numéro de la diode ou bit
 */
void bob_xor_led( uint num );

//----------------------------------------------------------------

/*! bob_get_button_count()
 * \brief retourne le nombre de boutons poussoirs.
 * \return nombre de boutons
 */
[[nodiscard]]
uint bob_get_button_count();

//----------------------------------------------------------------

/*! bob_get_buttons()
 * \brief retourne l'état des boutons (actifs bas).
 * \return état des boutons, LSB -> bouton 0
 */
[[nodiscard]]
uint32_t bob_get_buttons();

//----------------------------------------------------------------

/*! bob_get_buttons_value()
 * \brief retourne la valeur codée par les boutons.
 * \param mask
 * \return valeur
 */
[[nodiscard]]
uint32_t bob_get_buttons_value( uint32_t mask );

//----------------------------------------------------------------

/*! bob_get_button()
 * \brief retourne l'état du bouton num.
 * \param num numéro de bouton ou bit
 * \return état du bouton num
 */
[[nodiscard]]
bool bob_get_button( uint num );

//----------------------------------------------------------------

/*! bob_get_switch_count()
 * \brief retourne le nombre de switches.
 * \return nombre de switches
 */
[[nodiscard]]
uint bob_get_switch_count();

//----------------------------------------------------------------

/*! bob_get_switches()
 * \brief retourne l'état des switches.
 * \return état des switches, LSB -> switch 0
 */
[[nodiscard]]
uint32_t bob_get_switches();

//----------------------------------------------------------------

/*! bob_get_switches_value()
 * \brief retourne la valeur codée par les switches.
 * \param mask
 * \return valeur
 */
[[nodiscard]]
uint32_t bob_get_switches_value( uint32_t mask );

//----------------------------------------------------------------

/*! bob_get_switch()
 * \brief retourne l'état du switch num.
 * \param num numéro de switch ou bit
 * \return état du switch num
 */
[[nodiscard]]
bool bob_get_switch( uint num );

//----------------------------------------------------------------

/*! bob_get_input_count()
 * \brief retourne le nombre d'entrées (boutons poussoirs & switches).
 * \return nombre d'entrées
 */
[[nodiscard]]
uint bob_get_input_count();

//----------------------------------------------------------------

/*! bob_get_inputs()
 * \brief retourne l'état des entrées (boutons poussoirs & switches).
 * \return état des entrées
 */
[[nodiscard]]
uint32_t bob_get_inputs();

//----------------------------------------------------------------
