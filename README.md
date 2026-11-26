# Simulazione Geant4 della scoperta dell'iperone $\Omega^{-}$

Simulazione Monte Carlo in **Geant4** e analisi dati in **ROOT** della catena di decadimento del *canale d'oro* che nel 1964 portò alla scoperta della particella $\Omega^{-}$, confermando il modello statico a quark.

Progetto realizzato per il C.d.S. in Physics — Università degli Studi di Catania (A.A. 2025-2026).

## Descrizione fisica
La simulazione riproduce una camera a bolle a idrogeno liquido (`G4_lH2`) immersa in un campo magnetico uniforme di $2.0\text{ T}$ (physics list `FTFP_BERT`). Un fascio di iperoni $\Omega^{-}$ da $3.0\text{ GeV}$ viene generato al centro del volume attivo e vengono selezionati gli eventi che riproducono l'intera catena di decadimento:

$$\Omega^{-} \to \Xi^{0} + \pi^{-}, \quad \Xi^{0} \to \Lambda^{0} + \pi^{0}, \quad \Lambda^{0} \to p + \pi^{-}, \quad \pi^{0} \to \gamma\gamma \to e^{+}e^{-} + e^{+}e^{-}$$

Per ogni evento selezionato, la simulazione estrae le componenti dell'impulso $(p_x, p_y, p_z)$ dei prodotti carichi finali (2 $\pi^{-}$, 1 protone da decadimento e almeno 4 $e^{\pm}$ da conversione di fotoni) e le salva su file per la ricostruzione dello spettro di massa invariante.

## Struttura del repository
* `MyMainApplication.cc`, `CMakeLists.txt`, `g4Macro.mac` — File principale, configurazione CMake e macro di esecuzione batch.
* `src/` e `include/` — Classi Geant4 per geometria (`MyDetectorConstruction`), fascio primario (`MyPrimaryGeneratorAction`), selezione eventi e salvataggio cinematica (`MySteppingAction`, `MyEventAction`).
* `dati/` — Dataset `dati_cinematica.txt` generato in modalità batch (15.632 eventi).
* `root/` — Macro `istogramma.cpp` per la ricostruzione della massa invariante e il fit dello spettro.
* `relazione/` — Sorgente LaTeX (`main.tex`), immagini di confronto e grafico finale (`picco_massa_invariante.pdf`).

## Requisiti
* **Geant4** (testato con Geant4 11) e **CMake** ($\ge 3.16$)
* **ROOT** (CERN)
* Distribuzione **LaTeX** (opzionale, per ricompilare `relazione/main.tex`)

## Come eseguire il progetto

### 1. Compilazione ed esecuzione Geant4 (modalità batch)
```bash
mkdir build && cd build
cmake -DWITH_GEANT4_UIVIS=OFF ..
make -j4
./MyMainApplication ../g4Macro.mac
```
*(Per abilitare l'interfaccia grafica interattiva Qt, rimuovere `-DWITH_GEANT4_UIVIS=OFF` e lanciare `./MyMainApplication` senza argomenti).*

### 2. Analisi dati e fit con ROOT
```bash
cd root
root -l -q istogramma.cpp
```
La macro legge `../dati/dati_cinematica.txt`, calcola la massa invariante e salva lo spettro fittato in `../relazione/picco_massa_invariante.pdf`.

## Risultati principali
Lo spettro di massa invariante è stato fittato con una distribuzione di **Landau** sommata a un polinomio di primo grado (`landau + pol1`) per modellare il fondo combinatorio, ottenendo:

$$m(\Omega^{-}) = (1787 \pm 2)\text{ MeV}$$

La relazione in `relazione/main.tex` discute nel dettaglio il confronto visivo delle tracce con l'esperimento originale e la leggera sovrastima della massa legata alla selezione delle coppie $e^{+}e^{-}$ in presenza di Bremsstrahlung.