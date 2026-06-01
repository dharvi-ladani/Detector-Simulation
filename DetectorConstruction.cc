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
//
/// \file B1/src/DetectorConstruction.cc
/// \brief Implementation of the B1::DetectorConstruction class

#include "DetectorConstruction.hh"

#include "G4Box.hh"
#include "G4Cons.hh"
#include "G4LogicalVolume.hh"
#include "G4NistManager.hh"
#include "G4PVPlacement.hh"
#include "G4SystemOfUnits.hh"
#include "G4Trd.hh"

namespace B1
{

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

G4VPhysicalVolume* DetectorConstruction::Construct()
{
  // Get nist material manager
  G4NistManager* nist = G4NistManager::Instance();

  // Envelope parameters
  //
  G4double env_sizeXY = 20 * cm, env_sizeZ = 30 * cm;
  G4Material* env_mat = nist->FindOrBuildMaterial("G4_AIR");

  // Option to switch on/off checking of volumes overlaps
  //
  G4bool checkOverlaps = true;

  //
  // World
  //
  G4double world_sizeXY = 30 * cm;
  G4double world_sizeZ = 45 * cm;
  G4Material* world_mat = nist->FindOrBuildMaterial("G4_AIR");

  auto solidWorld = new G4Box("World",  // its name
              0.5 * world_sizeXY, 0.5 * world_sizeXY, 0.5 * world_sizeZ);  // its size

  auto logicWorld = new G4LogicalVolume(solidWorld,  // its solid
                                        world_mat,  // its material
                                        "World");  // its name

  auto physWorld = new G4PVPlacement(nullptr,  // no rotation
                                     G4ThreeVector(),  // at (0,0,0)
                                     logicWorld,  // its logical volume
                                     "World",  // its name
                                     nullptr,  // its mother  volume
                                     false,  // no boolean operation
                                     0,  // copy number
                                     checkOverlaps);  // overlaps checking

  //
  // Envelope
  //
  auto solidEnv = new G4Cons("Envelope",  // its name
                            0.,20.*cm,0.,20.*cm,20*cm,0.*deg,360.*deg);  // its size

  auto logicEnv = new G4LogicalVolume(solidEnv,  // its solid
                                      env_mat,  // its material
                                      "Envelope");  // its name

  new G4PVPlacement(nullptr,  // no rotation
                    G4ThreeVector(),  // at (0,0,0)
                    logicEnv,  // its logical volume
                    "Envelope",  // its name
                    logicWorld,  // its mother  volume
                    false,  // no boolean operation
                    0,  // copy number
                    checkOverlaps);  // overlaps checking

  //
  // Shape 1(outer cylinder)
  //
  G4Material* shape1_mat = nist->FindOrBuildMaterial("G4_Pb");
  G4ThreeVector pos1 = G4ThreeVector(0,0, -1.5 * cm);

  // cuboidal section shape
  G4double detX1 = 10 * cm;
  G4double detY1 = 10 * cm;
  G4double detZ1= 1 * cm;
  
  auto solidShape1 = new G4Box("Shape1", detX1/2, detY1/2, detZ1/2);

  auto logicShape1 = new G4LogicalVolume(solidShape1,  // its solid
                                         shape1_mat,  // its material
                                         "Shape1");  // its name

  new G4PVPlacement(nullptr,  // no rotation
                    pos1,  // at position
                    logicShape1,  // its logical volume
                    "Shape1",  // its name
                    logicEnv,  // its mother  volume
                    false,  // no boolean operation
                    0,  // copy number
                    checkOverlaps);  // overlaps checking
                    
                    
   fScoringVolume = logicShape1;

  //
  // Shape 3(Anode)
  //
  
  G4Material* shape3_mat = nist->FindOrBuildMaterial("G4_Pb");
  G4ThreeVector pos3 = G4ThreeVector(0,0,0);

  
  // cuboidal section shape
  G4double detX3 = 10 * cm;
  G4double detY3 = 10 * cm;
  G4double detZ3 = 2 * cm;
  
  auto solidShape3 = new G4Box("Shape3", detX3/2, detY3/2, detZ3/2);

  auto logicShape3 = new G4LogicalVolume(solidShape3,  // its solid
                                         shape3_mat,  // its material
                                         "Shape3");  // its name


  new G4PVPlacement(nullptr,  // no rotation
                    pos3,  // at position
                    logicShape3,  // its logical volume
                    "Shape3",  // its name
                    logicEnv,  // its mother  volume
                    false,  // no boolean operation
                    0,  // copy number
                    checkOverlaps);  // overlaps checking

  fScoringVolume = logicShape3;
  
  
  // Shape 4 ( right Disc)
  G4Material* shape4_mat = nist->FindOrBuildMaterial("G4_Si");
  G4ThreeVector pos4 = G4ThreeVector(0,0, 1.25 * cm);

  
  
  // cuboidal section shape
  G4double detX4 = 10 * cm;
  G4double detY4 = 10 * cm;
  G4double detZ4 = 0.5 * cm;
  
  auto solidShape4 = new G4Box("Shape4", detX4/2, detY4/2, detZ4/2);

  auto logicShape4 = new G4LogicalVolume(solidShape4,  // its solid
                                         shape4_mat,  // its material
                                         "Shape4");  // its name


  new G4PVPlacement(nullptr,  // no rotation
                    pos4,  // at position
                    logicShape4,  // its logical volume
                    "Shape4",  // its name
                    logicEnv,  // its mother  volume
                    false,  // no boolean operation
                    0,  // copy number
                    checkOverlaps);  // overlaps checking
  fScoringVolume = logicShape4;
  
  
  
  //
  // always return the physical World
  //
  return physWorld;
}

//....oooOO0OOooo........oooOO0OOooo........oooOO0OOooo........oooOO0OOooo......

}  // namespace B1
