#ifndef MYPRIMARYGENERATORACTION_HH
#define MYPRIMARYGENERATORACTION_HH

#include "G4VUserPrimaryGeneratorAction.hh"
class G4ParticleGun;
class MyDetectorConstruction;

class MyPrimaryGeneratorAction : public G4VUserPrimaryGeneratorAction {

	public:
		MyPrimaryGeneratorAction(MyDetectorConstruction* det);
		~MyPrimaryGeneratorAction() override;

		void GeneratePrimaries(G4Event* anEvent) override;

		void SetDefault();
		void UpdatePosition();

	private:
		G4ParticleGun* fParticleGun;
		MyDetectorConstruction* fDetector;
};

#endif // MYPRIMARYGENERATORACTION_HH
