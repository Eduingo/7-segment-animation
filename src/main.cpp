#include <Arduino.h>
#include <TM1637Display.h>

// Nastavení pinů pro 7-segmentový displej s TM1637
#define CLK 10
#define DIO 9

// Vytvoření instance displeje z knihovny TM1637
TM1637Display displej(CLK, DIO);

// Definice animací segmentů
const uint8_t segAnim1[][4] = { 
    { 0, SEG_A, 0, 0 },
    { 0, 0, SEG_A, 0 },
    { 0, 0, SEG_B, 0 },
    { 0, 0, SEG_C, 0 },
    { 0, 0, SEG_D, 0 },
    { 0, SEG_D, 0, 0 },
    { 0, SEG_E, 0, 0 },
    { 0, SEG_F, 0, 0 },
};
const uint8_t segAnim2[][4] = { 
    { SEG_A, 0, 0, 0 },
    { 0, SEG_A, 0, 0 },
    { 0, 0, SEG_A, 0 },
    { 0, 0, 0, SEG_A },
    { 0, 0, 0, SEG_B },
    { 0, 0, 0, SEG_C },
    { 0, 0, 0, SEG_D },
    { 0, 0, SEG_D, 0 },
    { 0, SEG_D, 0, 0 },
    { SEG_D, 0, 0, 0 },
    { SEG_E, 0, 0, 0 },
    { SEG_F, 0, 0, 0 },
};
const uint8_t segAnim3[][4] = { 
    { SEG_A, 0, 0, 0 },
    { 0, SEG_A, 0, 0 },
    { 0, SEG_B, 0, 0 },
    { 0, 128, 0, 128 },
    { 0, 0, SEG_E, 0 },
    { 0, 0, SEG_D, 0 },
    { 0, 0, 0, SEG_D },
    { 0, 0, 0, SEG_C },
    { 0, 0, 0, SEG_B },
    { 0, 0, 0, SEG_A },
    { 0, 0, SEG_A, 0 },
    { 0, 0, SEG_F, 0 },
    { 0, 128, 0, 128 },
    { 0, SEG_C, 0, 0 },
    { 0, SEG_D, 0, 0 },
    { SEG_D, 0, 0, 0 },
    { SEG_E, 0, 0, 0 },
    { SEG_F, 0, 0, 0 },
};
// Deklarace funkce pro přehrání animace
template <size_t N>
void playSegmentAnimation(const uint8_t (&anim)[N][4], uint8_t frameDelay = 100);

void setup() {
    // Nastavení svítivosti v rozsahu 8-15
    displej.setBrightness(15);
}

void loop() {
    // Zobrazení čísla "1"
    displej.showNumberDec(1);
    delay(1000);
    // Přehrání první animace
    for (size_t i = 0; i < 3; i++) {
        playSegmentAnimation(segAnim1);
    }

    // Zobrazení čísla "2"
    displej.showNumberDec(2);
    delay(1000);
    // Přehrání druhé animace
    for (size_t i = 0; i < 3; i++) {
        playSegmentAnimation(segAnim2, 80);
    }

    // Zobrazení čísla "3"
    displej.showNumberDec(3);
    delay(1000);
    // Přehrání třetí animace
    for (size_t i = 0; i < 3; i++) {
        playSegmentAnimation(segAnim3, 40);
    }
}

// Funkce pro přehrání animace
template <size_t N>
void playSegmentAnimation(const uint8_t (&anim)[N][4], uint8_t frameDelay) {
    for (size_t i = 0; i < N; ++i) {
        displej.setSegments(anim[i]);
        delay(frameDelay);
    }
}