/*#ifndef PHYSICSLIST_HH
#define PHYSICSLIST_HH

#include <G4VModularPhysicsList.hh>

// PhysicsList registers the EM + Optical physics
class PhysicsList : public G4VModularPhysicsList {
public:
    PhysicsList();
    ~PhysicsList() override;

    void SetCuts() override;
};

#endif
*/


// PhysicsList.hh
#ifndef PhysicsList_h
#define PhysicsList_h 1

#include "G4VModularPhysicsList.hh"

class PhysicsList : public G4VModularPhysicsList
{
  public:
    PhysicsList();
    virtual ~PhysicsList();

  protected:
    void ConstructParticle() override;
    void ConstructProcess() override;
    void SetCuts() override;
};

#endif

