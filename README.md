# AT-EyeTracker

Repository for my Advanced Technologies project using 'Beam Eye Tracking'


## About The Project
This project is a desktop application called 'OcuKey'

![OcuKey Logo](https://media.harryskerritt.co.uk/assets/ocukey-logo.png)

OcuKey is an app designed to act as an interface for the [Beam Eye Tracker](https://beam.eyeware.tech/) software and your video games!

It allows the eyes to act as an input device and trigger certain keybinds within video games and other applications.

## Download OcuKey Below

<div style="display: inline-flex; gap: 16px;">
    <a href="https://github.com/Harry-Skerritt/AT-EyeTracker/releases/tag/v0.1.0" style="display:   inline-flex; flex-direction: row; align-items: center; gap: 8px; background-color: #aaa; padding:   8px; border-radius: 16px; text-decoration: none; color: #000; font-family: system-ui">
      <img src="https://cdn-icons-png.flaticon.com/256/2/2235.png" alt="Apple logo" width="20" height="20">
      MacOS (Apple Silicon)
  </a>

  <a href="https://github.com/Harry-Skerritt/AT-EyeTracker/releases/tag/v0.1.0" style="display: inline-flex; flex-direction: row; align-items: center; gap: 8px; background-color: #aaa; padding: 8px; border-radius: 16px; text-decoration: none; color: #000; font-family: system-ui">
      <img src="https://icones.pro/wp-content/uploads/2021/06/icone-windows-noir.png" alt="Windows logo" width="20" height="20">
      Windows
  </a>
</div>


## Demonstration

<video width="640" controls>
  <source src="https://media.harryskerritt.co.uk/videos/OcuKey_Minecraft_Test_03052025.webm" type="video/webm">
</video>


## Requirements

Requires Beam Eye Tracker >= 2.6.11 to be installed, and signed in.


## Keybinds
Below are global keybinds which can be used to interface with OcuKey even in a game.

- **ALT+SHIFT+O** - Show/Hide Overlay
- **ALT+SHIFT+T** - Start/Stop Tracking

Below are app-specific keybinds which can make using OcuKey easier

- **SUPER+I** - Import a saved config
- **SUPER+E** - Export a config
- **SUPER+ALT+P** - Save a preset
- **SUPER+ALT+1-9** Load Presets 1 through 9


## Libraries Used

- Beam Eye Tracker SDK 2.2.0 [(Link)](https://beam.eyeware.tech/developers/)
- Submodules (In git)
  - SDL3 [(Link)](https://github.com/libsdl-org/SDL.git)
  - SDL3_Image [(Link)](https://github.com/libsdl-org/SDL_Image.git)
  - ImGUI [(Link)](https://github.com/ocornut/imgui.git)


When cloning the repo, run `git submodule update --init --recursive` to install and initialise the submodules
