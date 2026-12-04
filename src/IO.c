#include <stdbool.h>
#include <stdint.h>
#include "IO.h"
#define HEX_BASE 0x04000050
#define SWITCH_BASE 0x04000010
#define BUTTON_BASE 0x040000d0

// alla mönster för 7 seg displayerna för siffrorna 0-9
static const uint8_t SEVEN_SEG_DIGITS[10] = {
    0xC0, // 0: 1100 0000
    0xF9, // 1: 1111 1001
    0xA4, // 2: 1010 0100
    0xB0, // 3: 1011 0000
    0x99, // 4: 1001 1001
    0x92, // 5: 1001 0010
    0x82, // 6: 1000 0010
    0xF8, // 7: 1111 1000
    0x80, // 8: 1000 0000
    0x90  // 9: 1001 0000
};

// Sätter en enskild display med hjälp av addressen och offset 0x10, kan även
// sätta displayen till helt släkt om utan för 0-9
static void set_hex_digit(int display_num, int digit) {
  if (display_num < 0 || display_num > 5)
    return;
  volatile uint32_t *hex_addr =
      (volatile uint32_t *)(HEX_BASE +(display_num * 0x10)); // addressen till rätt led

  if (digit < 0 || digit > 9) {
    *hex_addr = 0xFF; // Släck displayen helt
  } else {
    *hex_addr = SEVEN_SEG_DIGITS[digit]; // väljer rätt värde för siffran
  }
}

// Visar poängen med en max score på 999999 då alla platser isf är fyllda
void display_score(uint32_t score) {
  if (score > 999999) {
    score = 999999;
  }

  for (int i = 0; i < 6; i++) {
    if (i > 0 && score == 0) {
      set_hex_digit(
          i,
          -1); // Släck oanvända displayer till vänster (lättare att se score)
    } else {
      set_hex_digit(i, score % 10);
      score /= 10;
    }
  }
}

// kunna läsa från switches
static uint32_t read_switches(void) {
  volatile uint32_t *switch_address = (volatile uint32_t *)SWITCH_BASE;
  return (*switch_address) & 0x3FF; // maska till de 10 sista bitsen
}
// kunna läsa från knappen
static bool read_button(void) {
  volatile uint32_t *button_address = (volatile uint32_t *)BUTTON_BASE;
  return ((*button_address) & 0x1);
}

bool is_button_pressed(void) {
  return read_button();
}

char get_highscore_initial(void) {
  uint32_t letter = (read_switches() >> 3) & 0x1Fu;
  return (char)('A' + (letter < 26 ? letter : 25));
}

// försöker flytta spel biten vid varje flip av switch 9 och 8, genom XOR görs
// det både vid båda flankerna så att man kan röra sig snabbare
int8_t get_horizontal_move(void) {
  static uint32_t prev_switch = 0;
  uint32_t current_switch = read_switches();

  uint32_t flipped = current_switch ^ prev_switch;
  prev_switch = current_switch;

  if (flipped & (1 << 9))
    return -1;
  if (flipped & (1 << 8))
    return 1;
  return 0;
}

// toggle funktion som ska göra att man kan droppa tetrominon snabbare
bool is_fast_drop_on(void) {
  uint32_t current_switch = read_switches();
  return (current_switch & (1 << 0));
}

// kollar om knappen är nedtryckt för att rotera, håller koll på knappens
// tidigare tillstånd för att den inte ska rotera i processorns hastighet
bool get_rotate(void) {
  static bool prev_button = false;
  bool current_button = read_button();

  if (current_button && !prev_button) {
    prev_button = true;
    return true;
  }
  prev_button = current_button;
  return false;
}
