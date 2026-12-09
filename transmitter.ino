/*
 * Experiment 5: LASER-based VLC Digital Audio Transmitter (Mic -> Laser OOK)
 * Microcontroller: ESP32 DevKit
 * Hardware: 2-Pin Electret Mic + LM358 Preamp -> GPIO 32
 *           GPIO 25 -> 1k Resistor -> NPN Transistor -> 650nm Laser
 */

const int MIC_PIN = 32;      // LM358 Preamp Output connected via 1k resistor
const int LASER_PIN = 25;    // Transistor Base connected via 1k resistor

// High-frequency PWM settings (40 kHz carrier to prevent audible PWM whine)
const int PWM_FREQ = 40000;  // 40 kHz
const int PWM_RES = 8;       // 8-bit resolution (0 to 255)

void setup() {
  Serial.begin(115200);

  // Configure 12-bit ADC for Microphone input
  analogReadResolution(12);

  // Setup High-Frequency PWM on Laser Pin (ESP32 Arduino Core 3.x compatible)
  ledcAttach(LASER_PIN, PWM_FREQ, PWM_RES);

  Serial.println("VLC Audio Transmitter Ready. Speak into the mic...");
}

void loop() {
  // 1. Read analog audio signal from LM358 preamp (0 to 4095, centered around ~2048)
  int micVal = analogRead(MIC_PIN);

  // 2. Map 12-bit ADC value to 8-bit PWM duty cycle (0 to 255)
  int dutyCycle = map(micVal, 0, 4095, 0, 255);

  // 3. Modulate the 650nm Laser via NPN transistor switch
  ledcWrite(LASER_PIN, dutyCycle);

  // Sample rate control (~16 kHz audio sampling)
  delayMicroseconds(60);
}
