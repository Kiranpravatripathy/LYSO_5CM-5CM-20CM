#pragma once
#include "G4VUserDetectorConstruction.hh"
#include "G4LogicalVolume.hh"

class DetectorConstruction : public G4VUserDetectorConstruction {
public:
  G4VPhysicalVolume* Construct() override;
  static G4LogicalVolume* GetCrystalVolume();
private:
  static G4LogicalVolume* crystalVolume;
};


