# Verificari locale

Din folderul `proiect/tinkered`:

```text
python verification_tools/audit_schematic.py
g++ -std=c++17 -Iverification_tools/stubs verification_tools/verify_firmware.cpp -o host_check
./host_check
```

Auditul compara conexiunile schemei cu partitia conductiva de referinta a cablarii 3D. Harness-ul C++ foloseste intrari/iesiri Arduino simulate prin stub-uri: nu este un simulator AVR si nu valideaza comportamentul termic sau montajul fizic.
