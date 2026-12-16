#!/usr/bin/env bash

# Unload modules in case they're already loaded
unload_modules() {
  pactl unload-module module-remap-source
  pactl unload-module module-null-sink
  pactl unload-module module-loopback
}

# Load modules
load_modules() {
  pactl load-module module-null-sink sink_name=FestivalMic sink_properties=device.description=FestivalMic
  pactl load-module module-remap-source master=FestivalMic.monitor source_name=FestivalVirtualMic source_properties=device.description=FestivalVirtualMic
}

load_loopback_module() {
  pactl load-module module-loopback source=FestivalMic.monitor sink="$(pactl get-default-sink)"
}

festival_talk() {
    while IFS= read -r line; do
        [ -z "$line" ] && continue
        printf '\n'
        echo "$line" | PULSE_SINK=FestivalMic festival --tts
    done
}

# Set up modules
unload_modules
load_modules
load_loopback_module

# Test audio
echo "Festival is running" | PULSE_SINK=FestivalMic festival --tts
clear

# Start TTS Loop
festival_talk
