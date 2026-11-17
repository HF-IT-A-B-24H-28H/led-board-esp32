# LED-Board ESP32

Die Übungen aus dem [LED-Board Simulator](https://github.com/HF-IT-A-B-24H-28H/led-board-simulator) auf echter Hardware: Steuere mit C/C++, Arduino und einem ESP32 den SparkFun Qwiic LED Stick mit zehn LEDs an.

## Ausgangslage

Im Simulator hast du die Abläufe in C# kennengelernt. Jetzt überträgst du dieselben Aufgaben auf den ESP32. `setup()` läuft einmal beim Start, `loop()` wird anschliessend wiederholt aufgerufen. Deinen Anwendungscode findest du in `src/main.cpp`.

Die Bibliothek ist bereits im Repository enthalten: `#include <QwiicLedStick.h>` bindet die Klasse `LED` aus `lib/led/` ein. PlatformIO koordiniert den Build und den Upload der Firmware.

## Vorbereitung

- ESP32 und SparkFun Qwiic LED Stick wie im Workshop verbinden. Benutze den Anschluss auf gleicher Höhe wie der USB-C Port.
- Den ESP32 mit einem USB-Datenkabel an den Rechner anschliessen.

## Aufgaben

### 1. Aufgabe

1. Clone dieses Repo

```
cd my-favourite-dir
git clone https://github.com/HF-IT-A-B-24H-28H/led-board-esp32
```

2. Erstelle einen Branch mit deinem Namen von diesem Repo

```
cd led-board-esp32
git branch my-name
```

3. Checke deinen Branch aus

```
git checkout my-name
```

4. Pushe deinen Branch

```
git push origin my-name
```

5. Öffne das Projekt mit Visual Studio Code

```
code .
```

### 2. Aufgabe

1. Führe das Program aus

PlatformIO: `esp32dev` -> `General` -> `Upload and Monitor`

2. Analysiere den Code in `src/main.cpp`:
    - Welche Funktionen wurden implementiert und welche Aufgaben fallen diesen Funktionen zu?
    - Wie wird das Timing des Farbwechsels geregelt?
    - Wie wird die Farbe gesteuert?
    - Welche Methoden bietet das LED-Objekt an?

### 3. Aufgabe

Ändere die Sequenz des Farbwechsels von `R-G-B-R-G-B…` auf `B-G-R-B-G-R…` (oder deine Lieblingssequenz).

## Debugging

Einzelschritt-Debugging benötigt beim ESP32 passende Hardware und eine entsprechende Konfiguration. Zudem verändert das Anhalten des Programms dessen Zeitverhalten. Für diese Übungen verwenden wir deshalb Log-Ausgaben über die serielle Schnittstelle.

`Serial.begin(115200)` initialisiert die Schnittstelle. `Serial.print(…)` und `Serial.println(…)` geben Meldungen aus, die du im seriellen Monitor siehst. Die Baudrate des Monitors muss dazu passen. In `platformio.ini` ist sie auf 115200 eingestellt.

Logging beeinflusst das Laufzeitverhalten. Gib Meldungen gezielt bei Ereignissen wie einem Farb- oder Framewechsel aus, statt in jedem Schleifendurchlauf dieselbe Meldung zu wiederholen.

### 4. Aufgabe

Gib die Farbwerte, welche den LEDs zugewiesen werden, zusätzlich auch auf dem Monitor aus (`Serial.println(…)`).

### 5. Aufgabe

Verdopple und/oder habliere die Frequenz, mit welcher die Farben wechseln.

### Animationen

Die Animation wird mit viel redundantem Code erstellt. Das macht das Ganze nicht nur wenig wartungsfreundlich, sondern auch potenziell Fehleranfällig. Wie könnte man dies optimieren?

Überlege dir dazu folgendes:

- Betrachtet man den Zustand des LED-Panels quasi als einzelnes Frame eines Films, so könnte man mit einem Array aus solchen Frames eine ganze Animation darstellen.
- Um eben diese Animation nun abzuspielen, müssen Sie nun einfach die Frames in einer geeigneten Frequenz (Framerate) abspielen.

Das Einführen von Animationen in dieser Art würde es dir erlauben, relativ schnell, beliebige Muster anzuzeigen. Diese Trennung zwischen dem "Wie", also sozusagen der "Programmmechanik" und dem "Was", also den Daten die durch die Programmmechanik verarbeitet werden (hier der Animation), nennt man [deklarative Programmierung](https://en.wikipedia.org/w/index.php?title=Declarative_programming). Diese Vorgehensweise (Programmier-Paradigma) hat erhebliche Vorteile in der Wartung der Software, wie du gleich erleben wirst.

### 6. Aufgabe

Versuche den Code so anzupassen, dass weniger gleichartiger Code vorhanden ist. Erschaffe dazu Datenstrukturen, welche dir erlauben, die Animation sogenannt deklarativ zu ändern. Sprich, der Code um die Animation abzuspielen bleibt immer der selbe, es muss lediglich die Beschreibung der Animation ersetzt werden. Gehe von einer fixen Framerate aus.

### 7. Aufgabe

Herzlchen Glückwunsch! Du bist soeben zum _Navigator_ befördert worden. Setzt dich zu jemanden der noch an den übrigen Aufgaben ist und betreibe [Pair Programming](https://en.wikipedia.org/wiki/Pair_programming)

---

## Weitere Aufgaben

### Embedded «Hello World»

Embedded-Systeme verfügen häufig weder über eine Konsole noch über ein Display. Deshalb ist das Spielen mit LEDs ein beliebtes «Hello World». Bei mehreren LEDs in einer Reihe wird oft das Scan-Light von [K.I.T.T.](https://en.wikipedia.org/wiki/KITT) aus [Knight Rider](https://en.wikipedia.org/wiki/Knight_Rider_(1982_TV_series)) nachgebaut. Ein [Video des Effekts](https://www.youtube.com/watch?v=WxE2xWZNfOc) zeigt das gesuchte Muster.

```cpp
// Logische LED1 mit Rot ansteuern:
leds.setLEDColor(1, 255, 0, 0);
```

`leds.setLEDColor(r, g, b)` setzt alle LEDs gleichzeitig. Die Variante mit vier Argumenten setzt eine einzelne LED. RGB-Werte liegen zwischen 0 und 255, `(0, 0, 0)` bedeutet aus.

### 8. Aufgabe

Wie es der Zufall so will verfügt dein Setup tatsächlich über zehn einzelne LEDs, also quasi 10 Pixel. Du hattest bisher allerdings lediglich alle LEDs gleichzeitig angesteuert. Versuche dein "Hello World" in Form des "Knight Rider Scan-Lights" zu implementieren. Verändere dafür die Datenstruktur so, dass du für jedes Frame bestimmen kannst welche Pixel ein- und welche ausgeschaltet sind.

### 9. Aufgabe

Erschaffe eine etwas komplexere Animation. Implementiere die in dargestellte Animation und teste diese. Beachte, dass nicht nur die leuchtenden LEDs sondern auch die Farben der LEDs ändern.

| Frame | LED9 | LED8 | LED7 | LED6 | LED5 | LED4 | LED3 | LED2 | LED1 | LED0 |
| ----- | ---- | ---- | ---- | ---- | ---- | ---- | ---- | ---- | ---- | ---- |
| 0     | 🔴   |      |      |      |      |      |      |      | 🔴   |      |
| 1     |      | 🟢   |      |      |      |      |      | 🟢   |      |      |
| 2     |      |      | 🔵   |      |      |      | 🔵   |      |      |      |
| 3     |      |      |      | 🔴   |      | 🔴   |      |      |      |      |
| 4     |      |      |      |      | 🟢   |      |      |      |      |      |
| 5     | 🔵   | 🔵   | 🔵   | 🔵   | 🔵   | 🔵   | 🔵   | 🔵  | 🔵   | 🔵   |
| 6     |      |      |      |      | 🔴   |      |      |      |      |      |
| 7     |      |      |      | 🟢   |      | 🟢   |      |      |      |      |
| 8     |      |      | 🔵   |      |      |      | 🔵   |      |      |      |
| 9     |      | 🔴   |      |      |      |      |      | 🔴   |      |      |
| 10    | 🟢   |      |      |      |      |      |      |      | 🟢   |      |
| 11    |      |      |      |      |      |      |      |      |      |      |

### Zeitbasen

Bisher lief alles innerhalb derselben Frequenz. Häufig finden Vorgänge jedoch in verschiedenen Abständen statt. Arduino-ESP32 verwendet FreeRTOS. Für diese Übung organisieren wir die Anwendungslogik trotzdem in einem kooperativen `loop()`, dessen Aufgaben kurz bleiben.

Eine Möglichkeit ist eine gemeinsame Zeitbasis: Bei Perioden von 20 ms und 10 ms kann ein 10-ms-Tick verwendet werden. Eine andere Möglichkeit sind unabhängige Zeitstempel mit Prüfungen auf abgelaufene Intervalle.

Im Workshop verwenden wir vorzugsweise unabhängige Zeitprüfungen mit `millis()`. Ersetze lange `delay()`-Aufrufe beim Weiterentwickeln der Animation durch solche Prüfungen. Verwende vorzeichenlose Zeitwerte und prüfe die Differenz `now - lastUpdate`, damit der Überlauf von `millis()` berücksichtigt wird. Die tatsächliche Reaktionszeit hängt davon ab, wie schnell `loop()` wieder zur jeweiligen Aufgabe zurückkehrt.

### 10. Aufgabe

Ergänze die Animation aus der 8. Aufgabe so, dass die 0. LED in jedem fünften Frame die
Farbe umschlägt: R-G-B-Aus-R-G-B-Aus.

### 11. Aufgabe

Recherchiere im Internet, welche RGB Werte du benötigst, um einen Regenbogen in 10 Stufen darzustellen. Lass auf LED0 einen Regenbogen anstelle des fixen R-G-B-Aus Musters durch wandern.

### 12. Aufgabe

Lass einen Regenbogenverlauf über alle 10 LEDs des Panels erscheinen.

### 13. Aufgabe

Lass den Regenbogen im Kreis laufen.
