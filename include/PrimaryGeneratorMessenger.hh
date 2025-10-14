
#ifndef PrimaryGeneratorMessenger_h
#define PrimaryGeneratorMessenger_h 1

#include "globals.hh"
#include "G4UImessenger.hh"

class PrimaryGeneratorAction;
class G4UIdirectory;
class G4UIcmdWithAString;

/// Messenger class that defines commands for PrimaryGeneratorAction
///
/// It implements commands:
/// - /comet/det/SourceType Ba133|GammaDirect    (see DetectorConstruction)

class PrimaryGeneratorMessenger : public G4UImessenger
{
	public:
		PrimaryGeneratorMessenger(PrimaryGeneratorAction*);
		~PrimaryGeneratorMessenger();

		virtual void SetNewValue(G4UIcommand* command, G4String newValue);

	private:
		PrimaryGeneratorAction*	fPrimary;

		G4UIdirectory*			fDirectory;
		G4UIcmdWithAString*		fSetSourceTypeCmd;
		G4UIcmdWithAString*		fSetSourceSpecCmd;
};

#endif
