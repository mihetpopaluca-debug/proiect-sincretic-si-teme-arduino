# Verificari pe PC si simulare termica

Din radacina repository-ului se ruleaza `python proiect/simulare/verifica.py` cu Python 3.9+ si `g++` cu suport C++11 in PATH. Scriptul foloseste biblioteca standard si compileaza in directorul temporar. Testele folosesc [codul regulatorului](../firmware/PID_Controller/core.cpp). Pentru `setup()` si `loop()` se simuleaza intrarile si perifericele placii.

La rularea din 17.12.2026 au trecut 50 de verificari ale regulatorului si 15 ale interfetei cu placa. Proba separata cu Kp = 1, Ki = Kd = 0 si tinta de 30 °C a dat cel mult 25/255 la iesirea PID pentru intrarile testate. Aceasta limita se aplica doar reglajului de proba.

## Model si rezultate

[Modelul](model.cpp) descrie incalzirea unui corp si intarzierea senzorului. In cazul nominal am presupus 25 °C initial si in mediul ambiant, 80% din cei 5 W transferati corpului, capacitate termica de 8 J/K, pierderi de 0,10 W/K si o constanta de timp a senzorului de 2 s. Pasul este de 100 ms. Generatorul pseudoaleator porneste de la aceeasi valoare la fiecare simulare. La racire, becul poate doar incetini pierderea de caldura.

| Caz simulat | Rezultat |
|---|---|
| Nominal, tinta 50 °C | Corpul atinge 50 °C dupa 102 s. Maximul este 50,13 °C. La finalul ciclului de 240 + 120 + 420 s ajunge la 29,98 °C. |
| Perturbatii pe A0 | Maximul creste la 51,30 °C. |
| Referinta ADC de 4,75 V sau eroare de +2 °C a senzorului | Programul afiseaza `DONE`, desi maximele sunt 47,62 °C si respectiv 48,13 °C. |
| Senzor desprins | Corpul ajunge la 63,01 °C in timp ce senzorul indica 25 °C. Incalzirea se opreste la expirarea timpului. |

Din 12 scenarii, 7 s-au incheiat cu `DONE`, 4 cu `HEAT TIME` si unul cu `COOL TIME`, conform cazurilor de test. Comanda finala a fost zero in toate cele 12 cazuri.

[Doua probe cu temperaturi impuse](teste/tests_limite.cpp) arata ca `DONE` poate aparea si dupa o mentinere de 10 s cu abatere mare sau cu o referinta constanta la racire. Validarea profilului necesita masurarea temperaturii pe montajul real.
