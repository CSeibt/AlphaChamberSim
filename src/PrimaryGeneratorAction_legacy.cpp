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
//#include "G4VPrimaryGenerator.hh"

#include "G4LogicalVolume.hh"
#include "G4VSolid.hh"



// #include <TTree.h>
// #include <TFile.h>
// #include <TH1.h>
// #include <TF1.h>

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

PrimaryGeneratorAction::PrimaryGeneratorAction(DetectorConstruction* det)
: G4VUserPrimaryGeneratorAction(), fDetector(det)
{
  fMessenger = new PrimaryGeneratorMessenger(this);
  G4int n_particle = 1;
  fParticleGun  = new G4ParticleGun(n_particle);
  //fParticleGun  = new G4GeneralParticleSource();

//  fParticleGun->SetParticleEnergy(0*eV);
//  fParticleGun->SetParticlePosition(G4ThreeVector(0.*cm,0.*cm,0.*cm));
//  fParticleGun->SetParticleMomentumDirection(G4ThreeVector(0.,0.,1.));
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

PrimaryGeneratorAction::~PrimaryGeneratorAction()
{
  delete fMessenger;
  delete fParticleGun;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void PrimaryGeneratorAction::GeneratePrimaries(G4Event* anEvent)
{


  // G4cout << "SHAPE -> " << fDetector->GetTargetShape() << G4endl;
  G4String Shape = fDetector->GetTargetShape();


  /*===========================================
                  Random Direction
  ===========================================*/
  //TODO could be outside the cases
  //Generate random direction
  G4double theta_dir = twopi * G4UniformRand();
  G4double thi_dir = pi * G4UniformRand();
  G4double x_dir = std::sin(theta_dir)*std::cos(thi_dir);
  G4double y_dir = std::sin(theta_dir)*std::sin(thi_dir);
  G4double z_dir = -1.*std::cos(theta_dir);
  G4ThreeVector direction = G4ThreeVector(x_dir,y_dir,z_dir);
  // G4ThreeVector direction = G4ThreeVector(0.,0.,1.);

  //direction set at bottom so that it can be over writen


  /*===========================================
                  Target Volume
  ===========================================*/
  if((fSourceType == "TargetVolume")&&(Shape == "Cylinder")){

    G4double x0 = fDetector->GetTargetX();
    G4double y0 = fDetector->GetTargetY();
    G4double z0 = fDetector->GetTargetZ();
    G4double r;
    G4double u = G4UniformRand() + G4UniformRand();
    if(u>1){r=2.-u;}
    else {r=u;}
    r = r * fDetector->GetTargetRadius();
    G4double theta = twopi * G4UniformRand();
    G4double x = r*std::cos(theta);
    G4double y = r*std::sin(theta);
    G4double z = (G4UniformRand()-0.5)*fDetector->GetTargetLength();
    fParticleGun->SetParticlePosition(G4ThreeVector(x+x0,y+y0,z+0.5*fDetector->GetTargetLength()+z0));


  }
  else if((fSourceType == "TargetSurf")&&(Shape == "Cylinder")){
    //Generating equal events on each surface
    G4double surfOpt = G4UniformRand();
    G4double r = fDetector->GetTargetRadius();
    G4double t = fDetector->GetTargetLength();

    G4double x0 = fDetector->GetTargetX();
    G4double y0 = fDetector->GetTargetY();
    G4double z0 = fDetector->GetTargetZ();

    G4double dx = 0.; //how far into the surface? No idea

    G4double topA = pi*r*r;
    G4double midA =  twopi*r*t;
    G4double botA = topA;
    G4double totalA = topA + midA + botA;
    G4double theta;
    G4double u;

    topA = topA/totalA;
    midA = midA/totalA;
    botA = botA/totalA;

    G4ThreeVector position;

    if(surfOpt<topA){
      u = G4UniformRand() + G4UniformRand();
      if(u>1){r=2.-u;}
      else {r=u;}
      //r = r * G4UniformRand();
      r = r * fDetector->GetTargetRadius()-dx;
      theta = twopi * G4UniformRand();
      position = G4ThreeVector(r*std::cos(theta)+x0,r*std::sin(theta)+y0,0.5*t+z0+0.5*fDetector->GetTargetLength());
    }
    else if(surfOpt>topA&&surfOpt<(topA+midA)){
      t = t * G4UniformRand();
      r = r-dx;
      theta = twopi * G4UniformRand();
      position = G4ThreeVector(r*std::cos(theta)+x0,r*std::sin(theta)+y0,t+z0);
    }
    else  {
      u = G4UniformRand() + G4UniformRand();
      if(u>1){r=2.-u;}
      else {r=u;}
      //r = r * G4UniformRand();
      r = r * fDetector->GetTargetRadius()-dx;
      theta = twopi * G4UniformRand();
      position = G4ThreeVector(r*std::cos(theta)+x0,r*std::sin(theta)+y0,-0.5*t+z0+0.5*fDetector->GetTargetLength());
    }
    fParticleGun->SetParticlePosition(position);
  }
  else if((fSourceType == "TargetVolume")&&(Shape == "Square")){


    G4double x0 = fDetector->GetTargetX();
    G4double y0 = fDetector->GetTargetY();
    G4double z0 = fDetector->GetTargetZ();
    G4double r =  fDetector->GetTargetRadius();
    G4double t = fDetector->GetTargetLength();

    G4double dx = 1.;  //  surface events
    // G4double dx = 0.90;  // discorage surface events

    G4double x = (G4UniformRand()-0.5)*r*dx;
    G4double y = (G4UniformRand()-0.5)*r*dx;
    G4double z = (G4UniformRand()-0.5)*t;

    fParticleGun->SetParticlePosition(G4ThreeVector(x+x0,y+y0,z+0.5*fDetector->GetTargetLength()+z0));

  }
  else if((fSourceType == "TargetSurf")&&(Shape == "Square")){

    G4ThreeVector position;

    G4double x0 = fDetector->GetTargetX();
    G4double y0 = fDetector->GetTargetY();
    G4double z0 = fDetector->GetTargetZ();
    G4double r =  fDetector->GetTargetRadius();
    G4double t = fDetector->GetTargetLength();

    G4double x = r;
    G4double y = r;
    G4double z = t;

    G4double A_side = r*t;
    G4double A_top = r*r;
    G4double A_tot = 2.*A_top + 4.*A_side;

    A_side = A_side/A_tot;
    A_top = A_top/A_tot;

    G4double opt = G4UniformRand();

    //Select a side and apply randome position
    if(A_top > opt ){
      //top side
      position = G4ThreeVector(x0+x*(G4UniformRand()-0.5),y0+y*(G4UniformRand()-0.5),z0+0.5*z+0.5*fDetector->GetTargetLength());
    }
    else if(A_top*2. > opt&& A_top < opt ){
      // botom side
      position = G4ThreeVector(x0+x*(G4UniformRand()-0.5),y0+y*(G4UniformRand()-0.5),z0-0.5*z+0.5*fDetector->GetTargetLength());
    }
    else if(A_top*2. < opt&& A_top*2.+ 1.*A_side > opt ){
      //side 1
      position = G4ThreeVector(x0+0.5*x,y0+y*(G4UniformRand()-0.5),z0+z*(G4UniformRand()-0.5)+0.5*fDetector->GetTargetLength());
    }
    else if(A_top*2. +1.*A_side< opt&& A_top*2.+ 2.*A_side > opt ){
      //side 2
      position = G4ThreeVector(x0-0.5*x,y0+y*(G4UniformRand()-0.5),z0+z*(G4UniformRand()-0.5)+0.5*fDetector->GetTargetLength());
    }
    else if(A_top*2. +2.*A_side< opt&& A_top*2.+ 3.*A_side > opt ){
      //side 3
      position = G4ThreeVector(x0+x*(G4UniformRand()-0.5),y0+0.5*y,z0+z*(G4UniformRand()-0.5)+0.5*fDetector->GetTargetLength());
    }
    else {
      //side 4
      position = G4ThreeVector(x0+x*(G4UniformRand()-0.5),y0-0.5*y,z0+z*(G4UniformRand()-0.5)+0.5*fDetector->GetTargetLength());
    }
    fParticleGun->SetParticlePosition(position);

  }
  else if(fSourceType == "Background_InnerSurface"){
    //Generating equal events on each surface
    G4double surfOpt = G4UniformRand();
    G4double r = fDetector->GetDetectorThickness();
    G4double t = fDetector->GetDetectorLength();

    // G4double dx = 1.*um; //how far into the surface? No idea
    G4double dx = 0.001*nm; //how far into the surface? No idea

    G4double topA = pi*r*r;
    G4double midA =  twopi*r*t;
    G4double botA = topA;
    G4double totalA = topA + midA + botA;
    G4double theta;
    G4double u;

    topA = topA/totalA;
    midA = midA/totalA;
    botA = botA/totalA;

    G4ThreeVector position;

    if(surfOpt<topA){
      u = G4UniformRand() + G4UniformRand();
      if(u>1){r=2.-u;}
      else {r=u;}
    //  r = r * G4UniformRand();
      r = r * fDetector->GetDetectorThickness();
      theta = twopi * G4UniformRand();
      position = G4ThreeVector(r*std::cos(theta),r*std::sin(theta),t+dx);
    }
    else if(surfOpt>topA&&surfOpt<(topA+midA)){
      t = t * (G4UniformRand()-0.5);
      r = r+dx;
      theta = twopi * G4UniformRand();
      position = G4ThreeVector(r*std::cos(theta),r*std::sin(theta),0.5*fDetector->GetDetectorLength()-t);
    }
    else  {
      u = G4UniformRand() + G4UniformRand();
      if(u>1){r=2.-u;}
      else {r=u;}
      //r = r * G4UniformRand();
      r = r * fDetector->GetDetectorThickness()+dx;
      theta = twopi * G4UniformRand();
      position = G4ThreeVector(r*std::cos(theta),r*std::sin(theta),0.-dx);
    }
    fParticleGun->SetParticlePosition(position);

  }
  else if(fSourceType == "Background_Wall"&&fSourceSpec == "0to10MeV_Uniform"){
    //Generating equal events on each surface
    // G4double surfOpt = G4UniformRand();
    G4double r = fDetector->GetDetectorThickness();
    G4double t = fDetector->GetDetectorLength();

    // G4double dx = 1.*um; //how far into the surface? No idea
    G4double dx = 0.001*nm; //how far into the surface? No idea

    // G4double topA = pi*r*r;
    // G4double midA =  twopi*r*t;
    // G4double botA = topA;
    // G4double totalA = topA + midA + botA;
    G4double theta;
    // G4double u;

    // topA = topA/totalA;
    // midA = midA/totalA;
    // botA = botA/totalA;

    G4ThreeVector position;

    // if(surfOpt<topA){
      // u = G4UniformRand() + G4UniformRand();
      // if(u>1){r=2.-u;}
      // else {r=u;}
    //  r = r * G4UniformRand();
      // r = r * fDetector->GetDetectorThickness();
      // theta = twopi * G4UniformRand();
      // position = G4ThreeVector(r*std::cos(theta),r*std::sin(theta),t+dx);
    // }
    // else if(sur fOpt>topA&&surfOpt<(topA+midA)){
      t = t * (G4UniformRand()-0.5);
      r = r+dx;
      theta = twopi * G4UniformRand();
      position = G4ThreeVector(r*std::cos(theta),r*std::sin(theta),0.5*fDetector->GetDetectorLength()-t);
    // }
    // else  {
      // u = G4UniformRand() + G4UniformRand();
      // if(u>1){r=2.-u;}
      // else {r=u;}
      //r = r * G4UniformRand();
      // r = r * fDetector->GetDetectorThickness()+dx;
      // theta = twopi * G4UniformRand();
      // position = G4ThreeVector(r*std::cos(theta),r*std::sin(theta),0.-dx);
    // }
    fParticleGun->SetParticlePosition(position);

    G4double E_rand = G4UniformRand()*10*MeV;
    fParticleGun->SetParticleEnergy(E_rand);

  }
  else if(fSourceType == "Background_Electrode"){

    G4double t = fDetector->GetDetectorLength();
    G4double space = fDetector->GetGridSpace();

    G4double A_anode = fDetector->GetLogicAnode()->GetSolid()->GetSurfaceArea();
    G4double A_gridUp = fDetector->GetLogicGridUp()->GetSolid()->GetSurfaceArea();
    G4double A_gridDo = fDetector->GetLogicGridDo()->GetSolid()->GetSurfaceArea();
    G4double A_total = A_anode + A_gridUp + A_gridDo;

    A_anode = A_anode/A_total;
    A_gridUp = A_gridUp/A_total;
    A_gridDo = A_gridDo/A_total;

    G4double u = G4UniformRand();

    G4ThreeVector position;

    if(u < A_anode){
      //Anode
      position = fDetector->GetLogicAnode()->GetSolid()->GetPointOnSurface();
      position.setZ(position.z()+t/2.);
    }
    else if(u >= A_anode && u < A_gridUp+A_anode){
      //Grid Up
      position = fDetector->GetLogicGridUp()->GetSolid()->GetPointOnSurface();
      position.setZ(position.z()+t/2.+space);
    }
    else {
      //Lower Grid
      position = fDetector->GetLogicGridDo()->GetSolid()->GetPointOnSurface();
      position.setZ(position.z()+t/2.-space);
    }

    fParticleGun->SetParticlePosition(position);
  }
  else if(fSourceType == "Background_All"){
    G4double t = fDetector->GetDetectorLength();
    G4double space = fDetector->GetGridSpace();

    G4double A_anode = fDetector->GetLogicAnode()->GetSolid()->GetSurfaceArea();
    G4double A_gridUp = fDetector->GetLogicGridUp()->GetSolid()->GetSurfaceArea();
    G4double A_gridDo = fDetector->GetLogicGridDo()->GetSolid()->GetSurfaceArea();
    G4double A_det = fDetector->GetLogicDetector()->GetSolid()->GetSurfaceArea();
    G4double A_total = A_anode + A_gridUp + A_gridDo + A_det;

    A_anode = A_anode/A_total;
    A_gridUp = A_gridUp/A_total;
    A_gridDo = A_gridDo/A_total;
    A_det = A_det/A_total;

    G4double u = G4UniformRand();

    // G4cout << "u = " << u << G4endl;
    // G4cout << "A_anode = " << A_anode << G4endl;
    // G4cout << "A_gridUp = " << A_gridUp << G4endl;
    // G4cout << "A_gridDo = " << A_gridDo << G4endl;
    // G4cout << "A_det = " << A_det << G4endl;
    // G4cout << "LIM = " <<  A_anode << "  " <<  A_gridUp+A_anode << "   " << A_gridUp+A_anode+A_det << G4endl;

    G4ThreeVector position;

    if(u < A_anode){
      //Anode
      position = fDetector->GetLogicAnode()->GetSolid()->GetPointOnSurface();
      position.setZ(position.z()+t/2.);
    }
    else if(u >= A_anode && u < A_gridUp+A_anode){
      //Grid Up
      position = fDetector->GetLogicGridUp()->GetSolid()->GetPointOnSurface();
      position.setZ(position.z()+t/2.+space);
    }
    else if(u >= A_gridUp+A_anode && u < A_gridUp+A_anode+A_gridDo){
      //Lower Grid
      position = fDetector->GetLogicGridDo()->GetSolid()->GetPointOnSurface();
      position.setZ(position.z()+t/2.-space);
    }
    else {
      //Chamber walls
      position = fDetector->GetLogicDetector()->GetSolid()->GetPointOnSurface();
      position.setZ(position.z()+t/2.);
    }

    fParticleGun->SetParticlePosition(position);

  }
  else if(fSourceType == "Muons"){
    G4ParticleDefinition* muon;
    G4double u = G4UniformRand();

    if(u <= 0.5){
      muon = G4ParticleTable::GetParticleTable()->FindParticle("mu+");
    }
    else {
      muon = G4ParticleTable::GetParticleTable()->FindParticle("mu-");
    }
    fParticleGun->SetParticleDefinition(muon);
    G4double t = fDetector->GetDetectorLength();
    G4ThreeVector position = fDetector->GetLogicDetector()->GetSolid()->GetPointOnSurface();
    position.setZ(position.z()+t/2.);
    fParticleGun->SetParticlePosition(position);

    //Set Particle directio
    //TODO could be optimised so that no misses
    // G4double theta = twopi * G4UniformRand();
    G4double theta = 1.22173*(G4UniformRand()-0.5); // only 70 degrees min/max
    G4double thi = pi * G4UniformRand();
    G4double x = std::sin(theta)*std::cos(thi);
    G4double y = std::sin(theta)*std::sin(thi);
    G4double z = -1.*std::cos(theta);
    // G4ThreeVector direction = G4ThreeVector(x,y,z);
    direction = G4ThreeVector(x,y,z);
    fParticleGun->SetParticleEnergy((100./std::cos(theta))*GeV);
    fParticleGun->SetParticleMomentumDirection(direction);
  }
  else if(fSourceType == "TargetVolume" && Shape == "ThreeFourInchDisc"){
    G4double opt = G4UniformRand()*3.;

    G4double x0;
    G4double y0;
    G4double t0;

    // -0.756	5.472
    // -4.797	-3.607
    // 5.114	-2.778

    // x  -  y    pt samples
    G4double x1 =  -2.9329*cm; G4double y1 =  5.08*cm;
    G4double x2 =  -2.9329*cm; G4double y2 = -5.08*cm;
    G4double x3 =   5.8659*cm; G4double y3 =  0.00*cm;
    //============
    //From pictures
    // G4double x1 =  4.989*cm; G4double y1 = 2.708*cm;
    // G4double x2 = -4.762*cm; G4double y2 = 3.304*cm;
    // G4double x3 = -0.757*cm; G4double y3 =-5.653*cm;
    //================
    //From weight measurnemt
    G4double t1 = 392.7499242044*nm;
    G4double t2 = 432.4274421694*nm;  //should have a 1% error
    G4double t3 = 420.3516758322*nm;


    if(opt < 1.){
      x0 = x1;
      y0 = y1;
      t0 = t1;
    }
    else if(opt >= 1. && opt < 2.){
      x0 = x2;
      y0 = y2;
      t0 = t2;
    }
    else {
      x0 = x3;
      y0 = y3;
      t0 = t3;
    }
    // G4cout << "x0 = " << x0 << ", y0 = "  <<  y0 <<G4endl;

    // G4double x0 = fDetector->GetTargetX();
    // G4double y0 = fDetector->GetTargetY();
    G4double z0 = fDetector->GetTargetZ();
    G4double r;
    G4double u = G4UniformRand() + G4UniformRand();
    if(u>1){r=2.-u;}
    else {r=u;}
    r = r * 0.5*10.16*cm;
    G4double theta = twopi * G4UniformRand();
    G4double x = r*std::cos(theta);
    G4double y = r*std::sin(theta);
    G4double z = (G4UniformRand()-0.5)*t0;
    fParticleGun->SetParticlePosition(G4ThreeVector(x+x0,y+y0,z+0.5*t0+z0));

  }
  else if(fSourceType == "TargetSurf" && Shape == "ThreeFourInchDisc"){
    G4double opt = G4UniformRand()*3.;

    G4double x0;
    G4double y0;
    G4double z0 = fDetector->GetTargetZ();
    G4double t0;

    // -0.756	5.472
    // -4.797	-3.607
    // 5.114	-2.778

    // x  -  y    pt samples
    G4double x1 =  -2.9329*cm; G4double y1 =  5.08*cm;
    G4double x2 =  -2.9329*cm; G4double y2 = -5.08*cm;
    G4double x3 =   5.8659*cm; G4double y3 =  0.00*cm;
    //============
    //From pictures
    // G4double x1 =  4.989*cm; G4double y1 = 2.708*cm;
    // G4double x2 = -4.762*cm; G4double y2 = 3.304*cm;
    // G4double x3 = -0.757*cm; G4double y3 =-5.653*cm;
    //=============
    //From mass measurnments
    G4double t1 = 392.7499242044*nm;
    G4double t2 = 432.4274421694*nm;  //should have a 1% error
    G4double t3 = 420.3516758322*nm;

    if(opt < 1.){
      x0 = x1;
      y0 = y1;
      t0 = t1;
    }
    else if(opt >= 1. && opt < 2.){
      x0 = x2;
      y0 = y2;
      t0 = t2;
    }
    else {
      x0 = x3;
      y0 = y3;
      t0 = t3;
    }

    G4double surfOpt = G4UniformRand();
    G4double r0 = 0.5*10.16*cm;
    G4double r = 0.5*10.16*cm;
    G4double t = t0;

    G4double dx = 0.; //how far into the surface? No idea

    G4double topA = pi*r*r;
    G4double midA =  twopi*r*t;
    G4double botA = topA;
    G4double totalA = topA + midA + botA;
    G4double theta;
    G4double u;

    topA = topA/totalA;
    midA = midA/totalA;
    botA = botA/totalA;

    G4ThreeVector position;

    if(surfOpt<topA){
      u = G4UniformRand() + G4UniformRand();
      if(u>1){r=2.-u;}
      else {r=u;}
      //r = r * G4UniformRand();
      r = r * r0-dx;
      theta = twopi * G4UniformRand();
      position = G4ThreeVector(r*std::cos(theta)+x0,r*std::sin(theta)+y0,0.5*t+z0+0.5*t0);
    }
    else if(surfOpt>topA&&surfOpt<(topA+midA)){
      t = t * G4UniformRand();
      r = r-dx;
      theta = twopi * G4UniformRand();
      position = G4ThreeVector(r*std::cos(theta)+x0,r*std::sin(theta)+y0,t+z0);
    }
    else  {
      u = G4UniformRand() + G4UniformRand();
      if(u>1){r=2.-u;}
      else {r=u;}
      //r = r * G4UniformRand();
      r = r * r0-dx;
      theta = twopi * G4UniformRand();
      position = G4ThreeVector(r*std::cos(theta)+x0,r*std::sin(theta)+y0,-0.5*t+z0+0.5*t0);
    }
    fParticleGun->SetParticlePosition(position);
  }
  else if(fSourceType == "IonImplantation" && Shape == "SiTarget"){

    //Ion beam down into the target
    direction = G4ThreeVector(0.,0.,-1.);

    //Uniform distribution around target

    G4double t0 = fDetector->GetTargetLength();
    G4double z0 = fDetector->GetTargetZ();
    G4double x0 = fDetector->GetTargetX();
    G4double y0 = fDetector->GetTargetY();
    G4double r0 = fDetector->GetTargetRadius();
    G4double r;
    G4double u = G4UniformRand() + G4UniformRand();
    if(u>1){r=2.-u;}
    else {r=u;}
    r = r0 * r;
    G4double theta = twopi * G4UniformRand();
    G4double x = r*std::cos(theta);
    G4double y = r*std::sin(theta);
    fParticleGun->SetParticlePosition(G4ThreeVector(x+x0,y+y0,t0+z0));

    // G4cout << "Particle Energy from gun = " << fParticleGun->GetParticleEnergy()/keV << " keV" << G4endl;

  }
  else if(fSourceType == "30keV_Dy_Implantation" && Shape == "AluminiumTarget"){
      // Not implimented, dont know why
  }
  else if(fSourceSpec == "0to10MeV_Uniform"){
    G4double E_rand = G4UniformRand()*10*MeV;
    fParticleGun->SetParticleEnergy(E_rand);
  }
  else if(fSourceType == "TargetVolume" && Shape == "Gaussian"){

      G4double sigma = fDetector->GetTargetRadius(); //8.30844e+00*mm;
      G4double amp = fDetector->GetTargetLength();
      G4double mean = 0.0; //leaving for future generations


      G4double z0 = fDetector->GetTargetZ();
      G4double x0 = fDetector->GetTargetX();
      G4double y0 = fDetector->GetTargetY();

      G4double theta,rad1,x,y,R,z,z_max;

      do{
        theta = twopi * G4UniformRand();
        rad1 = G4UniformRand();
        // x = 35.*sqrt(rad1)*std::cos(theta);
        // y = 35.*sqrt(rad1)*std::sin(theta);
        x = 2.*cm*sqrt(rad1)*std::cos(theta);
        y = 2.*cm*sqrt(rad1)*std::sin(theta);
        R = sqrt(x*x+y*y);

        // z = (amp+2.*um)*G4UniformRand();
        z = amp*G4UniformRand();
        z_max = amp*exp(-((R-mean)*(R-mean))/(2.*sigma*sigma));


      }
      while(z>z_max);

      fParticleGun->SetParticlePosition(G4ThreeVector(x+x0,y+y0,z+z0));

  } else {
    fParticleGun->SetParticlePosition(G4ThreeVector(0.*cm,0.*cm,0.*cm));
  }

  // direction = G4ThreeVector(x_dir,y_dir,z_dir);
  fParticleGun->SetParticleMomentumDirection(direction);

  if (!fParticleGun) {
    G4Exception("PrimaryGeneratorAction::GeneratePrimaries",
                    "InvalidSetup", FatalException,
                    "Particle gun is not initialized!");
  }

  fParticleGun->GeneratePrimaryVertex(anEvent);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

void PrimaryGeneratorAction::SetSourceType(G4String type)
{
	if (type == "TargetVolume"){
		fSourceType = type;
	}
  else if (type == "TargetSurf"){
    fSourceType = type;
  }
  else if (type == "Background_Wall"){
    fSourceType = type;
  }
  else if(type == "Background_Electrode"){
    fSourceType = type;
  }
  else if(type == "Background_All"){
    fSourceType = type;
  }
  else if(type == "Muons"){
    fSourceType = type;
  }
  else if(type == "IonImplantation"){
    fSourceType = type;
  }
  else if(type == "30keV_Dy_Implantation"){
    fSourceType = type;
  }
  else
  {
    G4cout << "   ######################### WARNING #########################"
    << "\n      Unknown SourceType: " << type
    << "\n      SourceType remains unchanged!"
    << "\n   ###########################################################\n"
    << G4endl;
  }
	// else if (type == "GammaDirect")
	// {
		// if (fSourceType == SourceType::GammaDirect)
		// {
			// return;
		// }
		// fSourceType = SourceType::GammaDirect;
		// fPrimaryParticleSet = false;
	// }
}

void PrimaryGeneratorAction::SetSourceSpectrum(G4String type)
{
	if (type == "0to10MeV_Uniform"){
		fSourceSpec = type;
	}
  else
  {
    G4cout << "   ######################### WARNING #########################"
    << "\n      Unknown SourceType: " << type
    << "\n      SourceSpectrum remains unchanged!"
    << "\n   ###########################################################\n"
    << G4endl;
  }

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
