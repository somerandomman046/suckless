#!/bin/sh
if [ "$BUTTON" = "1" ]; then
  # Left click → toggle language
  layout=$(setxkbmap -query | awk '/layout/ {print $2}')
  if [ "$layout" = "us" ]; then
    setxkbmap ara
  else
    setxkbmap us
  fi
fi

# Always print current layout for status bar
setxkbmap -query | awk '/layout/ { if ($2=="us") print "EN"; else if ($2=="ara") print "AR"; else print toupper($2) }'
