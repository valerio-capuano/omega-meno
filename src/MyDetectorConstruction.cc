#include "MyDetectorConstruction.hh"
#include "G4Material.hh"
#include "G4NistManager.hh"
#include "G4RunManager.hh"
#include "G4Box.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4SystemOfUnits.hh"
#include "G4GlobalMagFieldMessenger.hh"

MyDetectorConstruction::MyDetectorConstruction()
: G4VUserDetectorConstruction(),
  fTargetPhysicalVolume(nullptr),
  fTargetMaterial(nullptr) 
{
    SetTargetMaterial("G4_lH2");
    // Riportato a dimensioni sperimentali standard
    fTargetThickness = 20.0*CLHEP::m; 
    fGunPositionX = 0.0;
}

MyDetectorConstruction::~MyDetectorConstruction() {}

void MyDetectorConstruction::SetTargetMaterial(const G4String& matName){
    G4Material* mat = G4NistManager::Instance()->FindOrBuildMaterial(matName);

    if(mat == nullptr) {
        G4cerr << " === ERROR unknown material name === "<< G4endl;
        exit(-1);
    }
    fTargetMaterial = mat;
    G4RunManager::GetRunManager()->PhysicsHasBeenModified();
}

void MyDetectorConstruction::SetTargetThickness(G4double thickness) {
    fTargetThickness = thickness;
    G4RunManager::GetRunManager()->ReinitializeGeometry();
}

G4VPhysicalVolume* MyDetectorConstruction::Construct() {
    G4ThreeVector fieldValue = G4ThreeVector(0.0, 0.0, 2.0*CLHEP::tesla);
    G4GlobalMagFieldMessenger* magFieldMessenger = new G4GlobalMagFieldMessenger(fieldValue);
    magFieldMessenger->SetVerboseLevel(1);

    G4cout << " === Calling MyDetectorConstruction::Construct() === " << G4endl;

    G4Material* matWorld = G4NistManager::Instance()->FindOrBuildMaterial("G4_Galactic");

    G4double targetXSize = fTargetThickness;
    G4double targetYZSize = 1.25*fTargetThickness;

    G4double worldXSize = 1.1*targetXSize;
    G4double worldYZSize = 1.1*targetYZSize;

    fGunPositionX = -0.25*(targetXSize + worldXSize);

    // Costruzione del volume Mondo
    G4Box* worldSolid = new G4Box("solid-world", 0.5*worldXSize, 0.5*worldYZSize, 0.5*worldYZSize);
    G4LogicalVolume* worldLogical = new G4LogicalVolume(worldSolid, matWorld, "logic-world");
    G4VPhysicalVolume* worldPhysical = new G4PVPlacement(nullptr, G4ThreeVector(0.0, 0.0, 0.0), worldLogical, "phys-world", nullptr, false, 0);

    // Costruzione del volume Bersaglio
    G4Box* targetSolid = new G4Box("solid-target", 0.5*targetXSize, 0.5*targetYZSize, 0.5*targetYZSize);
    G4LogicalVolume* targetLogical = new G4LogicalVolume(targetSolid, fTargetMaterial, "logic-target");
    G4VPhysicalVolume* targetPhysical = new G4PVPlacement(nullptr, G4ThreeVector(0.0, 0.0, 0.0), targetLogical, "phys-target", worldLogical, false, 0);

    fTargetPhysicalVolume = targetPhysical;
    return worldPhysical;
}