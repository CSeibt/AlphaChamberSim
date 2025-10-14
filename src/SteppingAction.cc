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
/// \file hadronic/Hadr03/src/SteppingAction.cc
/// \brief Implementation of the SteppingAction class
//
// $Id: SteppingAction.cc 71404 2013-06-14 16:56:38Z maire $
//
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#include "SteppingAction.hh"

#include "DetectorConstruction.hh"
#include "Run.hh"
#include "EventAction.hh"
#include "HistoManager.hh"

#include "G4RunManager.hh"
#include "G4SystemOfUnits.hh"
#include "G4UnitsTable.hh"

#include "G4EventManager.hh" //added for eid

// #include "G4Track.hh"

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

SteppingAction::SteppingAction(DetectorConstruction* det, EventAction* event)
: G4UserSteppingAction(), fDetector(det), fEventAction(event)
{}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

SteppingAction::~SteppingAction()
{ }

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void SteppingAction::UserSteppingAction(const G4Step* aStep)
{
  Run* run = static_cast<Run*>(G4RunManager::GetRunManager()->GetNonConstCurrentRun());

  G4AnalysisManager* analysisManager = G4AnalysisManager::Instance();

  //which volume ?
  //
  G4LogicalVolume* lVolume = aStep->GetPreStepPoint()->GetTouchableHandle()->GetVolume()->GetLogicalVolume();

  G4int iVol = 0;
  if (lVolume == fDetector->GetLogicTarget())   iVol = 1;
  if (lVolume == fDetector->GetLogicDetector()) iVol = 2;
  //if (iVol == 0) return;

  // count processes
  //
  const G4StepPoint* endPoint = aStep->GetPostStepPoint();
  const G4VProcess* process   = endPoint->GetProcessDefinedStep();
  run->CountProcesses(process, iVol);

  // energy deposit
  //
  G4double edepStep = aStep->GetTotalEnergyDeposit();
  // if (edepStep <= 0.) return;
  G4double time   = aStep->GetPreStepPoint()->GetGlobalTime();
//  G4double weight = aStep->GetPreStepPoint()->GetWeight();
  G4int EID = G4EventManager::GetEventManager()->GetNonconstCurrentEvent()->GetEventID();
  G4int TID = aStep->GetTrack()->GetTrackID();

  G4double x_d = aStep->GetPreStepPoint()->GetPosition().getX();
  G4double y_d = aStep->GetPreStepPoint()->GetPosition().getY();
  G4double z_d = aStep->GetPreStepPoint()->GetPosition().getZ();

  // x_d = x_d/cm;
  // y_d = y_d/cm;

  G4double r = sqrt(x_d*x_d+y_d*y_d);
  r = r/cm;

  // G4double p0 =  3.90136e-01;  // +/- 6.00201e-02 from SM004 at {0,9,10,11,12} cm
  // G4double p1 = -6.50723e+00;  // +/- 6.30433e-01   Chi^2/d.o.f = 1.021 / 3 = 0.43 assuming 0.664854*0.5 error on position
  G4double p0 =   4.01362e-01;  // 8.73207e-02 from SM004 at {0,9,10,11,12} cm
  G4double p1 =  -6.62568e+00;  // 9.11886e-01  Chi^2/d.o.f = 1.021 / 3 = 0.43 assuming 0.5 error on position

  G4double weight = 1. - std::exp(p0*r+p1);

  fEventAction->AddEdep(iVol,edepStep,time,weight,x_d,y_d,z_d,EID,TID);


  //fill ntuple id = 2
  G4int id = 2;
  analysisManager->FillNtupleDColumn(id,0, edepStep);
  analysisManager->FillNtupleDColumn(id,1, time/s);
  analysisManager->FillNtupleDColumn(id,2, weight);
  analysisManager->FillNtupleDColumn(id,3, EID);
  analysisManager->AddNtupleRow(id);

  //Step inside the detector
  // if (iVol==2&&aStep->GetTrack()->GetCurrentStepNumber()==1) {
  // if (iVol==2){

    // G4double Length = aStep->GetStepLength();
    // G4double x_u = aStep->GetPreStepPoint()->GetPosition().getX();
    // G4double y_u = aStep->GetPreStepPoint()->GetPosition().getY();
    // G4double z_u = aStep->GetPreStepPoint()->GetPosition().getZ();



    // G4double x = 0.5*(x_d-x_u);
    // G4double y = 0.5*(y_d-y_u);
    // G4double z = 0.5*(z_d-z_u);

    // G4cout << " x = " << x_u/cm << " y = " << y_u/cm << " z = " << z_u/cm << G4endl;
    //G4cout << " x = " << x_d/cm << " y = " << y_d/cm << " z = " << z_d/cm <<  " "  <<    aStep->GetTrack()->GetCurrentStepNumber()    <<G4endl;

    // G4cout << "USE 2!!!"<< G4endl;
    // G4int id = 3;
    // analysisManager->FillNtupleDColumn(id,0, edepStep/MeV);
    // analysisManager->FillNtupleDColumn(id,1, Length/cm);
    // analysisManager->FillNtupleDColumn(id,2, x_d/cm);
    // analysisManager->FillNtupleDColumn(id,3, y_d/cm);
    // analysisManager->FillNtupleDColumn(id,4, z_d/cm);
    // analysisManager->FillNtupleDColumn(id,5, EID);
    // analysisManager->FillNtupleDColumn(id,6, TID);
    // analysisManager->AddNtupleRow(id);
  // }

  // if(TID == 1 && iVol == 1){ //only the implanted ions are analised
    // fEventAction->AddPosition(time,x_d,y_d,z_d,EID,TID);
    // fEventAction->AddPosition(x_d,y_d,z_d);
    // G4cout << "Parameters -=-> " << x_d << " " << y_d << " " << z_d << " : "  << EID << " " << TID << " " << aStep->GetTrack()->GetDefinition()->GetParticleName() <<  G4endl;
  // }


}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
