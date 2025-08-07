#!/bin/bash

# Location:
LAT=""
LON=""

# Nerd Font icon for temperature
weather_icon=""

# Fetch and parse temperature from Open-Meteo API
TEMP=$(curl -s "https://api.open-meteo.com/v1/forecast?latitude=$LAT&longitude=$LON&current_weather=true&timezone=auto" | jq '.current_weather.temperature | round' 2>/dev/null)

# Output: icon and temperature only (no timestamp)
if [ -n "$TEMP" ]; then
    echo "$weather_icon ${TEMP}°C"
else
    echo "$weather_icon --°C"
fi

