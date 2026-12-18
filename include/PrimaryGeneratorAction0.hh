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
/// \file eventgenerator/particleGun/include/PrimaryGeneratorAction0.hh
/// \brief Definition of the PrimaryGeneratorAction0 class
//
//
// 
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo...... 
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#ifndef PrimaryGeneratorAction0_h
#define PrimaryGeneratorAction0_h 1

#include "G4VUserPrimaryGeneratorAction.hh"
#include "G4PrimaryVertex.hh"
#include "globals.hh"
#include "G4ThreeVector.hh"
#include "G4SystemOfUnits.hh"
#include <memory>

class G4ParticleGun;
class G4Event;
class G4GenericMessenger;

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

class PrimaryGeneratorAction0
{
  public:
    PrimaryGeneratorAction0(G4ParticleGun*);
   ~PrimaryGeneratorAction0();

  public:
    void GeneratePrimaries(G4Event*);
    void GeneratePosition();

    // set from PrimaryGeneratorAction when /ULALAP/gun/position and /ULALAP/gun/sourceEnergy are used
    void SetCentre(const G4ThreeVector& c) { fCentre = c; }
    void SetNeutronEnergy(G4double e)      { fNeutronEnergy = e; }

  private:
    void DefineCommands();

    G4ParticleGun*  fParticleGun = nullptr;
    G4ThreeVector position;
    G4double fNeutronEnergy;  // Neutron kinetic energy (e.g., 2.45 MeV)

    G4ThreeVector fCentre = G4ThreeVector(-20.*cm, -580.*cm, 190.*cm);  // centre of the source
    G4double fSpread       = 1.*cm;      // full width of the uniform box around the centre
    G4double fNeutronRate  = 1.0e7;      // neutrons per second (DD generator)
    G4double fPulseDuration = 400.*microsecond;
    G4bool   fPoisson      = true;       // Poisson fluctuation of the number of neutrons per pulse

    std::unique_ptr<G4GenericMessenger> fMessenger;
};

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

#endif
