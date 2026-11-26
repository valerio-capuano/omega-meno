#include "MySteppingAction.hh"
#include "MyDetectorConstruction.hh"
#include "MyEventAction.hh"
#include "G4Step.hh"
#include "G4Track.hh"
#include "G4SystemOfUnits.hh"
#include "G4VProcess.hh"
#include "G4ThreeVector.hh"
#include "G4TrackStatus.hh" // Necessario per fStopAndKill

MySteppingAction::MySteppingAction(MyDetectorConstruction* det, MyEventAction* eventa)
: G4UserSteppingAction(),
  fDetector(det),
  fEventAction(eventa) {}

MySteppingAction::~MySteppingAction() {}

void MySteppingAction::UserSteppingAction(const G4Step* step) {

    G4VPhysicalVolume* volume = step->GetPreStepPoint()->GetTouchableHandle()->GetVolume();
    
    // Ignoriamo lo step se la particella esce dal mondo o non è nel bersaglio
    if (!volume || volume != fDetector->GetTargetPhysicalVolume()) return;
    
    G4double edep = step->GetTotalEnergyDeposit();
    if(edep > 0.0) fEventAction->AddEnergyDeposit(edep);

    G4Track* track = step->GetTrack();
    
    // ====================================================================
    // BLOCCO ANTI-LOOP: IL KILLER DELLE TRACCE
    // Se la traccia supera i 5000 passi, è in spirale infinita.
    // Usiamo fStopAndKill per distruggerla e liberare la CPU.
    // ====================================================================
    if (track->GetCurrentStepNumber() > 5000) {
        track->SetTrackStatus(fStopAndKill);
        return; // Interrompiamo l'analisi di questo step
    }
    
    // Estrazione cinematica al primo step
    if (track->GetCurrentStepNumber() == 1) {
        
        G4String name = track->GetDefinition()->GetParticleName();
        G4ThreeVector p_vec = track->GetMomentum() / CLHEP::MeV;

        if (name == "omega-") {
            fEventAction->SetOmega(p_vec);
        }
        else if (name == "proton") {
            const G4VProcess* creatorProcess = track->GetCreatorProcess();
            if (creatorProcess != nullptr && creatorProcess->GetProcessName() == "Decay") {
                fEventAction->SetProton(p_vec);
            }
        }
        else if (name == "xi0") {
            fEventAction->SetXi0();
        }
        else if (name == "lambda") {
            fEventAction->SetLambda();
        }
        else if (name == "pi0") {
            fEventAction->SetPi0();
        }
        else if (name == "pi-") {
            fEventAction->AddPion(p_vec);
        }
        else if (name == "e-" || name == "e+") {
            const G4VProcess* creatorProcess = track->GetCreatorProcess();
            if (creatorProcess != nullptr && creatorProcess->GetProcessName() == "conv") {
                fEventAction->AddElectron(p_vec);
            }
        }
    }
}