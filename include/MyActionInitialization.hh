#ifndef MYACTIONINITIALIZATION_HH
#define MYACTIONINITIALIZATION_HH

#include "G4VUserActionInitialization.hh"

class MyDetectorConstruction;

class MyActionInitialization : public G4VUserActionInitialization {

	public:
		MyActionInitialization(MyDetectorConstruction* det);
		~MyActionInitialization() override;

		void Build() const override;

	private:

		MyDetectorConstruction* fDetector;
};

#endif // MYACTIONINITIALIZATION_HH


