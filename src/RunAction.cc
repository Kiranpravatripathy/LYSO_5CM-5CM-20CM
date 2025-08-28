/*#include "RunAction.hh"
#include "EventAction.hh"
#include "G4RunManager.hh"
#include "G4Run.hh"
#include "G4SystemOfUnits.hh"
#include <fstream>

RunAction::RunAction(EventAction* evtAct)
 : fEventAction(evtAct)
{}

void RunAction::BeginOfRunAction(const G4Run*) {
  fEventAction->ResetCumulative();
}

void RunAction::EndOfRunAction(const G4Run*) {
  const auto& depth_cum  = fEventAction->GetCumulativeDepth();
  const auto& radial_cum = fEventAction->GetCumulativeRadial();

  int nEvents = G4RunManager::GetRunManager()
                  ->GetCurrentRun()
                  ->GetNumberOfEventToBeProcessed();

  std::ofstream dInd("depth_individual.txt");
  std::ofstream dCum("depth_cumulative.txt");
  std::ofstream rInd("radial_individual.txt");
  std::ofstream rCum("radial_cumulative.txt");

  double dSum = 0.0, rSum = 0.0;

  for (int i = 0; i < EventAction::depthBinsN; ++i) {
    double z    = i * EventAction::binSize_mm;
    double avg  = depth_cum[i] / nEvents / keV;
    dSum += avg;
    dInd << z << " " << avg << "\n";
    dCum << z << " " << dSum << "\n";
  }

  for (int i = 0; i < EventAction::radialBinsN; ++i) {
    double r    = i * EventAction::binSize_mm;
    double avg  = radial_cum[i] / nEvents / keV;
    rSum += avg;
    rInd << r << " " << avg << "\n";
    rCum << r << " " << rSum << "\n";
  }
}
*/


/*#include "RunAction.hh"
#include "EventAction.hh"
#include "G4RunManager.hh"
#include "G4Run.hh"
#include "G4SystemOfUnits.hh"
#include <fstream>

RunAction::RunAction(EventAction* evtAct)
 : fEventAction(evtAct)
{}

void RunAction::BeginOfRunAction(const G4Run*)
{
  fEventAction->ResetCumulative();
}

void RunAction::EndOfRunAction(const G4Run*)
{
  const auto& dProc = fEventAction->GetCumulativeDepthByProc();
  const auto& rProc = fEventAction->GetCumulativeRadialByProc();

  int nEvents = G4RunManager::GetRunManager()
                 ->GetCurrentRun()
                 ->GetNumberOfEventToBeProcessed();

  std::ofstream depthOut("depth_byProcess.txt");
  std::ofstream radialOut("radial_byProcess.txt");

  //----------------------------------------------------------------
  // Column mapping for BOTH files:
  // 1:z(mm) 
  // 2:Photoelectric(keV) 
  // 3:Compton(keV) 
  // 4:Ionisation(keV) 
  // 5:MultipleScattering(keV) 
  // 6:Other(keV) 
  // 7:Total(keV) 
  // 8:Cumulative(keV)
  //----------------------------------------------------------------
  depthOut << "# 1:z(mm)  2:Photoelectric(keV)  3:Compton(keV)  "
              "4:Ionisation(keV)  5:MultipleScattering(keV)  "
              "6:Other(keV)  7:Total(keV)  8:Cumulative(keV)\n";

  radialOut << "# 1:r(mm)  2:Photoelectric(keV)  3:Compton(keV)  "
               "4:Ionisation(keV)  5:MultipleScattering(keV)  "
               "6:Other(keV)  7:Total(keV)  8:Cumulative(keV)\n";
  //----------------------------------------------------------------

  double cumDepthTotal  = 0.0;
  double cumRadialTotal = 0.0;

  // Depth profile
  for(int i = 0; i < EventAction::depthBinsN; ++i) {
    double z      = i * EventAction::binSize_mm;
    double binTot = 0.0;
    std::array<double, EventAction::nProcesses> avgProc;
    for(int p = 0; p < EventAction::nProcesses; ++p) {
      avgProc[p] = dProc[i][p] / nEvents / keV;
      binTot    += avgProc[p];
    }
    cumDepthTotal += binTot;

    depthOut << z;
    for(auto v : avgProc) depthOut << " " << v;
    depthOut << " " << binTot << " " << cumDepthTotal << "\n";
  }

  // Radial profile
  for(int i = 0; i < EventAction::radialBinsN; ++i) {
    double r      = i * EventAction::binSize_mm;
    double binTot = 0.0;
    std::array<double, EventAction::nProcesses> avgProc;
    for(int p = 0; p < EventAction::nProcesses; ++p) {
      avgProc[p] = rProc[i][p] / nEvents / keV;
      binTot    += avgProc[p];
    }
    cumRadialTotal += binTot;

    radialOut << r;
    for(auto v : avgProc) radialOut << " " << v;
    radialOut << " " << binTot << " " << cumRadialTotal << "\n";
  }
}*/

#include "RunAction.hh"
#include "EventAction.hh"
#include "G4RunManager.hh"
#include "G4Run.hh"
#include "G4SystemOfUnits.hh"

#include <fstream>
#include <iomanip>

RunAction::RunAction(EventAction* evtAct)
 : fEventAction(evtAct)
{}

void RunAction::BeginOfRunAction(const G4Run*)
{
  fEventAction->ResetCumulative();
}

void RunAction::EndOfRunAction(const G4Run*)
{
  const auto& dProc = fEventAction->GetCumulativeDepthByProc();
  const auto& rProc = fEventAction->GetCumulativeRadialByProc();

  int nEvents = G4RunManager::GetRunManager()
                 ->GetCurrentRun()
                 ->GetNumberOfEventToBeProcessed();

  std::ofstream depthOut("depth_byProcess.txt");
  std::ofstream radialOut("radial_byProcess.txt");

  // uniform column width & precision
  const int cw       = 12;  // each field takes 12 characters
  const int p_pos    = 2;   // position in mm with 2 decimals
  const int p_keV    = 5;   // keV values with 5 decimals

  // header (fits exactly cw per column)
  depthOut << std::right
           << std::setw(cw) << "z(mm)"
           << std::setw(cw) << "Photoelec"
           << std::setw(cw) << "Compton"
           << std::setw(cw) << "Ionis."
           << std::setw(cw) << "MSC"
           << std::setw(cw) << "Other"
           << std::setw(cw) << "Total"
           << std::setw(cw) << "Cumul"
           << "\n";

  radialOut << std::right
            << std::setw(cw) << "r(mm)"
            << std::setw(cw) << "Photoelec"
            << std::setw(cw) << "Compton"
            << std::setw(cw) << "Ionis."
            << std::setw(cw) << "MSC"
            << std::setw(cw) << "Other"
            << std::setw(cw) << "Total"
            << std::setw(cw) << "Cumul"
            << "\n";

  double cumDepthTotal  = 0.0;
  double cumRadialTotal = 0.0;

  // write depth profile
  for(int i = 0; i < EventAction::depthBinsN; ++i) {
    double z      = i * EventAction::binSize_mm;
    double binTot = 0.0;
    std::array<double, EventAction::nProcesses> avgProc;

    for(int p = 0; p < EventAction::nProcesses; ++p) {
      avgProc[p] = dProc[i][p] / nEvents / keV;
      binTot    += avgProc[p];
    }
    cumDepthTotal += binTot;

    depthOut 
      << std::fixed << std::setprecision(p_pos) << std::setw(cw) << z;

    for(double v : avgProc) {
      depthOut << std::fixed << std::setprecision(p_keV)
               << std::setw(cw) << v;
    }

    depthOut << std::fixed << std::setprecision(p_keV)
             << std::setw(cw) << binTot
             << std::setw(cw) << cumDepthTotal
             << "\n";
  }

  // write radial profile
  for(int i = 0; i < EventAction::radialBinsN; ++i) {
    double r      = i * EventAction::binSize_mm;
    double binTot = 0.0;
    std::array<double, EventAction::nProcesses> avgProc;

    for(int p = 0; p < EventAction::nProcesses; ++p) {
      avgProc[p] = rProc[i][p] / nEvents / keV;
      binTot    += avgProc[p];
    }
    cumRadialTotal += binTot;

    radialOut 
      << std::fixed << std::setprecision(p_pos) << std::setw(cw) << r;

    for(double v : avgProc) {
      radialOut << std::fixed << std::setprecision(p_keV)
                << std::setw(cw) << v;
    }

    radialOut << std::fixed << std::setprecision(p_keV)
              << std::setw(cw) << binTot
              << std::setw(cw) << cumRadialTotal
              << "\n";
  }
}





