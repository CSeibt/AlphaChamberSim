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
/// \file electromagnetic/TestEm1/src/EventAction.cc
/// \brief Implementation of the EventAction class
//
// $Id: EventAction.cc 76293 2013-11-08 13:11:23Z gcosmo $
//

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#include "EventAction.hh"

#include "Run.hh"
#include "HistoManager.hh"

#include "G4Event.hh"
#include "G4RunManager.hh"
#include "G4SystemOfUnits.hh"
#include "G4UnitsTable.hh"


//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

EventAction::EventAction()
:G4UserEventAction(),
 fEdep1(0.), fEdep2(0.), fWeight1(0.), fWeight2(0.), fEID1(0), fEID2(0), fTID1(0), fTID2(0),
 fTime0(-1*s), fEdep1_vector(), fEdep2_vector(),
 fWeight1_vector(), fWeight2_vector(),//, fHistoManager(0)
 fEID1_vector(), fEID2_vector() , fTID1_vector(), fTID2_vector(),
 //fX(0.), fY(0.), fZ(0.),
 fX_vector(), fY_vector(), fZ_vector(),
 fTime_vector(), fTime_temp(0.),
 fStepNumber(0)
{
  fEdep1_vector.clear();
  fEdep2_vector.clear();
  fWeight1_vector.clear();
  fWeight2_vector.clear();
  fEID1_vector.clear();
  fEID2_vector.clear();
  fTID1_vector.clear();
  fTID2_vector.clear();
  fX_vector.clear();
  fY_vector.clear();
  fZ_vector.clear();
  fTime_vector.clear();
  //fHistoManager = new HistoManager();
  //fHistoManager->Book();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

EventAction::~EventAction()
{ }

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void EventAction::BeginOfEventAction(const G4Event*)
{
  fEdep1 = fEdep2 = fWeight1 = fWeight2 = fTime_temp = 0.;
  fEID1 = fEID2 = fTID1 = fTID2 = fStepNumber = 0;
  fTime0 = -1*s;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void EventAction::AddEdep(G4int iVol, G4double edep, G4double time, G4double weight,G4double x_d,G4double y_d,G4double z_d, G4int EID, G4int TID)
{
  G4AnalysisManager* analysisManager = G4AnalysisManager::Instance();

  //G4cout << "EEEIIIDDDD === " << fEID1 << G4endl;
  // G4cout << "Time = " << time/s << G4endl;
  // initialize t0
  if (fTime0 < 0.){fTime0 = time;}

  // out of time window ?
  const G4double TimeWindow(1.*microsecond);
  // if (std::fabs(time - fTime0) > TimeWindow) return;   //original thing
  if (std::fabs(time - fTime0) > TimeWindow){
    //This step needs to reset the time, and collect the energy;
    fEdep1_vector.push_back(fEdep1);
    fEdep2_vector.push_back(fEdep2);
    fWeight1_vector.push_back(fWeight1);
    fWeight2_vector.push_back(fWeight2);
    fEID1_vector.push_back(fEID1);
    fEID2_vector.push_back(fEID2);
    fTID1_vector.push_back(fTID1);
    fTID2_vector.push_back(fTID2);
    fTime_vector.push_back(time);
    fTime_temp = time;
    fEdep1 = 0.;
    fEdep2 = 0.;
    fWeight1 = 0.;
    fWeight2 = 0.;
    fEID1 = 0.;
    fEID2 = 0.;
    fTime0 = time;
    fStepNumber = 0;
  }
   else {
    if (iVol == 1) {
      fEdep1 += edep;
      fWeight1 += edep*weight;
      fEID1 = EID; fTID1 = TID;

    }
    if (iVol == 2) {
      fEdep2 += edep;
      fWeight2 += edep*weight;
      fEID2 = EID;
      fTID2 = TID;


    }
    G4int id = 3;
    analysisManager->FillNtupleDColumn(id,0, edep/MeV);
    analysisManager->FillNtupleDColumn(id,1, x_d/cm);
    analysisManager->FillNtupleDColumn(id,2, y_d/cm);
    analysisManager->FillNtupleDColumn(id,3, z_d/cm);
    analysisManager->FillNtupleDColumn(id,4, EID);
    analysisManager->FillNtupleDColumn(id,5, TID);
    analysisManager->FillNtupleDColumn(id,6, fStepNumber++);
    analysisManager->FillNtupleDColumn(id,7, iVol);
    analysisManager->AddNtupleRow(id);

    fX_vector.push_back(x_d);
    fY_vector.push_back(y_d);
    fZ_vector.push_back(z_d);

  }
}

// void EventAction::AddPosition(G4double time,G4double x_d,G4double y_d,G4double z_d,G4int EID,G4int TID){
// void EventAction::AddPosition(G4double x_d,G4double y_d,G4double z_d){

    // // Structure for breaking up events using time
    // if (fTime0 < 0.){fTime0 = time;}
    // if (std::fabs(time - fTime0) > TimeWindow){
    //
    // }
    // else{
    // }
    // fX_vector.push_back(x_d);
    // fY_vector.push_back(y_d);
    // fZ_vector.push_back(z_d);


// }

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void EventAction::EndOfEventAction(const G4Event*)
{
  G4AnalysisManager* analysisManager = G4AnalysisManager::Instance();
  // G4cout << "Analysis Manager Addres = " <<  analysisManager << G4endl;
  //Get last events
  fEdep1_vector.push_back(fEdep1);
  fEdep2_vector.push_back(fEdep2);
  fWeight1_vector.push_back(fWeight1);
  fWeight2_vector.push_back(fWeight2);
  fEID1_vector.push_back(fEID1);
  fEID2_vector.push_back(fEID2);
  fTID1_vector.push_back(fTID1);
  fTID2_vector.push_back(fTID2);
  fTime_vector.push_back(fTime_temp);

  //G4cout << "***VECTOR SIZE = " << int(fEdep1_vector.size()) << G4endl;
  //G4cout << "***VECTOR SIZE = " << int(fEdep2_vector.size()) << G4endl;


  G4double Etot_target = 0.;
  //Loop for target
  for(int i = 0 ; i < int(fEdep1_vector.size()) ; i++){
    // pulse height in target
    //

    //G4cout << "Energy 1 = " << fEdep2_vector[i] <<  "  " << fWeight2_vector[i] << G4endl;
    if (fEdep1_vector[i] > 0.) {
      // fWeight1_vector[i] /= fEdep1_vector[i];
      Etot_target = Etot_target + fEdep1_vector[i];
      G4int id = 2;
      analysisManager->FillNtupleDColumn(id,0, fEdep1_vector[i]);
      analysisManager->FillNtupleDColumn(id,1, fWeight1_vector[i]);
      analysisManager->FillNtupleDColumn(id,2, fEID1_vector[i]);
      analysisManager->FillNtupleDColumn(id,3, fTID1_vector[i]);
      analysisManager->AddNtupleRow(id);
    }
  }

  G4double Etot_detector = 0.;
  //Loop for detector
  for(int ii = 0 ; ii < int(fEdep2_vector.size()) ; ii++){
    // pulse height in detector
    //
    //G4cout << "Energy 2 = " << fEdep2_vector[ii] << "  " << fWeight2_vector[ii] << G4endl;
    if (fEdep2_vector[ii] > 0.) {
      // fWeight2_vector[ii] /= fEdep2_vector[ii];
      analysisManager->FillH1(0, fEdep2_vector[ii]);
      // analysisManager->FillH1(0, fEdep2_vector[ii], 1.);
      // G4cout << "USE 0!!!"<< G4endl;
       G4int id = 1;
       analysisManager->FillNtupleDColumn(id,0, fEdep2_vector[ii]);
       analysisManager->FillNtupleDColumn(id,1, fWeight2_vector[ii]);
       analysisManager->FillNtupleDColumn(id,2, fEID2_vector[ii]);
       analysisManager->FillNtupleDColumn(id,3, fTID2_vector[ii]);
       analysisManager->FillNtupleDColumn(id,4, fStepNumber);
       analysisManager->FillNtupleDColumn(id,5,fTime_vector[ii]/s);
       analysisManager->AddNtupleRow(id);


      //G4cout << "TRUFFF = " <<  fEdep2_vector[ii] << "  " <<  fWeight2_vector[ii]   <<  "  " <<  fEID2_vector[ii] <<   G4endl;


      Etot_detector = Etot_detector + fEdep2_vector[ii];
    }
    //Gets the starting position even if there is no energy deposition
    //this is done to get the efficiancy right.
    G4int id = 4;
    analysisManager->FillNtupleDColumn(id,0,fEdep2_vector[ii]);
    analysisManager->FillNtupleDColumn(id,1,fEID2_vector[ii]);
    analysisManager->FillNtupleDColumn(id,2,fTID2_vector[ii]);
    analysisManager->FillNtupleDColumn(id,3,fX_vector[0]/cm); // first position
    analysisManager->FillNtupleDColumn(id,4,fY_vector[0]/cm); // first position
    analysisManager->FillNtupleDColumn(id,5,fZ_vector[0]/cm); // first position
    analysisManager->AddNtupleRow(id);
  }



  //Determine the total Z range
  // G4double R = fZ_vector[0]-fZ_vector[fZ_vector.size()]; //first and last event
  // G4int id = 4;
  if(fZ_vector.size()>0){
    // G4double Z_max = 0.;
    // for(int i = 1 ; i < int(fZ_vector.size()); i++ ){
    //   // G4double X = fX_vector[0]-fX_vector[i];
    //   G4double X = fX_vector[i];
    //   // G4double Y = fY_vector[0]-fY_vector[i];
    //   G4double Y = fY_vector[i];
    //   // G4double Z = fZ_vector[0]-fZ_vector[i];
    //   G4double Z = fZ_vector[0]-fZ_vector[i];
    //   //G4double R = 0.5*mm-fZ_vector[i];
    //   if(Z>0&&Z>Z_max){
    //     Z_max = Z;
    //     // analysisManager->FillNtupleDColumn(id,0,fZ_vector[0]/nm); // last position
    //     //analysisManager->FillNtupleDColumn(id,0,R/nm); // last position
    //     //analysisManager->AddNtupleRow(id);
    //
    //
    //   }
    //
    //
    // }

    // if(fZ_vector[fZ_vector.size()-1]<fZ_vector[0]){

      // G4double X = fX_vector[0]-fX_vector[fX_vector.size()-1];
      // G4double Y = fY_vector[0]-fY_vector[fY_vector.size()-1];
      // G4double Z = fZ_vector[0]-fZ_vector[fZ_vector.size()-1];
      // G4int id = 4;
      // analysisManager->FillNtupleDColumn(id,0,X/nm); // last position
      // analysisManager->FillNtupleDColumn(id,1,Y/nm); // last position
      // analysisManager->FillNtupleDColumn(id,2,Z/nm); // last position
      // analysisManager->AddNtupleRow(id);
    // }
    // G4cout << "Z = "  << Z_max/nm << G4endl;
  }




  // analysisManager->FillNtupleDColumn(id,1, Y/nm);
  // analysisManager->FillNtupleDColumn(id,2, Z/nm);


  Run* run = static_cast<Run*>(G4RunManager::GetRunManager()->GetNonConstCurrentRun());
  run->AddEdep(Etot_target, Etot_detector);

  // pass energies to Run
  //
  //G4cout << "Total Energy " <<  Etot_target << " " <<  Etot_detector<< G4endl;
  fEdep1_vector.clear(); fEdep2_vector.clear();
  fWeight1_vector.clear(); fWeight2_vector.clear();
  fEID1_vector.clear(); fEID2_vector.clear();
  fTID1_vector.clear(); fTID2_vector.clear();
  fZ_vector.clear(); fX_vector.clear(); fY_vector.clear();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
