# Algorithmen-Benchmark

Dieses Projekt implementiert und vergleicht die Laufzeiten verschiedener Sortieralgorithmen in C.

## Implementierte Algorithmen

*   ShellSort
*   HeapSort
*   InsertionSort
*   MergeSort
*   QuickSort (normal, randomisiert und Median-of-Three)

## Bauen und Ausführen

Das Projekt verwendet CMake zum Bauen. Führen Sie die folgenden Befehle im Stammverzeichnis des Projekts aus:

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

Dadurch wird eine ausführbare Datei mit dem Namen `algorithmen` (oder `algorithmen.exe` unter Windows) im `build`-Verzeichnis erstellt.

Führen Sie das Programm aus, um den Benchmark zu starten:

```bash
./algorithmen
```

Das Programm führt die folgenden Schritte aus:

1.  Erstellt eine Datei mit dem Namen `zahlen.txt`, die 500.000 Zufallszahlen enthält.
2.  Liest die Zahlen aus der Datei.
3.  Führt jeden Sortieralgorithmus für die Daten aus und misst die Ausführungszeit.
4.  Gibt eine Tabelle mit den Ausführungszeiten und der Komplexität der einzelnen Algorithmen aus.
5.  Die sortierten Listen werden in `quicksort.txt`, `medianQuicksort.txt` und `randomizedQuicksort.txt` gespeichert.

## Mitwirken

Pull-Requests sind willkommen. Für größere Änderungen öffnen Sie bitte zuerst ein Issue, um zu besprechen, was Sie ändern möchten.
