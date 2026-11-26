#include "MyPrimaryGeneratorAction.hh"
#include "G4ParticleGun.hh"
#include "MyDetectorConstruction.hh"
#include "G4Event.hh"
#include "G4OmegaMinus.hh"

MyPrimaryGeneratorAction::MyPrimaryGeneratorAction(MyDetectorConstruction* det)
: G4VUserPrimaryGeneratorAction(),
  fParticleGun(nullptr),
  fDetector(det) {
    G4int nParticle = 1;
    fParticleGun = new G4ParticleGun(nParticle);
    SetDefault();
}

MyPrimaryGeneratorAction::~MyPrimaryGeneratorAction() {
    delete fParticleGun;
}

void MyPrimaryGeneratorAction::GeneratePrimaries(G4Event* anEvent){
    UpdatePosition();
    fParticleGun->GeneratePrimaryVertex(anEvent);
}

void MyPrimaryGeneratorAction::SetDefault(){
    fParticleGun->SetParticleDefinition(G4OmegaMinus::Definition());
    fParticleGun->SetParticleEnergy(3.0*CLHEP::GeV);
    fParticleGun->SetParticleMomentumDirection(G4ThreeVector(1.0, 0.0, 0.0));
    UpdatePosition();
}

void MyPrimaryGeneratorAction::UpdatePosition(){
    fParticleGun->SetParticlePosition(G4ThreeVector(0.0*CLHEP::cm, 0.0*CLHEP::cm, 0.0*CLHEP::cm));
}