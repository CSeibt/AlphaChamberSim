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
/// \file electromagnetic/TestEm12/src/TrackingAction.cc
/// \brief Implementation of the TrackingAction class
//
// $Id: TrackingAction.cc 69099 2013-04-18 12:25:19Z maire $
//
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#include "TrackingAction.hh"

#include "DetectorConstruction.hh"
#include "Run.hh"
#include "HistoManager.hh"

#include "G4RunManager.hh"
#include "G4Track.hh"
#include "G4HadronicProcessType.hh"

#include "G4SystemOfUnits.hh"

#include "G4EventManager.hh" //added for eid
 // #include "G4Event.hh"

 // #include "G4Track.hh"

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

TrackingAction::TrackingAction(DetectorConstruction* det)
:G4UserTrackingAction(), fDetector(det)
{ }

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void TrackingAction::PreUserTrackingAction(const G4Track* track)
{
  if (track == nullptr) {return;}
  // if(track->GetKineticEnergy()==0)return;
  // if(track->GetKineticEnergy()<1.*MeV)return;  // energy threshold
  const G4ParticleDefinition* particle = track->GetParticleDefinition();
  // if(particle->GetParticleName()!="alpha"||particle->GetParticleName()!="GenericIon")return; //only look at alpha

  Run* run = static_cast<Run*>(G4RunManager::GetRunManager()->GetNonConstCurrentRun());



  G4AnalysisManager* analysisManager = G4AnalysisManager::Instance();

  //which volume ?
  //
  G4LogicalVolume* lVolume = track->GetVolume()->GetLogicalVolume();
  G4int iVol = 0;
  if (lVolume == fDetector->GetLogicTarget())   iVol = 1;
  if (lVolume == fDetector->GetLogicDetector()) iVol = 2;
  //secondary particles only
  //if (track->GetTrackID() == 1) return;


  G4String name   = particle->GetParticleName();
  G4int pid       = particle->GetPDGEncoding();
  G4int Z         = particle->GetAtomicNumber();
  G4int A         = particle->GetAtomicMass();
//  G4double charge = particle->GetPDGCharge();
  G4double energy = track->GetKineticEnergy();
  G4double time   = track->GetGlobalTime();
  G4double weight = track->GetWeight();
  G4int EID       = G4EventManager::GetEventManager()->GetNonconstCurrentEvent()->GetEventID();
  G4int TID       = track->GetTrackID();

  run->ParticleCount(name,energy,iVol);


  //Radioactive decay products
  // G4int processType = 1; //track->GetCreatorProcess()->GetProcessSubType();


  // if (processType == fRadioactiveDecay) {
  // if (processType) {
    //fill ntuple id = 3
    // G4cout << "USE 3!!!"<< G4endl;
    G4int id = 0;
    analysisManager->FillNtupleDColumn(id,0, double(id));
    analysisManager->FillNtupleDColumn(id,1, double(Z));
    analysisManager->FillNtupleDColumn(id,2, double(A));
    analysisManager->FillNtupleDColumn(id,3, energy);
    analysisManager->FillNtupleDColumn(id,4, time/s);
    analysisManager->FillNtupleDColumn(id,5, weight);
    analysisManager->FillNtupleDColumn(id,6, EID);
    analysisManager->FillNtupleDColumn(id,7, TID);
    analysisManager->AddNtupleRow(id);


    // if (charge < 3.) {
    // //  fill ntuple id = 0
    // //  G4cout << "USE 0!!!"<< G4endl;
      // G4int id = 0;
      // analysisManager->FillNtupleDColumn(id,0, double(pid));
      // analysisManager->FillNtupleDColumn(id,1, energy);
      // analysisManager->FillNtupleDColumn(id,2, time/s);
      // analysisManager->FillNtupleDColumn(id,3, weight);
      // analysisManager->FillNtupleDColumn(id,4, EID);
      // analysisManager->AddNtupleRow(id);
//
    // // analysisManager->FillH1(6, energy, weight);
    // }
  // }


  //all unstable ions produced in target
  //G4bool unstableIon = ((charge > 2.) && !(particle->GetPDGStable()));
  // if ((unstableIon) && (iVol == 2)) {
  // if (iVol == 2) {
    // fill ntuple id = 1
    // G4int id = 1;
    // analysisManager->FillNtupleDColumn(id,0, double(pid));
    // analysisManager->FillNtupleDColumn(id,1, energy);
    // analysisManager->FillNtupleDColumn(id,2, time/s);
    // analysisManager->FillNtupleDColumn(id,3, weight);
    // analysisManager->FillNtupleDColumn(id,4, EID);
    // analysisManager->AddNtupleRow(id);

    // analysisManager->FillNtupleDColumn(id,0, double(pid));
    // analysisManager->FillNtupleDColumn(id,1, time/s);
    // analysisManager->FillNtupleDColumn(id,2, weight);
    // analysisManager->AddNtupleRow(id);
  // }


}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

// void TrackingAction::PostUserTrackingAction(const G4Track* track)
void TrackingAction::PostUserTrackingAction(const G4Track* )
{

  // G4cout << "TrackID = " << track->GetTrackID() << G4endl;
  // if (track->GetTrackID() == 1){
  //
  //   G4RootAnalysisManager* analysisManager = G4RootAnalysisManager::Instance();
  //
  //   // G4double X_f = track->GetStep()->GetPostStepPoint()->GetPosition().getX();
  //   // G4double Y_f = track->GetStep()->GetPostStepPoint()->GetPosition().getY();
  //   //  G4double Z_f = track->GetStep()->GetPostStepPoint()->GetPosition().getZ();
  //
  //   // G4double X_i = track->GetStep()->GetPreStepPoint()->GetPosition().getX();
  //   // G4double Y_i = track->GetStep()->GetPreStepPoint()->GetPosition().getY();
  //   //  G4double Z_i = track->GetStep()->GetPreStepPoint()->GetPosition().getZ();
  //
  //   // G4double R = std::abs(Z_i-Z_f);
  //   G4double R = track->GetTrackLength();
  //   //G4double Z = track->GetMomentumDirection().getZ();
  //   // Z = std::abs(Z);
  //
  //
  //   // R = R*Z;
  //
  //   G4int id = 4;
  //   analysisManager->FillNtupleDColumn(id,0, R/nm); // last position
  //   // analysisManager->FillNtupleDColumn(id,1, Y/nm);
  //   // analysisManager->FillNtupleDColumn(id,2, Z/nm);
  //
  //   analysisManager->AddNtupleRow(id);
  //
  //
  // }

}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
