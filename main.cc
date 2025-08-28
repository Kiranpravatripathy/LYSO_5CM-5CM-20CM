
#include "G4RunManager.hh"
#include "G4UImanager.hh"

#include "DetectorConstruction.hh"
#include "PrimaryGeneratorAction.hh"
#include "EventAction.hh"
#include "SteppingAction.hh"
#include "RunAction.hh"
#include "PhysicsList.hh"                // your wrapper

int main(int argc, char** argv) {
  auto runManager = new G4RunManager;

  // 1. geometry
  runManager->SetUserInitialization(new DetectorConstruction());

  // 2. physics: Livermore EM only
  runManager->SetUserInitialization(new PhysicsList());

  // 3. user actions
  auto evtAction = new EventAction();
  runManager->SetUserAction(evtAction);
  runManager->SetUserAction(new PrimaryGeneratorAction());
  runManager->SetUserAction(new SteppingAction(evtAction));
  runManager->SetUserAction(new RunAction(evtAction));

  // 4. initialize & start
  runManager->Initialize();
  G4UImanager::GetUIpointer()->ApplyCommand("/run/beamOn 100000");

  delete runManager;
  return 0;
}

