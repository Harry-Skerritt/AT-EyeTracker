# AT-EyeTracker

Repository for my Advanced Technologies project using 'Beam Eye Tracking'


## About The Project
This project is a desktop application called 'OcuKey'

![OcuKey Logo](https://media.harryskerritt.co.uk/assets/ocukey-logo.png)

OcuKey is an app designed to act as an interface for the [Beam Eye Tracker](https://beam.eyeware.tech/) software and your video games!

It allows the eyes to act as an input device and trigger certain keybinds within video games and other applications.

## Downloads
[MacOS (Apple Silicon)](https://github.com/Harry-Skerritt/AT-EyeTracker/releases/tag/v1.0.0-mac)

## Requirements

Requires Beam Eye Tracker >= 2.6.11 to be installed, and signed in.

## Keybinds
Below are global keybinds which can be used to interface with OcuKey even in a game.

- **ALT+SHIFT+O** - Show/Hide Overlay
- **ALT+SHIFT+T** - Start/Stop Tracking

Below are app-specific keybinds which can make using OcuKey easier

- **SUPER+N** - Create a new config
- **SUPER+I** - Import a saved config
- **SUPER+E** - Export/Save a config
- **SUPER+ALT+P** - Save a config as a preset
- **SUPER+ALT+1-9** Load Presets 1 through 9


## Libraries Used

- Beam Eye Tracker SDK 2.2.0 [(Link)](https://beam.eyeware.tech/developers/)
- Submodules (In git)
  - SDL3 [(Link)](https://github.com/libsdl-org/SDL.git)
  - SDL3_Image [(Link)](https://github.com/libsdl-org/SDL_Image.git)
  - ImGUI [(Link)](https://github.com/ocornut/imgui.git)


When cloning the repo, run `git submodule update --init --recursive` to install and initialise the submodules
