#include "G4RunManager.hh"
#include "G4UImanager.hh"
#include "QGSP_BERT.hh"

#include "DetectorConstruction.hh"
#include "PrimaryGeneratorAction.hh"
#include "EventAction.hh"
#include "SteppingAction.hh"
#include "RunAction.hh"

int main(int argc, char** argv) {
  auto runManager = new G4RunManager;

  runManager->SetUserInitialization(new DetectorConstruction);
  runManager->SetUserInitialization(new QGSP_BERT);

  auto evtAction = new EventAction;
  runManager->SetUserAction(evtAction);
  runManager->SetUserAction(new PrimaryGeneratorAction);
  runManager->SetUserAction(new SteppingAction(evtAction));
  runManager->SetUserAction(new RunAction(evtAction));

  runManager->Initialize();
  G4UImanager::GetUIpointer()->ApplyCommand("/run/beamOn 100000");

  delete runManager;
  return 0;
}

