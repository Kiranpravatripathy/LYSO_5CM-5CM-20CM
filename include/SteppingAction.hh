#pragma once
#include "G4UserSteppingAction.hh"
class EventAction;

class SteppingAction : public G4UserSteppingAction {
public:
  explicit SteppingAction(EventAction* evtAct);
  ~SteppingAction() override = default;

  void UserSteppingAction(const G4Step* step) override;

private:
  EventAction* fEventAction;
};




// SteppingAction.hh
/*#ifndef STEPPINGACTION_HH
#define STEPPINGACTION_HH

#include "G4UserSteppingAction.hh"
#include "globals.hh"
#include "G4THitsMap.hh"
#include <map>
#include <string>

class EventAction;

class SteppingAction : public G4UserSteppingAction {
public:
  SteppingAction(EventAction* evt);
  ~SteppingAction() override;

  void UserSteppingAction(const G4Step* step) override;

private:
  EventAction* fEventAction;

  // Diagnostics
  int fStepCount;
  const int PRINT_STEPS = 200;      // how many steps to print (first N)
  const int PRINT_EVENTS = 5;       // how many events to print fully
  std::map<std::string, double> fProcessEdepTally; // energy deposit per process (current event)
  double fEventEdep;                // total edep in this event
  double fEventEscapedEnergy;       // energy carried out of scoring volume in this event

  void PrintStepInfo(const G4Step* step, G4int evtNo);
  void FinishStepDiagnostics(G4int evtNo);
};

#endif*/

