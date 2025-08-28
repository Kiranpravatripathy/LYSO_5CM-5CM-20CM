/*#pragma once

#include "G4UserEventAction.hh"
#include <vector>

class EventAction : public G4UserEventAction {
public:
  EventAction();
  virtual ~EventAction();

  virtual void BeginOfEventAction(const G4Event*);
  virtual void EndOfEventAction(const G4Event*);

  void RecordStep(double z_mm, double r_mm, double edep);
  void ResetCumulative();

  const std::vector<double>& GetCumulativeDepth() const;
  const std::vector<double>& GetCumulativeRadial() const;

  static constexpr int depthBinsN  =20000;
  static constexpr int radialBinsN = 3500;
  static constexpr double binSize_mm = 0.01;

private:
  std::vector<double> fDepth;
  std::vector<double> fRadial;
  std::vector<double> fDepthCumulative;
  std::vector<double> fRadialCumulative;
};
*/



#ifndef EventAction_h
#define EventAction_h

#include "G4UserEventAction.hh"
#include "G4String.hh"               // for process names
#include <vector>
#include <array>

class G4Event;

class EventAction : public G4UserEventAction {
public:
  EventAction();
  virtual ~EventAction();

  virtual void BeginOfEventAction(const G4Event*);
  virtual void EndOfEventAction(const G4Event*);

  // Record a step: z_mm, r_mm in mm; edep in internal units; procName the G4 process
  void RecordStep(double z_mm,
                  double r_mm,
                  double edep,
                  const G4String& procName);

  void ResetCumulative();

  // Getters for cumulative sums
  const std::vector<double>&            GetCumulativeDepth()    const;
  const std::vector<double>&            GetCumulativeRadial()   const;
  const std::vector<std::vector<double>>& GetCumulativeDepthByProc()  const;
  const std::vector<std::vector<double>>& GetCumulativeRadialByProc() const;

  // Binning configuration
  // 0.01 mm per bin → 200 mm / 0.01 mm = 20 000 depth bins
  static const int    depthBinsN   = 20000;
  // up to ~35.4 mm radius → 35.4 mm / 0.01 mm ≈ 3540 bins
  static const int    radialBinsN  = 3540;
  static constexpr double binSize_mm = 0.01;

  // Number of processes tracked:
  // Photoelectric, Compton, Ionisation, MultipleScattering, Other
  static const int nProcesses = 5;
  static const std::array<G4String, nProcesses> procNames;

private:
  // Map a process name → index in [0 .. nProcesses-1]
  int ProcIndex(const G4String& name) const;

  // Energy deposited per event (reset every event)
  std::vector<double> fDepth;
  std::vector<double> fRadial;

  // Cumulative energy across all events
  std::vector<double> fDepthCumulative;
  std::vector<double> fRadialCumulative;

  // Per-process energy per bin, per event
  std::vector<std::vector<double>> fDepthByProc;
  std::vector<std::vector<double>> fRadialByProc;

  // Per-process cumulative energy across all events
  std::vector<std::vector<double>> fDepthByProcCumulative;
  std::vector<std::vector<double>> fRadialByProcCumulative;
};

#endif  // EventAction_h





