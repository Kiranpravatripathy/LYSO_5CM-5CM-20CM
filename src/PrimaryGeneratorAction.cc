#include "PrimaryGeneratorAction.hh"
#include "G4ParticleTable.hh"
#include "G4SystemOfUnits.hh"
#include "G4UnitsTable.hh"
#include "G4ThreeVector.hh"
#include "G4Event.hh"
#include "G4ios.hh"


PrimaryGeneratorAction::PrimaryGeneratorAction() {
// Single-particle gun
fGun = new G4ParticleGun(1);


// Use a gamma (photon)
auto particle = G4ParticleTable::GetParticleTable()->FindParticle("gamma");
fGun->SetParticleDefinition(particle);


// *** Set photon energy to 511 keV ***
fGun->SetParticleEnergy(511 * keV);


// Geometry assumption:
// Crystal centered at origin with beam entering from the -Z face and travelling +Z
// Adjust these if your crystal depth/placement differs.
fGun->SetParticlePosition(G4ThreeVector(0., 0., -5 * cm));
fGun->SetParticleMomentumDirection(G4ThreeVector(0., 0., 1.));


// Helpful runtime print so you can confirm the setup in the terminal
G4cout << "[PrimaryGenerator] Particle: " << particle->GetParticleName()
<< ", Energy: " << G4BestUnit(fGun->GetParticleEnergy(), "Energy")
<< ", Position: " << fGun->GetParticlePosition() / cm << " cm"
<< ", Direction: (" << fGun->GetParticleMomentumDirection().x()
<< ", " << fGun->GetParticleMomentumDirection().y()
<< ", " << fGun->GetParticleMomentumDirection().z() << ")"
<< G4endl;
}


void PrimaryGeneratorAction::GeneratePrimaries(G4Event* event) {
fGun->GeneratePrimaryVertex(event);
}
