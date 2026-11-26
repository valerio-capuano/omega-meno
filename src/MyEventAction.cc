#include "MyEventAction.hh"
#include "G4SystemOfUnits.hh"
#include <iostream>
#include "G4Event.hh"
#include <fstream>

MyEventAction::MyEventAction()
: G4UserEventAction(),
  fEdepPerEvent(0.0), foundOmega(false), foundProton(false), 
  foundXi0(false), foundLambda(false), foundPi0(false) {
        
    std::ofstream outFile("dati_cinematica.txt", std::ios::trunc);
    if (outFile.is_open()) {
        outFile.seekp(0, std::ios::end);
        if (outFile.tellp() == 0) {
            outFile << "# Om_px Om_py Om_pz Pr_px Pr_py Pr_pz Pi1_px Pi1_py Pi1_pz Pi2_px Pi2_py Pi2_pz "
                    << "E1_px E1_py E1_pz E2_px E2_py E2_pz E3_px E3_py E3_pz E4_px E4_py E4_pz" << std::endl;
        }
        outFile.close();
    }
}

MyEventAction::~MyEventAction() {}

void MyEventAction::BeginOfEventAction(const G4Event* evt) {
    fEdepPerEvent = 0.0;
    
    foundOmega = false;
    foundProton = false;
    foundXi0 = false;
    foundLambda = false;
    foundPi0 = false;
    
    pPions.clear();
    pElectrons.clear();
}

void MyEventAction::EndOfEventAction(const G4Event* evt) {
    
    if (foundOmega && foundXi0 && foundLambda && foundPi0 && 
        foundProton && pPions.size() == 2 && pElectrons.size() >= 4) {
        
        std::ofstream outFile("dati_cinematica.txt", std::ios::app);
        if (outFile.is_open()) {
            
            outFile << pOmega.x() << "\t" << pOmega.y() << "\t" << pOmega.z() << "\t";
            outFile << pProton.x() << "\t" << pProton.y() << "\t" << pProton.z() << "\t";
            outFile << pPions[0].x() << "\t" << pPions[0].y() << "\t" << pPions[0].z() << "\t"
                    << pPions[1].x() << "\t" << pPions[1].y() << "\t" << pPions[1].z() << "\t";
            
            for(size_t i = 0; i < 4; i++) {
                outFile << pElectrons[i].x() << "\t" << pElectrons[i].y() << "\t" << pElectrons[i].z();
                if (i < 3) outFile << "\t"; 
            }
            
            outFile << std::endl;
            outFile.close();
        }
        
        G4cout << "-> Evento " << evt->GetEventID() << ": Canale d'oro salvato su file." << G4endl;
    }
}