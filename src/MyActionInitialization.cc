#include "MyActionInitialization.hh"
#include "MyPrimaryGeneratorAction.hh"
#include "MyEventAction.hh"
#include "MySteppingAction.hh"


MyActionInitialization::MyActionInitialization(MyDetectorConstruction* det)
: G4VUserActionInitialization(),
	fDetector(det) { }

MyActionInitialization::~MyActionInitialization() { }

void MyActionInitialization::Build() const {
	MyPrimaryGeneratorAction* primaryAction = new MyPrimaryGeneratorAction(fDetector);
	
	SetUserAction(primaryAction);

	MyEventAction* eventAction = new MyEventAction();
	SetUserAction(eventAction);

	MySteppingAction* steppingAction = new MySteppingAction(fDetector, eventAction);
	SetUserAction(steppingAction);
}
