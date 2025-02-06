#!/bin/bash

# Initialize counter
counter=1

# Loop over files in natural sorted order using ls -v (version sort)
for file in $(ls -v pistol_move1_*.png); do
    # Rename the file to move_<counter>.png
    mv -- "$file" "pistol_move_${counter}.png"
    echo "Renamed $file to pistol_move_${counter}.png"
    # Increment the counter
    ((counter++))
done

