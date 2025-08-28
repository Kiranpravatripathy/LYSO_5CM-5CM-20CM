/*#include "SteppingAction.hh"
#include "EventAction.hh"
#include "DetectorConstruction.hh"

#include "G4Step.hh"
#include "G4SystemOfUnits.hh"
#include <cmath>

SteppingAction::SteppingAction(EventAction* evtAct)
 : fEventAction(evtAct)
{}

void SteppingAction::UserSteppingAction(const G4Step* step) {
  double edep = step->GetTotalEnergyDeposit();
  if (edep == 0) return;

  auto prePoint = step->GetPreStepPoint();
  auto logVol   = prePoint->GetTouchableHandle()->GetVolume()->GetLogicalVolume();
  if (logVol != DetectorConstruction::GetCrystalVolume()) return;

  auto pos  = prePoint->GetPosition();

  // ✅ Depth: front face at z = -5 cm
  double z_mm = (pos.z() + 5*cm) / mm;

  // ✅ Radial distance from center
  double r_mm = std::hypot(pos.x(), pos.y()) / mm;

  fEventAction->RecordStep(z_mm, r_mm, edep);
}
*/



#include "SteppingAction.hh"
#include "EventAction.hh"
#include "DetectorConstruction.hh"

#include "G4Step.hh"
#include "G4StepPoint.hh"       // to get PostStepPoint
#include "G4VProcess.hh"        // for GetProcessName()
#include "G4SystemOfUnits.hh"
#include <cmath>

SteppingAction::SteppingAction(EventAction* evtAct)
 : fEventAction(evtAct)
{}

void SteppingAction::UserSteppingAction(const G4Step* step)
{
  double edep = step->GetTotalEnergyDeposit();
  if(edep == 0) return;

  auto pre = step->GetPreStepPoint();
  if(pre->GetTouchableHandle()
         ->GetVolume()
         ->GetLogicalVolume() 
         != DetectorConstruction::GetCrystalVolume()) 
    return;

  double z_mm = (pre->GetPosition().z() + 5*cm)/mm;
  double r_mm = std::hypot(pre->GetPosition().x(),
                            pre->GetPosition().y())/mm;

  // grab the name of the process that caused this step’s deposition
  const G4String& procName = 
    step->GetPostStepPoint()
        ->GetProcessDefinedStep()
        ->GetProcessName();
        
  //std::cout<<"Process name is "<<procName<<std::endl;     

  fEventAction->RecordStep(z_mm, r_mm, edep, procName);
}

/*
#include "SteppingAction.hh"
#include "EventAction.hh"

#include "G4Step.hh"
#include "G4StepPoint.hh"
#include "G4VProcess.hh"
#include "G4Electron.hh"
#include "G4SystemOfUnits.hh"
#include "G4String.hh"

SteppingAction::SteppingAction(EventAction* eventAction)
 : G4UserSteppingAction(),
   fEventAction(eventAction)
{}

void SteppingAction::UserSteppingAction(const G4Step* step)
{
  // Pre‐ and post‐step points
  const G4StepPoint* pre  = step->GetPreStepPoint();
  const G4StepPoint* post = step->GetPostStepPoint();

  // Step‐defining process
  const G4VProcess* proc = post->GetProcessDefinedStep();
  G4String raw = proc ? proc->GetProcessName() : "";

  // 1) Photoelectric: record all local edep
  if (raw == "phot") {
    G4double edep = step->GetTotalEnergyDeposit();
    G4double z_mm = pre->GetPosition().z()    / mm;
    G4double r_mm = pre->GetPosition().perp() / mm;
    fEventAction->RecordStep(z_mm, r_mm, edep, "Photoelectric");
    return;
  }

  // 2) Compton: record photon energy loss ΔE = E_pre − E_post
  if (raw == "compt") {
    const G4StepPoint* prePt  = step->GetPreStepPoint();
    G4double e_pre  = prePt->GetKineticEnergy();
    G4double e_post = post->GetKineticEnergy();
    G4double edep   = e_pre - e_post;

    G4double z_mm = prePt->GetPosition().z()    / mm;
    G4double r_mm = prePt->GetPosition().perp() / mm;
    fEventAction->RecordStep(z_mm, r_mm, edep, "Compton");
    return;
  }

  // 3) Ionisation: any continuous energy deposit by an electron
  auto track = step->GetTrack();
  if (track->GetDefinition() == G4Electron::ElectronDefinition()) {
    G4double edep = step->GetTotalEnergyDeposit();
    if (edep > 0) {
      G4double z_mm = pre->GetPosition().z()    / mm;
      G4double r_mm = pre->GetPosition().perp() / mm;
      fEventAction->RecordStep(z_mm, r_mm, edep, "Ionisation");
    }
  }

  // all other processes are ignored
}
*/



// SteppingAction.cc
/*#include "SteppingAction.hh"
#include "EventAction.hh"

#include "G4Step.hh"
#include "G4Track.hh"
#include "G4StepPoint.hh"
#include "G4VPhysicalVolume.hh"
#include "G4TouchableHandle.hh"
#include "G4SystemOfUnits.hh"
#include "G4UnitsTable.hh"
#include "G4VProcess.hh"
#include "G4RunManager.hh"
#include "G4Event.hh"
#include "G4ThreeVector.hh"
#include "G4ios.hh"

#include <fstream>
#include <iomanip>

SteppingAction::SteppingAction(EventAction* evt)
 : G4UserSteppingAction(),
   fEventAction(evt),
   fStepCount(0),
   fEventEdep(0.0),
   fEventEscapedEnergy(0.0)
{
  // nothing
}

SteppingAction::~SteppingAction() = default;

void SteppingAction::UserSteppingAction(const G4Step* step)
{
  auto runMgr = G4RunManager::GetRunManager();
  G4int evtNo = runMgr ? runMgr->GetCurrentEvent()->GetEventID() : -1;

  // Per-step numbers
  const G4StepPoint* pre = step->GetPreStepPoint();
  const G4StepPoint* post = step->GetPostStepPoint();

  G4double edep = step->GetTotalEnergyDeposit();          // energy deposited this step (in MeV)
  G4double stepLength = step->GetStepLength();
  G4double kineticBefore = pre->GetKineticEnergy();
  G4double kineticAfter  = post->GetKineticEnergy();

  const G4VProcess* proc = post->GetProcessDefinedStep();
  std::string procName = proc ? proc->GetProcessName() : "Unknown";

  // Volume names
  G4VPhysicalVolume* pvPre = pre->GetPhysicalVolume();
  G4VPhysicalVolume* pvPost = post->GetPhysicalVolume();
  std::string volPre = pvPre ? pvPre->GetName() : "NULL";
  std::string volPost = pvPost ? pvPost->GetName() : "NULL";

  // Track and particle info
  const G4Track* track = step->GetTrack();
  std::string particleName = track->GetDefinition()->GetParticleName();
  G4double trackEnergy = track->GetKineticEnergy(); // after step

  // Sum edep per-process for this event
  if (edep > 0.0) {
    fProcessEdepTally[procName] += edep;
    fEventEdep += edep;
  }

  // If a track is leaving the scoring volume (post-step volume NULL or world), consider its kinetic energy as escaped
  // Here we mark escape when volPost == "NULL" or volPost != volPre (leaving a sensitive volume of interest).
  // Adjust logic if you have specific scoring volume names.
  if (volPost == "NULL") {
    // whole track left world; energy carried away
    // energy carried = kinetic energy at post-step
    fEventEscapedEnergy += kineticAfter;
  } else if (volPre != volPost) {
    // crossing boundary — if particle leaves a sensitive volume into another, energy may escape that volume
    // We'll conservatively add kineticAfter as carried across boundary
    fEventEscapedEnergy += kineticAfter;
  }

  // Print first few steps/events to inspect
  if (evtNo < PRINT_EVENTS && fStepCount < PRINT_STEPS) {
    PrintStepInfo(step, evtNo);
  }
  fStepCount++;

  // If this is the last step of a track, you might want to print something
  if (track->GetTrackStatus() == fStopAndKill) {
    // track stopped, we could log if desired
  }

  // If this is the last step of the event: Geant4 doesn't explicitly call here for end of event.
  // We'll detect event change by checking runManager's eventID vs stored state via EventAction (see below).
  // For simplicity, use EventAction to flush per-event tallies (EventAction should call a method).
  // But if you don't have that, you can detect by resetting when event ID increments: omitted for brevity.
}

// Helper to print a step nicely
void SteppingAction::PrintStepInfo(const G4Step* step, G4int evtNo)
{
  const G4StepPoint* pre = step->GetPreStepPoint();
  const G4StepPoint* post = step->GetPostStepPoint();
  const G4Track* track = step->GetTrack();
  const G4VProcess* proc = post->GetProcessDefinedStep();
  std::string procName = proc ? proc->GetProcessName() : "Unknown";
  G4VPhysicalVolume* pvPre = pre->GetPhysicalVolume();
  G4VPhysicalVolume* pvPost = post->GetPhysicalVolume();
  std::string volPre = pvPre ? pvPre->GetName() : "NULL";
  std::string volPost = pvPost ? pvPost->GetName() : "NULL";

  G4cout << std::fixed << std::setprecision(6);
  G4cout << "EVT " << evtNo
         << "  STEP " << fStepCount
         << "  Part: " << track->GetDefinition()->GetParticleName()
         << "  Ekin(before)=" << G4BestUnit(pre->GetKineticEnergy(), "Energy")
         << "  Ekin(after)=" << G4BestUnit(post->GetKineticEnergy(), "Energy")
         << "  edep=" << G4BestUnit(step->GetTotalEnergyDeposit(), "Energy")
         << "  proc=" << procName
         << "  volPre=" << volPre << " volPost=" << volPost
         << "  stepLength=" << G4BestUnit(step->GetStepLength(), "Length")
         << G4endl;
}

// Optional: If you want to finish per-event summarizing, call this from EventAction::EndOfEventAction
void SteppingAction::FinishStepDiagnostics(G4int evtNo)
{
  // Append summary to file
  std::ofstream fout("step_diagnostic.txt", std::ios::app);
  fout << "=== Event " << evtNo << " SUMMARY ===\n";
  fout << "Total Edep in event: " << G4BestUnit(fEventEdep, "Energy") << "\n";
  fout << "Total Escaped Kinetic Energy: " << G4BestUnit(fEventEscapedEnergy, "Energy") << "\n";
  fout << "Per-process edep (MeV):\n";
  for (const auto& kv : fProcessEdepTally) {
    fout << "  " << kv.first << " : " << kv.second/MeV << " [MeV]\n";
  }
  fout << "----------------------------------------\n";
  fout.close();

  // Reset per-event tallies
  fProcessEdepTally.clear();
  fEventEdep = 0.0;
  fEventEscapedEnergy = 0.0;
}
*/


