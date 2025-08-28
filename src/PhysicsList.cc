/*#include "PhysicsList.hh"
#include <G4EmLivermorePolarizedPhysics.hh>
#include <G4OpticalPhysics.hh>
#include <G4SystemOfUnits.hh>

PhysicsList::PhysicsList() {
    RegisterPhysics(new G4EmLivermorePolarizedPhysics());
    RegisterPhysics(new G4OpticalPhysics());
}

PhysicsList::~PhysicsList() {}

void PhysicsList::SetCuts() {
    // Use default cut values (can be tuned if needed)
    SetCutsWithDefault();
}*/


#include "PhysicsList.hh"

#include <G4EmLivermorePhysics.hh>
#include <G4SystemOfUnits.hh>

// Constructor: register only the Livermore EM physics
PhysicsList::PhysicsList()
 : G4VModularPhysicsList()
{
  RegisterPhysics(new G4EmLivermorePhysics());
}

PhysicsList::~PhysicsList() {}

// Forward construct particles to the base class
void PhysicsList::ConstructParticle() {
  G4VModularPhysicsList::ConstructParticle();
}

// Forward process construction to the base class
void PhysicsList::ConstructProcess() {
  G4VModularPhysicsList::ConstructProcess();
}

void PhysicsList::SetCuts() {
  SetCutsWithDefault();
}





// PhysicsList.cc  — diagnostic + forced removal of 'phot'
/*#include "PhysicsList.hh"

#include "G4EmLivermorePhysics.hh"
#include "G4ProcessManager.hh"
#include "G4SystemOfUnits.hh"
#include "G4ParticleTable.hh"

#include "G4Gamma.hh"
#include "G4Electron.hh"
#include "G4Positron.hh"

#include "G4LossTableManager.hh"
#include "G4UAtomicDeexcitation.hh"

#include "G4ios.hh"

PhysicsList::PhysicsList()
: G4VModularPhysicsList()
{
  defaultCutValue = 1.0*mm;
  SetVerboseLevel(1);
}

PhysicsList::~PhysicsList() {}

void PhysicsList::ConstructParticle()
{
  // let EM constructor declare particles
  G4EmLivermorePhysics em;
  em.ConstructParticle();
}

static void PrintProcessList(G4ProcessManager* pm, const G4String& who) {
  if (!pm) {
    G4cout << who << " process manager is NULL" << G4endl;
    return;
  }
  G4cout << "=== Process list for " << who << " (count=" << pm->GetProcessListLength() << ") ===" << G4endl;
  for (G4int i=0; i<pm->GetProcessListLength(); ++i) {
    G4VProcess* p = (*pm->GetProcessList())[i];
    if (p) G4cout << " [" << i << "] " << p->GetProcessName() << G4endl;
  }
  G4cout << "========================================" << G4endl;
}

void PhysicsList::ConstructProcess()
{
  AddTransportation();

  // Construct EM processes via Livermore
  G4EmLivermorePhysics emLiv;
  emLiv.ConstructProcess();

  // Optional: ensure atomic deexcitation (if used elsewhere)
  // G4UAtomicDeexcitation* atom = new G4UAtomicDeexcitation();
  // atom->SetFluo(true);
  // atom->SetAuger(true);
  // G4LossTableManager::Instance()->SetAtomDeexcitation(atom);

  // --- DIAGNOSTIC: print gamma's process list BEFORE removal ---
  G4ProcessManager* gammaPM = G4Gamma::Gamma()->GetProcessManager();
  PrintProcessList(gammaPM, "G4Gamma (BEFORE removal)");

  // Now remove the process named "phot" (photoelectric) if present.
  if (gammaPM) {
    for (G4int i = gammaPM->GetProcessListLength() - 1; i >= 0; --i) {
      G4VProcess* proc = (*gammaPM->GetProcessList())[i];
      if (!proc) continue;
      G4String pname = proc->GetProcessName();
      if (pname == "phot") {
        gammaPM->RemoveProcess(proc);
        G4cout << "Removed gamma process: " << pname << G4endl;
      }
      // If you also want to force remove Compton, uncomment:
      // if (pname == "compt") { gammaPM->RemoveProcess(proc); G4cout << "Removed gamma process: "<< pname << G4endl; }
    }
  }

  // Print list AFTER removal so you see the effect
  PrintProcessList(gammaPM, "G4Gamma (AFTER removal)");

  // --- electrons/positrons: print & remove unwanted processes (if any) ---
  G4ProcessManager* ePM = G4Electron::Electron()->GetProcessManager();
  PrintProcessList(ePM, "G4Electron (BEFORE removal)");
  if (ePM) {
    for (G4int i = ePM->GetProcessListLength() - 1; i >= 0; --i) {
      G4VProcess* proc = (*ePM->GetProcessList())[i];
      if (!proc) continue;
      G4String pname = proc->GetProcessName();
      if (pname == "msc" || pname == "eBrem") {
        ePM->RemoveProcess(proc);
        G4cout << "Removed electron process: " << pname << G4endl;
      }
    }
  }
  PrintProcessList(ePM, "G4Electron (AFTER removal)");

  G4ProcessManager* pPM = G4Positron::Positron()->GetProcessManager();
  PrintProcessList(pPM, "G4Positron (BEFORE removal)");
  if (pPM) {
    for (G4int i = pPM->GetProcessListLength() - 1; i >= 0; --i) {
      G4VProcess* proc = (*pPM->GetProcessList())[i];
      if (!proc) continue;
      G4String pname = proc->GetProcessName();
      if (pname == "msc" || pname == "eBrem" || pname == "annihil") {
        pPM->RemoveProcess(proc);
        G4cout << "Removed positron process: " << pname << G4endl;
      }
    }
  }
  PrintProcessList(pPM, "G4Positron (AFTER removal)");
}

void PhysicsList::SetCuts()
{
  SetCutsWithDefault();
  G4cout << "PhysicsList::SetCuts finished. Default cut: " << defaultCutValue/mm << " mm" << G4endl;
}*/

