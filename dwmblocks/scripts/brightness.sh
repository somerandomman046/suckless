#!/bin/bash

current=$(brightnessctl get)
max=$(brightnessctl max)
brightness=$(( 100 * current / max ))

if [ "$brightness" -le 25 ]; then
    icon="󰃝"
elif [ "$brightness" -le 50 ]; then
    icon="󰃞"
elif [ "$brightness" -le 75 ]; then
    icon="󰃟"
else
    icon="󰃠"
fi

# Fixed-width output: icon + right-aligned percentage
printf "%s %3s%%\n" "$icon" "$brightness"
