# Soft-Clipping
Un plugin audio de tip Soft Clipping construit folosind framework-ul JUCE 7. Acest instrument este conceput pentru a adăuga saturație armonică și controlul dinamicii semnalului audio prin aplicarea unei curbe de limitare rotunjite.
🚀 Caracteristici

    Algoritm de Saturație Soft: Utilizează o funcție trigonometrică pentru a aproxima distorsiunea analogică.

    Control Drive: Plajă de amplificare între 0 dB și 40 dB, permițând de la o colorare subtilă până la distorsiune agresivă.

    Interfață Grafică Intuitivă: Include un control rotativ (knob) customizat, optimizat pentru workflow-ul de producție audio.

    Gestionarea Stării: Suport complet pentru salvarea și încărcarea parametrilor (State Information) în format XML, asigurând consistența setărilor în DAW.

    Sincronizare UI-Processor: Implementare eficientă prin Timer și UIUpdateFlag pentru a menține interfața grafică sincronizată cu procesarea de fundal.

🛠️ Detalii Tehnice
Algoritmul de Procesare

Plugin-ul procesează fiecare eșantion audio folosind formula de clipping bazată pe arc-tangentă:
y=π2​⋅arctan(x⋅drive)

Unde:

    x este eșantionul de intrare (input sample).

    drive este factorul de amplificare calculat din valoarea în decibeli selectată pe interfață.

    y este rezultatul procesat, limitat teoretic între [−1,1].

Tehnologii utilizate

    C++17

    JUCE Framework (v7.0.12)

    Projucer pentru gestionarea proiectului și a exporturilor către IDE-uri (Visual Studio, Xcode).
