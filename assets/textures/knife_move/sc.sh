#!/bin/bash

# Initialize counter
counter=1

# Loop over files in natural sorted order using ls -v (version sort)
for file in $(ls -v knife_move*.png); do
    # Rename the file to move_<counter>.png
    mv -- "$file" "knife_move${counter}.png"
    echo "Renamed $file to knife_move${counter}.png"
    # Increment the counter
    ((counter++))
done

