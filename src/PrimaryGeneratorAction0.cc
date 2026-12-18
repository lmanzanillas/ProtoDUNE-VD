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
/// \file eventgenerator/particleGun/src/PrimaryGeneratorAction0.cc
/// \brief Implementation of the PrimaryGeneratorAction0 class
//
//
// 
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......
//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo..........

#include "PrimaryGeneratorAction0.hh"
#include "G4Event.hh"
#include "G4ParticleGun.hh"
#include "G4ParticleTable.hh"
#include "G4ParticleDefinition.hh"
#include "G4PhysicalConstants.hh"
#include "G4SystemOfUnits.hh"
#include "Randomize.hh"
#include "G4GenericMessenger.hh"
#include "G4Poisson.hh"
#include <cmath>

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........
PrimaryGeneratorAction0::PrimaryGeneratorAction0(G4ParticleGun* gun)
    : fParticleGun(gun) {
    // Set neutron energy (change this to your desired value)
    fNeutronEnergy = 2.45 * MeV;  // Example: 2.5 MeV D-T neutrons
    position = G4ThreeVector(0., 0., 0.);
    GeneratePosition();
    DefineCommands();
}

PrimaryGeneratorAction0::~PrimaryGeneratorAction0() = default;

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........
void PrimaryGeneratorAction0::DefineCommands() {
    fMessenger = std::make_unique<G4GenericMessenger>(this, "/ULALAP/pns/", "Pulsed neutron source control");

    fMessenger->DeclareProperty("rate", fNeutronRate,
        "Neutron emission rate in neutrons per second (default 1e7)")
        .SetParameterName("rate", false).SetStates(G4State_PreInit, G4State_Idle);
    fMessenger->DeclarePropertyWithUnit("duration", "us", fPulseDuration,
        "Pulse duration (default 400 us)")
        .SetParameterName("duration", false).SetStates(G4State_PreInit, G4State_Idle);
    fMessenger->DeclarePropertyWithUnit("spread", "cm", fSpread,
        "Full width of the uniform box around the source centre (default 1 cm)")
        .SetParameterName("spread", false).SetStates(G4State_PreInit, G4State_Idle);
    fMessenger->DeclareProperty("poisson", fPoisson,
        "true: Poisson fluctuation of the neutron number per pulse; false: fixed number")
        .SetParameterName("poisson", false).SetStates(G4State_PreInit, G4State_Idle);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........
void PrimaryGeneratorAction0::GeneratePosition() {
    position.set(fCentre.x() + (G4UniformRand() - 0.5) * fSpread,
                 fCentre.y() + (G4UniformRand() - 0.5) * fSpread,
                 fCentre.z() + (G4UniformRand() - 0.5) * fSpread);
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........
void PrimaryGeneratorAction0::GeneratePrimaries(G4Event* anEvent) {
    // mean number of neutrons in the pulse = rate [1/s] * duration [s]
    const G4double meanNeutrons = fNeutronRate * (fPulseDuration / second);
    const G4int neutronsPerPulse = fPoisson ? static_cast<G4int>(G4Poisson(meanNeutrons))
                                            : static_cast<G4int>(std::lround(meanNeutrons));

    G4ParticleDefinition* particleDefinition =
        G4ParticleTable::GetParticleTable()->FindParticle("neutron");

    for (G4int i = 0; i < neutronsPerPulse; ++i) {
        G4double emissionTime = G4UniformRand() * fPulseDuration;

        G4double theta = 2. * pi * G4UniformRand();
        G4double phi = std::acos(2. * G4UniformRand() - 1.);
        G4ThreeVector direction(std::sin(phi) * std::cos(theta),
                                std::sin(phi) * std::sin(theta),
                                std::cos(phi));

        // new position for each neutron
        GeneratePosition();

        G4PrimaryVertex* vertex = new G4PrimaryVertex(position, emissionTime);
        G4PrimaryParticle* particle = new G4PrimaryParticle(particleDefinition);
        particle->SetMomentumDirection(direction);
        particle->SetKineticEnergy(fNeutronEnergy);

        vertex->SetPrimary(particle);
        anEvent->AddPrimaryVertex(vertex);
    }
}
