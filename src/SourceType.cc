#include "SourceType.hh"

// ----------------------- Beam in z-Direction = Test Alphas -----------------------
BeamSource::BeamSource(G4ThreeVector pos, G4double energy) : position(pos), fixedEnergy(energy) {}
G4ThreeVector BeamSource::GetPosition() {
    return position;
}
G4ThreeVector BeamSource::GetMomentumDirection() {
    return G4ThreeVector(0., 0., 1.); // Default direction along +z
}
G4double BeamSource::GetEnergy() {
    return fixedEnergy;
}


// ----------------------- PointSource Implementation -----------------------
PointSource::PointSource(G4ThreeVector pos, G4double energy)
    : position(pos), fixedEnergy(energy) {}

G4ThreeVector PointSource::GetPosition() {
    return position;
}

G4ThreeVector PointSource::GetMomentumDirection() {
    return G4RandomDirection(); // Default direction along +z
}

G4double PointSource::GetEnergy() {
    return fixedEnergy;
}

// ----------------------- VolumeSource Implementation -----------------------
VolumeSource::VolumeSource(G4ThreeVector center, G4double radius, G4double energy)
    : center(center), radius(radius), fixedEnergy(energy) {}

G4ThreeVector VolumeSource::GetPosition() {
    return center + G4RandomDirection() * (radius * G4UniformRand());
}

G4ThreeVector VolumeSource::GetMomentumDirection() {
    return G4RandomDirection();
}

G4double VolumeSource::GetEnergy() {
    return fixedEnergy;
}
