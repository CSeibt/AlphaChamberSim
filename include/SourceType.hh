#ifndef SOURCETYPE_HH
#define SOURCETYPE_HH

#include "G4ThreeVector.hh"
#include "G4RandomTools.hh"
#include "G4SystemOfUnits.hh"

// Abstract base class
class SourceType {
public:
    virtual ~SourceType() {}

    virtual G4ThreeVector GetPosition() = 0;
    virtual G4ThreeVector GetMomentumDirection() = 0;
    virtual G4double GetEnergy() = 0;
};

// Beam Source
// Point Source
class BeamSource : public SourceType {
public:
    BeamSource(G4ThreeVector pos, G4double energy);
    
    G4ThreeVector GetPosition() override;
    G4ThreeVector GetMomentumDirection() override;
    G4double GetEnergy() override;

private:
    G4ThreeVector position;
    G4double fixedEnergy;
};

// Point Source
class PointSource : public SourceType {
public:
    PointSource(G4ThreeVector pos, G4double energy);
    
    G4ThreeVector GetPosition() override;
    G4ThreeVector GetMomentumDirection() override;
    G4double GetEnergy() override;

private:
    G4ThreeVector position;
    G4double fixedEnergy;
};

// Volume Source (Uniform Distribution in a Sphere)
class VolumeSource : public SourceType {
public:
    VolumeSource(G4ThreeVector center, G4double radius, G4double energy);
    
    G4ThreeVector GetPosition() override;
    G4ThreeVector GetMomentumDirection() override;
    G4double GetEnergy() override;

private:
    G4ThreeVector center;
    G4double radius;
    G4double fixedEnergy;
};

#endif // SOURCETYPE_HH
