#include <iostream>
#include "globals.hh"
#include "G4RunManagerFactory.hh"
#include "MyDetectorConstruction.hh"
#include "G4PhysListFactory.hh"
#include "MyActionInitialization.hh"
#include "G4UImanager.hh"
#include "G4UIExecutive.hh"
#include "G4VisExecutive.hh"

int main(int argc, char** argv)
{
    G4String macrofile = "";
    G4UIExecutive* ui = nullptr;

    if(argc == 1) {
        ui = new G4UIExecutive(argc, argv);
    } else {
        macrofile = argv[1];
    }

    auto runManager = G4RunManagerFactory::CreateRunManager(G4RunManagerType::Serial);

    MyDetectorConstruction* detector = new MyDetectorConstruction();
    runManager->SetUserInitialization(detector);    

    G4PhysListFactory physListFactory;
    physListFactory.SetVerbose(0);
    G4VModularPhysicsList* physList = physListFactory.GetReferencePhysList("FTFP_BERT");
    runManager->SetUserInitialization(physList);

    MyActionInitialization* action = new MyActionInitialization(detector);
    runManager->SetUserInitialization(action);

    G4VisManager* visManager = new G4VisExecutive();
    visManager->Initialize();

    G4UImanager* UI = G4UImanager::GetUIpointer();
    
    if( ui == nullptr ) {
        // Modalità Batch
        G4String command = "/control/execute ";
        UI->ApplyCommand(command + macrofile);
        G4cerr << " === batch execution === " << G4endl;
    }
    else {
        // Modalità Interattiva (Grafica)
        UI->ApplyCommand("/control/execute vis.mac");
        ui->SessionStart();
        G4cerr << " === ui-session execution === " << G4endl;
        delete ui;
    }

    delete visManager;
    delete runManager;

    return 0;
}