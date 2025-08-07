#!/bin/bash

# Icons
ICON_PLAY=""
ICON_PAUSE=""
ICON_STOPPED=""

# Desired width
MAX_LEN=10

# Left click = toggle play/pause
[ "$BUTTON" = "1" ] && mpc toggle

# Get playback status
status=$(mpc status | grep -o '\[playing\]\|\[paused\]')

# Get full file path
file=$(mpc --format %file% current)

# Format filename
if [ -n "$file" ]; then
    # Strip path and extension
    filename="${file##*/}"
    filename="${filename%.*}"

    # Trim or pad to fit MAX_LEN
    if [ "${#filename}" -gt "$MAX_LEN" ]; then
        # Truncate to 9 and add ellipsis
        filename="${filename:0:9}…"
    else
        # Pad with spaces to align
        printf -v filename "%-${MAX_LEN}s" "$filename"
    fi
else
    # No song → blank of same width
    filename=$(printf " No Media ")
fi

# Icon based on status
case "$status" in
    "[playing]") icon="$ICON_PLAY" ;;
    "[paused]")  icon="$ICON_PAUSE" ;;
    *)           icon="$ICON_STOPPED" ;;
esac

# Output: icon and formatted filename
printf "%s %s\n" "$icon" "$filename"

