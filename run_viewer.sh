#!/bin/bash
# run_viewer.sh - Script pour lancer le viewer PhenoLab

cd "$(dirname "$0")"

if [ ! -f "build/phenolab-app" ]; then
    echo "Building PhenoLab..."
    cmake -B build
    cmake --build build --target phenolab-app
fi

echo "Launching PhenoLab 3D Viewer..."
./build/phenolab-app --render
