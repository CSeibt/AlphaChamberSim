  //
// ********************************************************************
// * License and Disclaimer                                           *
// *                                                                  *
// * The  Geant4 software  is  copyright of the Copyright Holders  of *
// * the Geant4 Collaboration.  It is provided  under  the terms  and *
// * conditions of the Geant4 Software License,  included in the file *
// * LICENSE and available at  http://cern.ch/geant4/license .  These *
// * include a list of copyright holders.                             *
// *                                                                  *
// * Neither the authors of this software system, nor their employing *
// * institutes,nor the agencies providing financial support for this *
// * work  make  any representation or  warranty, express or implied, *
// * regarding  this  software system or assume any liability for its *
// * use.  Please see the license in the file  LICENSE  and URL above *
// * for the full disclaimer and the limitation of liability.         *
// *                                                                  *
// * This  code  implementation is the result of  the  scientific and *
// * technical work of the GEANT4 collaboration.                      *
// * By using,  copying,  modifying or  distributing the software (or *
// * any work based  on the software)  you  agree  to acknowledge its *
// * use  in  resulting  scientific  publications,  and indicate your *
// * acceptance of all terms of the Geant4 Software license.          *
// ********************************************************************
//
/// \file electromagnetic/TestEm4/src/PrimaryGeneratorAction.cc
/// \brief Implementation of the PrimaryGeneratorAction class
//
//
// $Id: PrimaryGeneratorAction.cc 67268 2013-02-13 11:38:40Z ihrivnac $
//
//

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#include "PrimaryGeneratorAction.hh"
#include "DetectorConstruction.hh"
#include "G4Geantino.hh"
#include "G4IonTable.hh"

//#include "G4GeneralParticleSource.hh"
//#include "G4ParticleGun.hh"

#include "G4ParticleTable.hh"
#include "G4ParticleDefinition.hh"
#include "G4SystemOfUnits.hh"
#include "Randomize.hh"
#include "G4PhysicalConstants.hh"

//#include "G4RunManager.hh"
#include "G4Event.hh"
#include "G4ParticleGun.hh"
#include "SourceType.hh"
//#include "G4VPrimaryGenerator.hh"

#include "G4LogicalVolume.hh"
#include "G4VSolid.hh"



// #include <TTree.h>
// #include <TFile.h>
// #include <TH1.h>
// #include <TF1.h>

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

PrimaryGeneratorAction::PrimaryGeneratorAction(DetectorConstruction* det): G4VUserPrimaryGeneratorAction() {
  fMessenger = new PrimaryGeneratorMessenger(this);
  pTable = G4ParticleTable::GetParticleTable();
  fDetector = det;
  fSourceType = "PointSource";
  G4int n_particle = 1;
  fParticleGun  = new G4ParticleGun(n_particle);
  //fParticleGunMessenger = new 
  //fParticleGun  = new G4GeneralParticleSource();
  /*
  G4String alpha = "alpha";

  fParticleGun->SetParticleDefinition(pTable->FindParticle(alpha));
  fParticleGun->SetParticleEnergy(5*MeV);
  
  G4ThreeVector direction = G4ThreeVector(0., 0., 1.);

  fParticleGun->SetParticleMomentumDirection(direction);
  */
//  fParticleGun->SetParticleMomentumDirection(G4ThreeVector(0.,0.,1.));
}

PrimaryGeneratorAction::~PrimaryGeneratorAction()
{
  delete fMessenger;
  delete fParticleGun;
  delete pTable;
}

void PrimaryGeneratorAction::GeneratePrimaries(G4Event* anEvent)
{
  SourceType* source = nullptr;
  if (fSourceType == "PointSource") {
    source = new PointSource(G4ThreeVector(0.*cm, 0.*cm, 1.*cm), 5*MeV);
  }
  else {
    source = new BeamSource(G4ThreeVector(0.*cm, 0.*cm, 1.*cm), 5*MeV);
    fParticleGun->SetParticleDefinition(pTable->FindParticle("alpha"));
  }

  fParticleGun->SetParticlePosition(source->GetPosition());
  fParticleGun->SetParticleMomentumDirection(source->GetMomentumDirection());
  fParticleGun->SetParticleEnergy(source->GetEnergy());


  if (!fParticleGun) {
    G4Exception("PrimaryGeneratorAction::GeneratePrimaries",
                    "InvalidSetup", FatalException,
                    "Particle gun is not initialized!");
  }

  fParticleGun->GeneratePrimaryVertex(anEvent);
}

void PrimaryGeneratorAction::SetSourceType(G4String type)
{
  G4cout << "Test implementation, no source typ available" << G4endl;
  return;
}

void PrimaryGeneratorAction::SetSourceSpectrum(G4String type)
{
  G4cout << "Test implementation, no source sprectrum available" << G4endl;
	return;

}

G4double PrimaryGeneratorAction::GenerateGaussianNoise(G4double mean, G4double stdDev) {

  // G4cout << mean << " " << stdDev << G4endl;

	G4bool hasSpare = false;
	G4double spare = 0.0;

	if(hasSpare) {
		hasSpare = false;
		return mean + stdDev * spare;
	}

  // G4cout << "tick"  << G4endl;

  // G4double r;
  // G4double u = G4UniformRand() + G4UniformRand();
  // if(u>1){r=2.-u;}
  // else {r=u;}
  // r = r * fDetector->GetTargetRadius();

	hasSpare = true;
	G4double u = 0.0;
  G4double v = 0.0;
  G4double se = 0.0;
	do {
		// u = (rand() / ((G4double) RAND_MAX)) * 2.0 - 1.0;
    // v = (rand() / ((G4double) RAND_MAX)) * 2.0 - 1.0;
		u = G4UniformRand() * 2.0 - 1.0;
		v = G4UniformRand() * 2.0 - 1.0;
		se = u * u + v * v;
    // G4cout << "se " << se << G4endl;
	}
	while( (se >= 1.0) || (se == 0.0) );

	se = std::sqrt(-2.0 * std::log(se) / se);
	spare = v * se;
	return mean + stdDev * u * se;
}
