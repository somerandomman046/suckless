#!/bin/bash

# Nerd Font Icons
ICON_WIFI_FULL="󰤨"
ICON_WIFI_3="󰤥"
ICON_WIFI_2="󰤢"
ICON_WIFI_1="󰤟"
ICON_ETH="󰈁"
ICON_DISCONNECTED="󰖪"

# Handle click: Open nmtui in st
if [ "$BUTTON" = "1" ]; then
    st -e nmtui &
    exit
fi

ACTIVE_TYPE=$(nmcli -t -f TYPE,STATE device | awk -F: '$2 == "connected" {print $1}' | head -n 1)

if [ "$ACTIVE_TYPE" = "wifi" ]; then
    SIGNAL=$(nmcli -t -f active,signal dev wifi | awk -F: '$1 == "yes" {print $2}')

    if [ "$SIGNAL" -ge 75 ]; then
        ICON="$ICON_WIFI_FULL"
    elif [ "$SIGNAL" -ge 50 ]; then
        ICON="$ICON_WIFI_3"
    elif [ "$SIGNAL" -ge 25 ]; then
        ICON="$ICON_WIFI_2"
    else
        ICON="$ICON_WIFI_1"
    fi

    echo "$ICON ($SIGNAL%)"

elif [ "$ACTIVE_TYPE" = "ethernet" ]; then
    echo "$ICON_ETH Ethernet"

else
    echo "$ICON_DISCONNECTED Disconnected"
fi

