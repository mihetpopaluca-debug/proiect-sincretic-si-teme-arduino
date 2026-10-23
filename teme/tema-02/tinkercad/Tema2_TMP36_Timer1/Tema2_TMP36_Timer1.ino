// Tema 2: ADC0 + ceas Timer1, Arduino UNO / ATmega328P la 16 MHz.
#include <LiquidCrystal.h>
#include <avr/interrupt.h>
#include <util/atomic.h>

// LM35: 10 mV/C. In Tinkercad selectam TMP36, care are si un offset de 500 mV.
#ifndef SENSOR_IS_TMP36
#define SENSOR_IS_TMP36 1
#endif

constexpr uint8_t INITIAL_HOUR = 12, INITIAL_MINUTE = 0, INITIAL_SECOND = 0;
constexpr uint16_t ADC_REFERENCE_MV = 5000;
constexpr uint8_t ADC_SAMPLES = 16;
static_assert(F_CPU == 16000000UL, "Selectati Arduino Uno la 16 MHz.");
static_assert(INITIAL_HOUR < 24 && INITIAL_MINUTE < 60 && INITIAL_SECOND < 60,
              "Ora initiala nu este valida.");

// RS, E, DB4, DB5, DB6, DB7. R/W este conectat la GND.
LiquidCrystal lcd(12, 11, 5, 4, 3, 2);
volatile uint32_t secondsOfDay = uint32_t(INITIAL_HOUR) * 3600UL
                              + uint16_t(INITIAL_MINUTE) * 60U + INITIAL_SECOND;
volatile bool refreshPending = false;

// 16 MHz / 1024 = 15625 impulsuri/s. CTC numara de la 0 la 15624 inclusiv.
ISR(TIMER1_COMPA_vect) {
  if (++secondsOfDay == 86400UL) secondsOfDay = 0;
  refreshPending = true;
}

unsigned int readAdc0() {
  ADCSRA |= _BV(ADSC);
  while (ADCSRA & _BV(ADSC)) { }
  return ADC; // Citirea pe 16 biti respecta ordinea ADCL, ADCH.
}

void initAdc() {
  ADMUX = _BV(REFS0); // Referinta AVCC, aliniere la dreapta, canal ADC0.
  ADCSRB = 0;
  // Prescaler 128: ceas ADC de 125 kHz.
  ADCSRA = _BV(ADEN) | _BV(ADPS2) | _BV(ADPS1) | _BV(ADPS0);
  DIDR0 |= _BV(ADC0D);
  readAdc0(); // Se ignora prima conversie dupa initializare.
}

void initTimer1() {
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
    TCCR1A = 0;
    TCCR1B = 0;
    TCNT1 = 0;
    OCR1A = 15624;
    TIFR1 = _BV(OCF1A);
    TIMSK1 = _BV(OCIE1A);
    TCCR1B = _BV(WGM12) | _BV(CS12) | _BV(CS10); // CTC, prescaler 1024.
  }
}

void printLcdRow(unsigned char row, const char *text) {
  lcd.setCursor(0, row);
  uint8_t i = 0;
  while (text[i] && i < 16) lcd.write(text[i++]);
  while (i++ < 16) lcd.write(' ');
}

void updateDisplay(unsigned long clock) {
  uint32_t sum = 0;
  for (uint8_t i = 0; i < ADC_SAMPLES; ++i) sum += readAdc0();
  // ADC ideal: cod = Vin * 1024 / Vref. Se rotunjeste media la mV.
  const uint32_t denominator = uint32_t(ADC_SAMPLES) * 1024UL;
  const int16_t voltageMv = (sum * ADC_REFERENCE_MV + denominator / 2) / denominator;
  const int16_t temperatureTenths = voltageMv - (SENSOR_IS_TMP36 ? 500 : 0);
  const uint16_t magnitude = temperatureTenths < 0 ? -temperatureTenths : temperatureTenths;
  char temperature[8], line[17], time[9];
  snprintf(temperature, sizeof temperature, "%s%u.%u",
           temperatureTenths < 0 ? "-" : "", magnitude / 10, magnitude % 10);
  snprintf(line, sizeof line, "Temp: %6s C", temperature);
  printLcdRow(0, line);

  const unsigned hour = clock / 3600UL, minute = (clock / 60UL) % 60UL, second = clock % 60UL;
  snprintf(time, sizeof time, "%02u:%02u:%02u", hour, minute, second);
  snprintf(line, sizeof line, "Ora: %s", time);
  printLcdRow(1, line);
  Serial.print(time);
  Serial.print(F(", ADC0="));
  Serial.print((sum + ADC_SAMPLES / 2) / ADC_SAMPLES);
  Serial.print(F(", T="));
  Serial.print(temperature);
  Serial.println(F(" C"));
}

void setup() {
  Serial.begin(9600);
  lcd.begin(16, 2);
  initAdc();
  updateDisplay(secondsOfDay);
  initTimer1();
}

void loop() {
  bool ready = false;
  uint32_t clock = 0;
  // ATmega328P este pe 8 biti; citirea celor 32 biti trebuie sa fie atomica.
  ATOMIC_BLOCK(ATOMIC_RESTORESTATE) {
    if (refreshPending) {
      clock = secondsOfDay;
      refreshPending = false;
      ready = true;
    }
  }
  if (ready) updateDisplay(clock);
}
