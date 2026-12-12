#!/bin/sh
# Regenerates src/MacroPad/app_icons.h. Edit the lists, rerun, rebuild.
set -e
cd "$(dirname "$0")/.."
out=src/MacroPad/app_icons.h
printf '#pragma once\n#include <stdint.h>\n' > "$out"
gen() { echo >> "$out"; swift tools/icon.swift "$@" >> "$out"; }
gen flag us gImage_flag_us
gen flag am gImage_flag_am
gen flag ru gImage_flag_ru
gen app /Applications/Obsidian.app gImage_obsidian
gen app "/Applications/Claude Duet.app" gImage_claude_duet
gen app /Applications/Claude.app gImage_claude
gen app /Applications/iTerm.app gImage_iterm
gen app /Applications/1Password.app gImage_1password
gen app "/Applications/Visual Studio Code.app" gImage_vscode
