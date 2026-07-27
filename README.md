# wxGallery — Animated Image Gallery in C++/wxWidgets

A simple image gallery with animated transitions, written in C++ with [wxWidgets](https://www.wxwidgets.org/).

---

## Demo

![wxGallery demo](assets/gif.gif)

---

## Features

- Load multiple images (`.png`, `.jpeg`, `.jpg`) via the **File → Open...** menu
- Animated transitions between images (ease-in-out cubic) via `Animator` / `AnimatedValue`
- Automatic slideshow that advances/reverses at regular intervals
- Dot indicators showing the currently displayed image

---

## Project Structure

```text
wxGallery/
├── main.cpp                # Entry point, "Open" menu and gallery creation
├── bitmapgallery.h/.cpp     # Widget that draws and animates the images
├── animator.h/.cpp          # Timer-based animation engine
├── animatedvalue.h/.cpp     # Interpolated value with easing functions
├── assets/                  # Icons, demo gif, and sample images
└── wxGallery.sln / .vcxproj # Visual Studio project
```

---

## Requirements

- Visual Studio 2022 (or compatible) with C++ support
- [wxWidgets](https://www.wxwidgets.org/) configured for the project

---

## Build

Open `wxGallery.sln` in Visual Studio and build the desired configuration (Debug/Release, x64).

---

## Usage

1. Launch the application.
2. Go to **File → Open...** and select one or more images.
3. The gallery automatically starts the slideshow, animating the transition between images.
