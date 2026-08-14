# DeadlockSimulation

Eine QT-basierte Simulation von Deadlock-Erkennungs-, Vermeidungs- und Wiederherstellungsalgorithmen in nebenläufigen Systemen. Entwickelt als Studienarbeit im Bereich Betriebssysteme.

## Übersicht

Das Framework simuliert Prozesse und Ressourcen in einem System, in dem mehrere Prozesse gleichzeitig auf begrenzte Ressourcen zugreifen. Dabei können Deadlocks auftreten, die durch verschiedene Algorithmen erkannt, verhindert oder behoben werden.

Der Benutzer kann über die GUI die Anzahl der Ressourcen (CD, Printer, Plotter) einstellen und einen Algorithmus auswählen. Die Simulation läuft in einem separaten Thread und protokolliert alle Schritte im Debug-Log.

## Implementierte Algorithmen

| Index | Algorithmus | Typ |
|-------|------------|-----|
| 1 | Interruption Algorithm | Recovery (Unterbrechung) |
| 2 | Rollback Algorithm | Recovery (Rücksetzen) |
| 3 | Abort Algorithm | Recovery (Prozessabbruch) |
| 4 | Banker's Algorithm | Avoidance (Vermeidung) |
| 5 | Hold and Wait Prevention | Prevention (Vorsorge) |
| 6 | No Preemption Prevention | Prevention (Vorsorge) |
| 7 | Circular Wait Prevention | Prevention (Vorsorge) |

## Projektstruktur

```
DeadlockSimulation/
├── source/
│   ├── main.cpp                    # Einstiegspunkt
│   ├── mainwindow.h / .cpp / .ui  # GUI (Qt Widgets)
│   ├── Algorithmen/                # Algorithmen-Implementierungen
│   │   ├── DeadlockRecoveryAlgorithm.*       # Basisklasse Recovery
│   │   ├── DeadlockPreventionAlgorithmBase.* # Basisklasse Prevention
│   │   ├── abortalgorithm.*                  # Abbruch-basierte Wiederherstellung
│   │   ├── interruptionalgorithm.*           # Unterbrechungs-basierte Wiederherstellung
│   │   ├── rollbackalgorithm.*               # Rollback-basierte Wiederherstellung
│   │   ├── bankersalgorithm.*                # Bankier-Algorithmus (Vermeidung)
│   │   ├── circularwaitprevention.*          # Verhinderung zirkulären Wartens
│   │   ├── holdandwaitprevention.*           # Verhinderung Halten-und-Warten
│   │   └── nopreemptionprevention.*          # Verhinderung ohne Präemption
│   └── Objects/                   # Kernkomponenten
│       ├── process.*              # Prozess-Modell
│       ├── resource.*             # Ressourcen-Modell
│       ├── simulator.*            # Simulations-Engine
│       ├── simulatorworker.*      # Thread-Wrapper für die Simulation
│       ├── event.h                # Event für die Event-Queue
│       ├── eventqueue.h           # Prioritäts-Event-Queue
│       └── debuglogger.*          # Logging in die GUI
├── build/                         # Build-Artefakte (nicht versioniert)
└── .gitignore
```

## Bauen und Ausführen

### Voraussetzungen

- Qt 6.6+ (mit MinGW oder MSVC)
- C++17-konformer Compiler
- Qt Creator (optional, empfohlen)

### Mit Qt Creator

1. `source/DeadlockSimulation.pro` öffnen
2. Kit auswählen (z. B. `Desktop Qt 6.6.1 MinGW 64-bit`)
3. Build und Ausführung

### Von der Kommandozeile

```bash
cd source
qmake DeadlockSimulation.pro
# Windows (MinGW):
mingw32-make
# Windows (MSVC):
nmake
# Linux/macOS:
make
```

Das Binary liegt anschließend im `build/`-Verzeichnis.

## Verwendung

1. Ressourcenanzahl einstellen (CD, Printer, Plotter)
2. Algorithmus aus der Dropdown-Liste wählen
3. "Start Simulation" klicken
4. Debug-Ausgabe und Operationszeit im rechten Panel verfolgen

## Lizenz

Dieses Projekt ist als Studienarbeit entstanden. Siehe LICENSE für weitere Details.
