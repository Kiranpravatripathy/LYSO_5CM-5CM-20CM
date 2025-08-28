#pragma once
#include "G4UserRunAction.hh"

class EventAction;

class RunAction : public G4UserRunAction {
public:
  explicit RunAction(EventAction* evtAct);
  ~RunAction() override = default;

  void BeginOfRunAction(const G4Run*) override;
  void EndOfRunAction  (const G4Run*) override;

private:
  EventAction* fEventAction;
};
