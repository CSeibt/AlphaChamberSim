
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
#include "PrimaryGeneratorMessenger.hh"
#include "PrimaryGeneratorAction.hh"

#include "G4UIdirectory.hh"
#include "G4UIcmdWithAString.hh"
#include "globals.hh"
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo....

PrimaryGeneratorMessenger::PrimaryGeneratorMessenger(PrimaryGeneratorAction* prim)
	: G4UImessenger(),
	fPrimary(prim), fDirectory(0), fSetSourceTypeCmd(0), fSetSourceSpecCmd(0)
{
	fDirectory = new G4UIdirectory("/alpha/prim/");
	fDirectory->SetGuidance("PrimaryGeneratorAction commands");

	fSetSourceTypeCmd = new G4UIcmdWithAString("/alpha/prim/SourceType", this);
	fSetSourceTypeCmd->SetGuidance("Sets source type");
	fSetSourceTypeCmd->SetParameterName("SourceType", false);
	fSetSourceTypeCmd->AvailableForStates(G4State_PreInit, G4State_Idle);

	fSetSourceSpecCmd = new G4UIcmdWithAString("/alpha/prim/SourceSpectrum", this);
	fSetSourceSpecCmd->SetGuidance("Sets source spectrum type type; avalible options are 0to10MeV_Uniform");
	fSetSourceSpecCmd->SetParameterName("SourceSpectrum", false);
	fSetSourceSpecCmd->AvailableForStates(G4State_PreInit, G4State_Idle);
}


PrimaryGeneratorMessenger::~PrimaryGeneratorMessenger()
{
	delete fDirectory;
	delete fSetSourceTypeCmd;
	delete fSetSourceSpecCmd;
}


void PrimaryGeneratorMessenger::SetNewValue(G4UIcommand* command, G4String newValues)
{
	if (command == fSetSourceTypeCmd)
	{
		fPrimary->SetSourceType(newValues);
	}
	if (command == fSetSourceSpecCmd)
	{
		fPrimary->SetSourceSpectrum(newValues);
	}
}
