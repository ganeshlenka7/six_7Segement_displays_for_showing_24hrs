// 6-digit 8-segment 24-hour countdown (HH:MM:SS)
// Arduino Mega, pins 30–43
// SUN056CAPG common anode

// Segment pins a,b,c,d,e,f,g,dp
const int segmentPins[8] = {30,31,32,33,34,35,36,37};

// Digit select pins D1–D6 (leftmost = hours, rightmost = seconds)
const int digitPins[6] = {43,42,41,40,39,38}; // D1-leftmost = hours tens, D6-rightmost = seconds units

// Segment codes 0–9
const byte numbers[10] = {
  0b00111111, // 0
  0b00000110, // 1
  0b01011011, // 2
  0b01001111, // 3
  0b01100110, // 4
  0b01101101, // 5
  0b01111101, // 6
  0b00000111, // 7
  0b01111111, // 8
  0b01101111  // 9
};

// Timer variables
int hours = 24;
int minutes = 0;
int seconds = 0;

bool colonState = true; // blinking colon

void setup() {
  for(int i=0;i<8;i++) pinMode(segmentPins[i], OUTPUT);
  for(int i=0;i<6;i++) pinMode(digitPins[i], OUTPUT);
  for(int i=0;i<6;i++) digitalWrite(digitPins[i], LOW); // turn digits off
}

void loop() {
  static unsigned long lastUpdate = 0;
  static unsigned long lastColon = 0;

  // Countdown timer update every 1 second
  if (millis() - lastUpdate >= 1000) {
    lastUpdate = millis();
    seconds--;
    if (seconds < 0) {
      seconds = 59;
      minutes--;
    }
    if (minutes < 0) {
      minutes = 59;
      hours--;
    }
    if (hours < 0) {
      hours = 0;
      minutes = 0;
      seconds = 0; // stop at 00:00:00
    }
  }

  // Blink colon every 500ms
  if (millis() - lastColon >= 500) {
    lastColon = millis();
    colonState = !colonState;
  }

  // Split time into digits (HH:MM:SS)
  int digits[6];
  digits[0] = hours / 10;   // hours tens
  digits[1] = hours % 10;   // hours units
  digits[2] = minutes / 10; // minutes tens
  digits[3] = minutes % 10; // minutes units
  digits[4] = seconds / 10; // seconds tens
  digits[5] = seconds % 10; // seconds units

  // Multiplex all 6 digits (leftmost pin = digits[0])
  for(int d=0; d<6; d++){
    digitalWrite(digitPins[d], HIGH);  // turn ON current digit (common anode)
    showDigit(digits[d], d);           // display number
    delay(2);                           // 2ms per digit
    digitalWrite(digitPins[d], LOW);    // turn OFF digit
  }
}

// Display number on segments (inverted for common anode)
void showDigit(int num, int digitIndex){
  byte segs = numbers[num];
  for(int i=0;i<7;i++){
    digitalWrite(segmentPins[i], ((segs >> i) & 0x01) ? LOW : HIGH); // LOW = ON
  }

  // DP as colon between HH:MM and MM:SS
  if((digitIndex==1 || digitIndex==3) && colonState)
    digitalWrite(segmentPins[7], LOW);  // DP ON
  else
    digitalWrite(segmentPins[7], HIGH); // DP OFF
}