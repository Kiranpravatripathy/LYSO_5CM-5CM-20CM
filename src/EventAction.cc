/*#include "EventAction.hh"
#include "G4SystemOfUnits.hh"

EventAction::EventAction()
{
  fDepth.resize(depthBinsN, 0.0);
  fRadial.resize(radialBinsN, 0.0);
  fDepthCumulative.resize(depthBinsN, 0.0);
  fRadialCumulative.resize(radialBinsN, 0.0);
}

EventAction::~EventAction() {}

void EventAction::BeginOfEventAction(const G4Event*) {
  std::fill(fDepth.begin(), fDepth.end(), 0.0);
  std::fill(fRadial.begin(), fRadial.end(), 0.0);
}

void EventAction::EndOfEventAction(const G4Event*) {
  for (int i = 0; i < depthBinsN; ++i)
    fDepthCumulative[i] += fDepth[i];

  for (int i = 0; i < radialBinsN; ++i)
    fRadialCumulative[i] += fRadial[i];
}

void EventAction::RecordStep(double z_mm, double r_mm, double edep) {
  int zBin = static_cast<int>(z_mm / binSize_mm);
  if (zBin >= 0 && zBin < depthBinsN)
    fDepth[zBin] += edep;

  int rBin = static_cast<int>(r_mm / binSize_mm);
  if (rBin >= 0 && rBin < radialBinsN)
    fRadial[rBin] += edep;
}

void EventAction::ResetCumulative() {
  std::fill(fDepthCumulative.begin(), fDepthCumulative.end(), 0.0);
  std::fill(fRadialCumulative.begin(), fRadialCumulative.end(), 0.0);
}

const std::vector<double>& EventAction::GetCumulativeDepth() const {
  return fDepthCumulative;
}

const std::vector<double>& EventAction::GetCumulativeRadial() const {
  return fRadialCumulative;
}*/


#include "EventAction.hh"
#include "G4SystemOfUnits.hh"
#include "G4Step.hh"
#include "G4String.hh"

// define the 5 process-names
const std::array<G4String, EventAction::nProcesses> 
  EventAction::procNames = {
    "phot",    // Photoelectric
    "compt",   // Compton
    "eIoni",   // Ionisation
    "msc",     // MultipleScattering
    "other"    // everything else
};

EventAction::EventAction()
 : fDepth(depthBinsN,0.0),
   fRadial(radialBinsN,0.0),
   fDepthCumulative(depthBinsN,0.0),
   fRadialCumulative(radialBinsN,0.0),
   fDepthByProc(depthBinsN, std::vector<double>(nProcesses,0.0)),
   fRadialByProc(radialBinsN, std::vector<double>(nProcesses,0.0)),
   fDepthByProcCumulative(depthBinsN, std::vector<double>(nProcesses,0.0)),
   fRadialByProcCumulative(radialBinsN, std::vector<double>(nProcesses,0.0))
{}

EventAction::~EventAction() {}

void EventAction::BeginOfEventAction(const G4Event*)
{
  std::fill(fDepth.begin(),  fDepth.end(),  0.0);
  std::fill(fRadial.begin(), fRadial.end(), 0.0);
  for(auto& row : fDepthByProc)   std::fill(row.begin(), row.end(), 0.0);
  for(auto& row : fRadialByProc)  std::fill(row.begin(), row.end(), 0.0);
}

void EventAction::EndOfEventAction(const G4Event*)
{
  for(int i=0; i<depthBinsN; ++i){
    fDepthCumulative[i] += fDepth[i];
    for(int p=0; p<nProcesses; ++p)
      fDepthByProcCumulative[i][p] += fDepthByProc[i][p];
  }
  for(int i=0; i<radialBinsN; ++i){
    fRadialCumulative[i] += fRadial[i];
    for(int p=0; p<nProcesses; ++p)
      fRadialByProcCumulative[i][p] += fRadialByProc[i][p];
  }
}

void EventAction::RecordStep(double z_mm,
                             double r_mm,
                             double edep,
                             const G4String& procName)
{
  int zi = static_cast<int>(z_mm/binSize_mm);
  if(zi>=0 && zi<depthBinsN){
    fDepth[zi] += edep;
    fDepthByProc[zi][ ProcIndex(procName) ] += edep;
  }
  int ri = static_cast<int>(r_mm/binSize_mm);
  if(ri>=0 && ri<radialBinsN){
    fRadial[ri] += edep;
    fRadialByProc[ri][ ProcIndex(procName) ] += edep;
  }
}

void EventAction::ResetCumulative()
{
  std::fill(fDepthCumulative.begin(),  fDepthCumulative.end(),  0.0);
  std::fill(fRadialCumulative.begin(), fRadialCumulative.end(), 0.0);
  for(auto& row : fDepthByProcCumulative)  std::fill(row.begin(), row.end(), 0.0);
  for(auto& row : fRadialByProcCumulative) std::fill(row.begin(), row.end(), 0.0);
}

const std::vector<double>& EventAction::GetCumulativeDepth()  const { return fDepthCumulative; }
const std::vector<double>& EventAction::GetCumulativeRadial() const { return fRadialCumulative; }
const std::vector<std::vector<double>>& EventAction::GetCumulativeDepthByProc()  const { return fDepthByProcCumulative; }
const std::vector<std::vector<double>>& EventAction::GetCumulativeRadialByProc() const { return fRadialByProcCumulative; }

int EventAction::ProcIndex(const G4String& name) const
{
  for(int i=0; i<nProcesses-1; ++i){
    if(name == procNames[i]) return i;
  }
  return nProcesses-1;  // “other”
}

