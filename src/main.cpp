#include <Arduino.h>

// put function declarations here:
const int LED_PIN = 27;
const uint16_t UNIT_MS = 100; // 1 dot

void waitUnits(uint8_t units) {
  delay((uint32_t)units * UNIT_MS);
}

const char* DIGIT_MORSE[10] = {
  "-----", ".----", "..---", "...--", "....-",
  ".....", "-....", "--...", "---..", "----."
};

void blinkMorsePattern(const char* pattern) {
  for (size_t i = 0; pattern[i] != '\0'; i++) {
    char sym = pattern[i];

    // LED ON for dot or dash duration
    digitalWrite(LED_PIN, HIGH);
    if (sym == '.') {
      waitUnits(1); // dot
    } else { // '-'
      waitUnits(3); // dash
    }
    digitalWrite(LED_PIN, LOW);

    // - gap: between elements inside the same digit: 1 unit
    if (pattern[i + 1] != '\0') {
      waitUnits(1); // intra-element gap
    }
  }
}

void blinkDigit(char d) {
  const char* pattern = DIGIT_MORSE[d - '0'];
  blinkMorsePattern(pattern);

  // Inter-digit gap (between characters): 3 units
  waitUnits(3);
}


void setup() {
  // put your setup code here, to run once:
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Serial.begin(115200);
  delay(1000);

  Serial.println("Enter a number and press Enter...");
}

void loop() {
  // put your main code here, to run repeatedly:
  if (Serial.available()) {
    String s = Serial.readStringUntil('\n');  // reads until newline
    s.trim();                                 // remove CR/LF/spaces
    if (s.length() > 0) {
      for (size_t i = 0; i < (size_t)s.length(); i++) {
        if (!isDigit(s[i])) {
          Serial.println("Error: Please enter a number only. Try again.");
          return;
        }
      }
      Serial.print("You sent: ");
      Serial.println(s);

      for (size_t i = 0; i < (size_t)s.length(); i++) {
        blinkDigit(s[i]);
      }

      waitUnits(7); // to make repeats clearer
      Serial.println("Done. Enter another number anytime.");
    }
  }
}

// put function definitions here: