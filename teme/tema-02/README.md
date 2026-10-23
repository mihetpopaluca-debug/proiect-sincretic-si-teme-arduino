# Tema 2 - ADC, LCD si ceas Timer1

Tema urmareste citirea temperaturii unui LM35 prin ADC-ul ATmega328P, afisarea temperaturii si a unui ceas pornit de la o ora configurata, cu actualizare la fiecare secunda. Pentru ceas se foloseste Timer1, iar pentru LCD biblioteca `LiquidCrystal.h`.

Sursa cerintei: Campus UPT; transcrierea este in [cerinta.txt](cerinta.txt).

## Rulare

1. In contul propriu Tinkercad, deschideti circuitul Tema 2 si apasati **Simulate** (sau **Start Simulation**, in editor).
2. LCD-ul arata temperatura si ora initiala `12:00:00`, apoi ceasul avanseaza la fiecare secunda.
3. Selectati senzorul TMP36 si modificati temperatura din glisor. Afisajul si monitorul serial se actualizeaza la urmatoarea secunda.
4. Monitorul serial foloseste 9600 baud. Oprirea si repornirea simularii reseteaza ora la valoarea initiala din cod.

Pentru Arduino IDE se deschide fisierul `.ino` din folderul corespunzator senzorului si se selecteaza **Arduino Uno**. Varianta LM35 foloseste `SENSOR_IS_TMP36=0`; varianta din Tinkercad foloseste `1`. LCD-ul este conectat in paralel, fara adaptor I2C in aceasta tema.

## Configurarea perifericelor

- `ADMUX`: referinta AVCC, rezultat aliniat la dreapta, canal ADC0/A0.
- `ADCSRA`: ADC activ, prescaler 128. La 16 MHz, ceasul ADC este de 125 kHz.
- `ADSC`: porneste fiecare conversie; rezultatul este citit din registrul `ADC`. Programul nu foloseste `analogRead()`.
- Se face media a 16 conversii. Referinta presupusa este 5000 mV; pe o placa reala trebuie masurata AVCC pentru calibrare.
- Timer1 ruleaza in CTC, cu prescaler 1024 si `OCR1A=15624`: 16 000 000 / (1024 × 15625) = 1 intrerupere/s.
- Intreruperea incrementeaza ceasul si seteaza un indicator. Citirea ADC si scrierea pe LCD se fac in `loop()`, in afara intreruperii.
- Accesul la ceasul de 32 de biti este atomic, deoarece ATmega328P este un microcontroler pe 8 biti. La miezul noptii, ceasul revine la `00:00:00`.

## Senzorul

LM35 are 10 mV/°C: la 25°C se asteapta aproximativ 250 mV. TMP36 are aceeasi panta, dar 500 mV in plus: la 25°C produce aproximativ 750 mV. Conversia din simulare tine cont de aceasta diferenta.

La o referinta de 5 V si ADC de 10 biti, un pas reprezinta aproximativ 4,883 mV, adica 0,488°C. Afisarea unei zecimale nu inseamna precizie fizica de 0,1°C. Testele digitale nu confirma precizia unui senzor fizic sau deriva ceasului placii reale.

## Conexiuni

| Componenta | Conexiune Arduino / circuit |
|---|---|
| LCD RS | D12 |
| LCD E | D11 |
| LCD DB4, DB5, DB6, DB7 | D5, D4, D3, D2 |
| LCD R/W, GND, LED cathode | GND |
| LCD Power | 5 V |
| LCD LED anode | 5 V prin 220 Ω |
| Contrast LCD | Cursor potentiometru 10 kΩ; capete la 5 V si GND |
| LM35 / TMP36 Vout | A0 |
| Senzor alimentare | 5 V si GND, cu pinout verificat dupa fisa componentei |

Arduino este alimentat prin USB. Circuitul acestei teme nu contine bec sau sursa de 12 V.

## Documentatie tehnica

- Microchip - ATmega328P, Timer1 si ADC.
- Texas Instruments - LM35.
- Analog Devices - TMP35/TMP36/TMP37.
- Arduino - LiquidCrystal.

## Cod in format TXT

- [LM35](Tema2_LM35_Timer1.txt): identic cu varianta INO pentru montaj.
- [TMP36](Tema2_TMP36_Timer1.txt): identic cu varianta INO din simulare.

Captura simularii este inclusa in [simulare_tinkercad.png](simulare_tinkercad.png).
