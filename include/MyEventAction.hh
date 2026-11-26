#ifndef MYEVENTACTION_HH
#define MYEVENTACTION_HH

#include "G4UserEventAction.hh"
#include "G4ThreeVector.hh"
#include "globals.hh"
#include <vector>

class MyEventAction : public G4UserEventAction {

	public:

	MyEventAction();
	~MyEventAction() override;	

	void BeginOfEventAction(const G4Event* evt) override;
	void EndOfEventAction(const G4Event* evt) override;

	void AddEnergyDeposit(G4double edep) {
		fEdepPerEvent += edep;
	}

    // Passiamo vettori 3D invece di scalari
    void SetOmega(G4ThreeVector p) { pOmega = p; foundOmega = true; }
    void SetProton(G4ThreeVector p) { pProton = p; foundProton = true; }
    
    void SetXi0() { foundXi0 = true; }
    void SetLambda() { foundLambda = true; }
    void SetPi0() { foundPi0 = true; }

    void AddPion(G4ThreeVector p) { pPions.push_back(p); }
    void AddElectron(G4ThreeVector p) { pElectrons.push_back(p); }

	private:

	G4double fEdepPerEvent;

    G4ThreeVector pOmega;
    G4ThreeVector pProton;
    std::vector<G4ThreeVector> pPions;
    std::vector<G4ThreeVector> pElectrons;
    
    G4bool foundOmega;
    G4bool foundProton;
    G4bool foundXi0;
    G4bool foundLambda;
    G4bool foundPi0;
};

#endif