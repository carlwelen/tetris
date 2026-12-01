#include <stdint.h>
#define HEX_BASE 0x04000050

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

// Sätter en enskild display med hjälp av addressen och offset 0x10, kan även sätta displayen till helt släkt om utan för 0-9
static void set_hex_digit(int display_num, int digit) {
    if (display_num < 0 || display_num > 5) return;
    volatile uint32_t *hex_addr = (volatile uint32_t *)(HEX_BASE + (display_num * 0x10)); // addressen till rätt led

    if (digit < 0 || digit > 9) {
        *hex_addr = 0xFF; // Släck displayen helt
    } else {
        *hex_addr = SEVEN_SEG_DIGITS[digit]; //väljer rätt värde för siffran
    }
}

// Visar poängen med en max score på 999999 då alla platser isf är fyllda
void display_score(uint32_t score) {
    if (score > 999999) {
        score = 999999; 
    }

    for (int i = 0; i < 6; i++) {
    if (i > 0 && score == 0) {
        set_hex_digit(i, -1); // Släck oanvända displayer till vänster (lättare att se score)
    } else {
        set_hex_digit(i, score % 10);
        score /= 10;
    }
}
}