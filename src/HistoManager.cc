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
/// \file hadronic/Hadr03/src/HistoManager.cc
/// \brief Implementation of the HistoManager class
//
// $Id: HistoManager.cc 83882 2014-09-22 11:09:30Z maire $
//
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#include "HistoManager.hh"
#include "G4UnitsTable.hh"

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

HistoManager::HistoManager()
  : fFileName("rdecay02")
{
  //Save();
  Book();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

HistoManager::~HistoManager()
{
  delete G4AnalysisManager::Instance();
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
// void HistoManager::Save(){
//
  // G4AnalysisManager* analysis = G4AnalysisManager::Instance();
  // G4cout << "FILE NAME =" << fFileName << G4endl;
 // //analysis->OpenFile(fFileName);
// }


void HistoManager::Book()
{
  // Create or get analysis manager
  // The choice of analysis technology is done via selection of a namespace
  // in HistoManager.hh
  //
  G4AnalysisManager* analysis = G4AnalysisManager::Instance();
  // if ( analysis->IsActive() ) {
    // analysis->OpenFile();
  // }

  analysis->SetFileName(fFileName);
  analysis->SetVerboseLevel(1);
  analysis->SetActivation(true);     //enable inactivation of histos, nTuples


  // Default values (to be reset via /analysis/h1/set command)
  G4int nbins = 100;
  G4double vmin = 0.;
  G4double vmax = 100.;

  // Create all histograms as inactivated
  // as we have not yet set nbins, vmin, vmax
  //
  ////analysis->SetHistoDirectoryName("histo");
  ////analysis->SetFirstHistoId(1);

  G4int id = analysis->CreateH1("H10","Energy deposit (MeV) in the detector",nbins, vmin, vmax);
  analysis->SetH1Activation(id, false);



  // nTuples
  //
  // analysis->SetNtupleDirectoryName("ntuple");
  // analysis->SetFirstNtupleId(1);
  //
  //=========== 0 ==============
  analysis->CreateNtuple("Total", "Emitted Particles");
  analysis->CreateNtupleDColumn("PID");       //column 0
  analysis->CreateNtupleDColumn("Z");         //column 1
  analysis->CreateNtupleDColumn("A");         //column 2
  analysis->CreateNtupleDColumn("Energy");    //column 3
  analysis->CreateNtupleDColumn("Time");      //column 4
  analysis->CreateNtupleDColumn("Weight");    //column 5
  analysis->CreateNtupleDColumn("EID");       //column 6
  analysis->CreateNtupleDColumn("TID");       //column 6
  analysis->FinishNtuple();

  //=========== 1 ==============
  analysis->CreateNtuple("Detector", "Energy deposition in detector");
  analysis->CreateNtupleDColumn("Energy");    //column 0
  analysis->CreateNtupleDColumn("Weight");    //column 1
  analysis->CreateNtupleDColumn("EID");       //column 2
  analysis->CreateNtupleDColumn("TID");       //column 3
  analysis->CreateNtupleDColumn("Steps");     //column 4
  analysis->CreateNtupleDColumn("Time");     //column 5
  analysis->FinishNtuple();

  //=========== 2 ==============
  analysis->CreateNtuple("Target", "Energy deposition in detector");
  analysis->CreateNtupleDColumn("Energy");    //column 0
  analysis->CreateNtupleDColumn("Weight");    //column 1
  analysis->CreateNtupleDColumn("EID");       //column 2
  analysis->CreateNtupleDColumn("TID");       //column 3
  analysis->FinishNtuple();


  //=========== 3 ==============
  analysis->CreateNtuple("Step", "Energy and position of deposition");
  analysis->CreateNtupleDColumn("dE");        //column 0
  analysis->CreateNtupleDColumn("x");         //column 1
  analysis->CreateNtupleDColumn("y");         //column 2
  analysis->CreateNtupleDColumn("z");         //column 3
  analysis->CreateNtupleDColumn("EID");       //column 4
  analysis->CreateNtupleDColumn("TID");       //column 5
  analysis->CreateNtupleDColumn("SID");       //column 6
  analysis->CreateNtupleDColumn("Vol");       //column 6
  analysis->FinishNtuple();

  //=========== 4 ==============
  analysis->CreateNtuple("Ion", "Initial Position with Final Energy");
  analysis->CreateNtupleDColumn("Energy");    //column 0
  analysis->CreateNtupleDColumn("EID");       //column 1
  analysis->CreateNtupleDColumn("TID");       //column 2
  analysis->CreateNtupleDColumn("x");         //column 3
  analysis->CreateNtupleDColumn("y");         //column 4
  analysis->CreateNtupleDColumn("z");         //column 5
  analysis->FinishNtuple();


  analysis->SetNtupleActivation(false);

}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
