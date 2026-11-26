#ifndef MYDETECTORCONSTRUCTION_HH
#define MYDETECTORCONSTRUCTION_HH

#include "G4VUserDetectorConstruction.hh"
#include "G4Material.hh"

class MyDetectorConstruction : public G4VUserDetectorConstruction {

	public:
		MyDetectorConstruction();
		~MyDetectorConstruction() override;

		G4VPhysicalVolume* Construct() override;
		
		const G4VPhysicalVolume* GetTargetPhysicalVolume() const {
			return fTargetPhysicalVolume;
		}

		const G4Material* GetTargetMaterial() const {
			return fTargetMaterial;
		}

		void SetTargetMaterial(const G4String& matName);

		G4double GetTargetThickness() const {
			return fTargetThickness;
		}

		void SetTargetThickness(G4double thickness);
		G4double GetGunPositionX() {return fGunPositionX;}


	private:

		G4VPhysicalVolume* fTargetPhysicalVolume;
		G4Material* fTargetMaterial;

		G4double fTargetThickness;

		G4double fGunPositionX;


};

#endif //MYDETECTORCONSTRUCTION_HH
