#!/bin/bash
# PortMaster launch script for Biniax-2 (SDL2 handheld build).
# Static except the CFW's SDL2 and glibc; libs.${DEVICE_ARCH} is a hook only.

XDG_DATA_HOME=${XDG_DATA_HOME:-$HOME/.local/share}

if [ -d "/opt/system/Tools/PortMaster/" ]; then
  controlfolder="/opt/system/Tools/PortMaster"
elif [ -d "/opt/tools/PortMaster/" ]; then
  controlfolder="/opt/tools/PortMaster"
elif [ -d "$XDG_DATA_HOME/PortMaster/" ]; then
  controlfolder="$XDG_DATA_HOME/PortMaster"
else
  controlfolder="/roms/ports/PortMaster"
fi

source $controlfolder/control.txt
[ -f "${controlfolder}/mod_${CFW_NAME}.txt" ] && source "${controlfolder}/mod_${CFW_NAME}.txt"
get_controls

GAMEDIR="/$directory/ports/biniax2"
cd "$GAMEDIR"

> "$GAMEDIR/log.txt" && exec > >(tee "$GAMEDIR/log.txt") 2>&1

# Hall-of-fame and config are written cwd-relative, so they persist here.
export LD_LIBRARY_PATH="$GAMEDIR/libs.${DEVICE_ARCH}:$LD_LIBRARY_PATH"
export SDL_GAMECONTROLLERCONFIG="$sdl_controllerconfig"

# Biniax-2 speaks SDL game controller natively; gptokeyb provides the
# exit hotkey only.
$GPTOKEYB "biniax2.${DEVICE_ARCH}" &
pm_platform_helper "$GAMEDIR/biniax2.${DEVICE_ARCH}"

./biniax2.${DEVICE_ARCH}

pm_finish
