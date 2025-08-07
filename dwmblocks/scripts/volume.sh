#!/bin/bash

# Handle mouse clicks (sent by dwmblocks signal)
case "$BUTTON" in
    1) pactl set-sink-mute @DEFAULT_SINK@ toggle ;;  # Left click: mute/unmute
    2) notify-send "Volume: $(pactl get-sink-volume @DEFAULT_SINK@ | grep -oP '\d+%' | head -1)" ;;  # Middle click
    3) pavucontrol & ;;  # Right click: open volume control
    4) pactl set-sink-volume @DEFAULT_SINK@ +5% ;;  # Scroll up: volume up
    5) pactl set-sink-volume @DEFAULT_SINK@ -5% ;;  # Scroll down: volume down
esac

# Get mute status and volume
muted=$(pactl get-sink-mute @DEFAULT_SINK@ | awk '{print $2}')
vol=$(pactl get-sink-volume @DEFAULT_SINK@ | grep -oP '\d+%' | head -1 | tr -d '%')

# Icons: muted, low, medium, high
if [ "$muted" = "yes" ]; then
    icon="󰝟"
    label="---%"
    printf "%s %s\n" "$icon" "$label"
else
    if [ "$vol" -le 30 ]; then
        icon=""
    elif [ "$vol" -le 70 ]; then
        icon=""
    else
        icon=""
    fi
    printf "%s %3s%%\n" "$icon" "$vol"
fi

