#include "DetectorConstruction.hh"

#include "G4Box.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4NistManager.hh"
#include "G4SystemOfUnits.hh"
#include "G4Element.hh"
#include "G4Material.hh"

// static member definition
G4LogicalVolume* DetectorConstruction::crystalVolume = nullptr;

G4VPhysicalVolume* DetectorConstruction::Construct() {
  auto nist = G4NistManager::Instance();

  // World material
  auto worldMat = nist->FindOrBuildMaterial("G4_AIR");

  // LYSO: try NIST, else build
  G4Material* lyso = nist->FindOrBuildMaterial("G4_LYSO");
  if (!lyso) {
    auto elLu = nist->FindOrBuildElement("Lu");
    auto elSi = nist->FindOrBuildElement("Si");
    auto elO  = nist->FindOrBuildElement("O");
    lyso = new G4Material("LYSO", 7.4*g/cm3, 3);
    lyso->AddElement(elLu, 2);
    lyso->AddElement(elSi, 1);
    lyso->AddElement(elO, 5);
  }

  // Build world volume
  auto worldBox = new G4Box("World", 30*cm, 30*cm, 30*cm);
  auto worldLV  = new G4LogicalVolume(worldBox, worldMat, "WorldLV");
  auto worldPV  = new G4PVPlacement(
    nullptr,                // no rotation
    G4ThreeVector(),        // at (0,0,0)
    worldLV,                // logical volume
    "WorldPV",              // name
    nullptr,                // no mother volume
    false,                  // no boolean ops
    0                       // copy number
  );

  // Build LYSO crystal inside world
  auto crystalBox = new G4Box("Crystal", 2.5*cm, 2.5*cm, 10*cm);
  crystalVolume   = new G4LogicalVolume(crystalBox, lyso, "CrystalLV");
  new G4PVPlacement(
    nullptr,
    G4ThreeVector(),
    crystalVolume,
    "CrystalPV",
    worldLV,
    false,
    0
  );

  return worldPV;
}

G4LogicalVolume* DetectorConstruction::GetCrystalVolume() {
  return crystalVolume;
}



/*#include "DetectorConstruction.hh"

#include "G4Box.hh"
#include "G4LogicalVolume.hh"
#include "G4PVPlacement.hh"
#include "G4NistManager.hh"
#include "G4SystemOfUnits.hh"
#include "G4Element.hh"
#include "G4Material.hh"

// static member definition
G4LogicalVolume* DetectorConstruction::crystalVolume = nullptr;

G4VPhysicalVolume* DetectorConstruction::Construct() {
  auto nist = G4NistManager::Instance();

  // World material
  auto worldMat = nist->FindOrBuildMaterial("G4_AIR");

  // GAGG: Gd3Al2Ga3O12
  auto elGd = nist->FindOrBuildElement("Gd");
  auto elAl = nist->FindOrBuildElement("Al");
  auto elGa = nist->FindOrBuildElement("Ga");
  auto elO  = nist->FindOrBuildElement("O");

  G4Material* gagMaterial = new G4Material("GAGG", 6.63 * g/cm3, 4);
  gagMaterial->AddElement(elGd, 3);
  gagMaterial->AddElement(elAl, 2);
  gagMaterial->AddElement(elGa, 3);
  gagMaterial->AddElement(elO, 12);

  // Build world volume
  auto worldBox = new G4Box("World", 30*cm, 30*cm, 30*cm);
  auto worldLV  = new G4LogicalVolume(worldBox, worldMat, "WorldLV");
  auto worldPV  = new G4PVPlacement(
    nullptr,                // no rotation
    G4ThreeVector(),        // at (0,0,0)
    worldLV,                // logical volume
    "WorldPV",              // name
    nullptr,                // no mother volume
    false,                  // no boolean ops
    0                       // copy number
  );

  // Build GAGG crystal inside world
  auto crystalBox = new G4Box("Crystal", 2.5*cm, 2.5*cm, 10*cm);
  crystalVolume   = new G4LogicalVolume(crystalBox, gagMaterial, "CrystalLV");
  new G4PVPlacement(
    nullptr,
    G4ThreeVector(),
    crystalVolume,
    "CrystalPV",
    worldLV,
    false,
    0
  );

  return worldPV;
}

G4LogicalVolume* DetectorConstruction::GetCrystalVolume() {
  return crystalVolume;
}
*/




