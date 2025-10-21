#include <Arduino.h>
#include <Bounce2.h>
#include <TM1637Display.h>

#define LED_GREEN   15
#define LED_RED     14
#define LED_YELLOW  13
#define LED_BLUE    12

#define BUTTON_GREEN  1
#define BUTTON_RED    2
#define BUTTON_YELLOW 3
#define BUTTON_BLUE   4

#define BUZZER_PIN 34

const uint8_t AHOJ[] = {
  SEG_A | SEG_B | SEG_C | SEG_E | SEG_F | SEG_G,   // A
  SEG_B | SEG_C | SEG_E | SEG_F | SEG_G,           // H
  SEG_A | SEG_B | SEG_C | SEG_D | SEG_E | SEG_F,   // O
  SEG_B | SEG_C | SEG_D | SEG_E                    // J
};

// nastavení čísel pinů pro propojení s Arduinem
#define CLK 10
#define DIO 9

// vytvoření instance displej z knihovny TM1637
TM1637Display displej(CLK, DIO);

Bounce2::Button btnRed    = Bounce2::Button();
Bounce2::Button btnYellow = Bounce2::Button();
Bounce2::Button btwGreen  = Bounce2::Button();
Bounce2::Button btnBlue   = Bounce2::Button();

bool ledStateRed    = LOW;
bool ledStateYellow = LOW;
bool ledStateGreen  = LOW;
bool ledStateBlue   = LOW;

uint8_t sequence[64]    = {};
uint8_t sequenceLength  = 0;
uint8_t pressedButton   = 0;

bool fireSensorEnabled = false;

void generateNextSequenceStep() {
    sequence[sequenceLength] = random(1, 5);
    sequenceLength++;
}

void lightUpLed(uint8_t led) {
    switch (led) {
        case 1:
            digitalWrite(LED_RED, HIGH);
            tone(BUZZER_PIN, 400);
            break;
        case 2:
            digitalWrite(LED_YELLOW, HIGH);
            tone(BUZZER_PIN, 800);
            break;
        case 3:
            digitalWrite(LED_GREEN, HIGH);
            tone(BUZZER_PIN, 1600);
            break;
        case 4:
            digitalWrite(LED_BLUE, HIGH);
            tone(BUZZER_PIN, 2500);
            break;
    }
}

void lightOnLeds() {
    digitalWrite(LED_RED,       HIGH);
    digitalWrite(LED_YELLOW,    HIGH);
    digitalWrite(LED_GREEN,     HIGH);
    digitalWrite(LED_BLUE,      HIGH);
}

void lightOffLeds() {
    digitalWrite(LED_RED,       LOW);
    digitalWrite(LED_YELLOW,    LOW);
    digitalWrite(LED_GREEN,     LOW);
    digitalWrite(LED_BLUE,      LOW);
    noTone(BUZZER_PIN);
}

void playSequence() {
    for (uint8_t i = 0; i < sequenceLength; i++) {
        lightUpLed(sequence[i]);
        delay(500);
        lightOffLeds();
        delay(100);
    }
}

uint8_t getPressedButton() {
    uint8_t pressedButton = 0;
    // Wait till any button pressed
    while (1) {
        btnRed.update(); 
        btnYellow.update(); 
        btwGreen.update(); 
        btnBlue.update();

        if (pressedButton == 0) {
            if (btnRed.pressed()) {
                pressedButton = 1;
            } else if (btnYellow.pressed()) {
                pressedButton = 2;
            } else if (btwGreen.pressed()) {
                pressedButton = 3;
            } else if (btnBlue.pressed()) {
                pressedButton = 4;
            }
        } else {
            lightUpLed(pressedButton);

            if (btnRed.released() || btnYellow.released() || btwGreen.released() || btnBlue.released()) {
                delay(100);
                lightOffLeds();
                return pressedButton;
            }
        }
    }
}

// nahraď existující definici funkcí tímto
template <size_t N>
void playSegmentAnimation(const uint8_t (&anim)[N][4], uint8_t frameDelay = 100) {
    for (size_t i = 0; i < N; ++i) {
        displej.setSegments(anim[i]);
        delay(frameDelay);
    }
}

void playWinAnimation() {
    for (uint8_t i = 0; i < 3; i++) {
        tone(BUZZER_PIN, i*1000);
        lightOnLeds();
        delay(100);
        lightOffLeds();
        delay(100);
    }
}

void playLoseAnimation() {
    for (uint8_t i = 0; i < 3; i++) {
        tone(BUZZER_PIN, 800/(i+1));
        lightOnLeds();
        delay(200);
        lightOffLeds();
        delay(200);
    }
    delay(500);
}

void setup() {
    Serial.begin(115200);

    pinMode(LED_RED,    OUTPUT);
    pinMode(LED_YELLOW, OUTPUT);
    pinMode(LED_GREEN,  OUTPUT);
    pinMode(LED_BLUE,   OUTPUT);

    btnRed.attach(   BUTTON_RED,    INPUT);
    btnYellow.attach(BUTTON_YELLOW, INPUT);
    btwGreen.attach( BUTTON_GREEN,  INPUT);
    btnBlue.attach(  BUTTON_BLUE,   INPUT);
    
    // nastavení svítivosti v rozsahu 8-15
    displej.setBrightness(15);

    uint8_t segAnim1[][4] = { 
        { 0, SEG_A, 0, 0 },
        { 0, 0, SEG_A, 0 },
        { 0, 0, SEG_B, 0 },
        { 0, 0, SEG_C, 0 },
        { 0, 0, SEG_D, 0 },
        { 0, SEG_D, 0, 0 },
        { 0, SEG_E, 0, 0 },
        { 0, SEG_F, 0, 0 },
    };
    uint8_t segAnim2[][4] = { 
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
    uint8_t segAnim3[][4] = { 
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

    // nahraď $SELECTION_PLACEHOLDER$ tímto
    while (1)
    {
        playSegmentAnimation(segAnim3, 40);
    }

    displej.setSegments(AHOJ);
    delay(2000);

    // btnRed.setPressedState(HIGH); 
    // btnYellow.setPressedState(HIGH); 
    // btwGreen.setPressedState(HIGH); 
    // btnBlue.setPressedState(HIGH); 

    // random seed
    randomSeed(analogRead(0));
    generateNextSequenceStep();
}

void loop() {

    // int btn1 = analogRead(1);
    // int btn2 = analogRead(2);
    // int btn3 = analogRead(3);
    // int btn4 = analogRead(4);

    // Serial.print("Btn1: ");
    // Serial.print(btn1);
    // Serial.print(" Btn2: ");
    // Serial.print(btn2);
    // Serial.print(" Btn3: ");
    // Serial.print(btn3);
    // Serial.print(" Btn4: ");
    // Serial.println(btn4);

    playSequence();

    for (uint8_t i = 0; i < sequenceLength; i++) {
        pressedButton = getPressedButton();

        if (sequence[i] == pressedButton) {
            // Correct button pressed
            Serial.println("Correct button pressed");
            // Check if sequence is finished
            if (i == sequenceLength - 1) {

                // výpis čísla bez doplněných nul
                displej.showNumberDec(sequenceLength, false);

                // Generate next sequence step
                playWinAnimation();
                Serial.println("Generate next sequence step");

                generateNextSequenceStep();
                // Play sequence
                break;
            }

        } else {
            playLoseAnimation();
            // Wrong button pressed
            Serial.println("Wrong button pressed");
            // Reset sequence
            sequenceLength = 0;
            // Generate next sequence step
            generateNextSequenceStep();
            // Play sequence
            break;
        }
    }
}
