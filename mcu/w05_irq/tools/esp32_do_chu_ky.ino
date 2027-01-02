// Do chu ky song vuong tren chan PA1 cua Blue Pill bang ESP32-S3 hoac ESP32-C3 (Arduino IDE)
// Noi day: Blue Pill PA1 -> ESP32 GPIO4, Blue Pill G -> ESP32 GND. Ca hai deu 3,3 V nen noi thang duoc.
// Mo Serial Monitor 115200. APP=clk dung: HIGH ~1000 us, LOW ~1000 us, chu ky ~2000 us (500 Hz).
const int PIN_DO = 4;

void setup() {
  Serial.begin(115200);
  pinMode(PIN_DO, INPUT);
}

void loop() {
  unsigned long hi = pulseIn(PIN_DO, HIGH, 200000);   // cho toi da 200 ms
  unsigned long lo = pulseIn(PIN_DO, LOW, 200000);
  if (hi == 0 || lo == 0) {
    Serial.println("Khong thay song: kiem tra day PA1, GND, va firmware APP=clk");
  } else {
    Serial.printf("HIGH %lu us, LOW %lu us, chu ky %lu us, tan so %.1f Hz\n",
                  hi, lo, hi + lo, 1000000.0 / (double)(hi + lo));
  }
  delay(500);
}
