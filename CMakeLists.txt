cmake_minimum_required(VERSION 3.5 FATAL_ERROR)
project(LYSOEnergyDeposition)

# Locate Geant4
find_package(Geant4 REQUIRED)
include(${Geant4_USE_FILE})

# All headers
file(GLOB HDR
    "${PROJECT_SOURCE_DIR}/include/*.hh"
)

# All sources (explicitly list RunAction.cc)
set(SRC
    main.cc
    src/DetectorConstruction.cc
    src/PrimaryGeneratorAction.cc
    src/EventAction.cc
    src/SteppingAction.cc
    src/RunAction.cc
    src/PhysicsList.cc
)

# Define executable
add_executable(simMain
    ${SRC}
    ${HDR}
)

# Include directories
target_include_directories(simMain PRIVATE
    "${PROJECT_SOURCE_DIR}/include"
)

# Link Geant4
target_link_libraries(simMain
    ${Geant4_LIBRARIES}
)

