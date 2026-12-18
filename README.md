# Ghost Pixel Lab

Fourteen apps for a touch screen the size of a smartwatch. Two of them are big: a space game with five planets to explore, and a computer in the style of the Commodore 64 that you program in BASIC.

<p align="center">
  <img src="Media/outer_pixel_video_2.gif" width="400" alt="The space game on the device: a flight from planet to planet, each time down to a landscape with hills and lakes">
  <img src="Media/outer_pixel_video.gif" width="400" alt="The device with the sun, the planets and their orbits. Then a finger scrolls through the list of apps and starts the space game."><br>
  <a href="https://www.youtube.com/watch?v=ePTqaHAo_ig">Watch the video on YouTube</a>
</p>

Everything runs on the [Waveshare ESP32-S3-Touch-AMOLED-1.8](https://www.waveshare.com/esp32-s3-touch-amoled-1.8.htm). The board already has a display, a motion sensor, a speaker, a microphone, Wi-Fi and Bluetooth, so nothing has to be soldered. The firmware is written in C+&NoBreak;+. The game uses no 3D engine, and the BASIC computer is not an emulator. Both are drawn and calculated by the code in this repository.

[The apps](#the-apps) · [Ghost BASIC](#ghost-basic) · [Outer Pixels](#outer-pixels) · [Getting started](#getting-started) · [Writing your own app](#writing-your-own-app) · [Settings](#settings) · [Tests](#tests) · [Code overview](#code-overview)


## The apps

The device starts with a launcher. Tap an app to open it.

<p align="center">
  <img src="Media/apps_main.png" alt="Three screens of the device. The launcher with the entries Ghost BASIC, Outer Pixels and Others. Ghost BASIC with a typed program and a small ghost on a blue screen. Outer Pixels with an orange planet and two moons.">
</p>

[Ghost BASIC](#ghost-basic) and [Outer Pixels](#outer-pixels) have their own sections below. The other twelve apps are behind *Others*:

<p align="center">
  <img src="Media/apps_small.png" alt="Twelve small screens: Cube 3D, Sand, Maze Ball, Level, Piano, Echo, Music, Sensor Lab, WiFi Scan, BLE Scan, Pad Lab and Disk">
</p>

| App            | What it does                                                                          |
| -------------- | ------------------------------------------------------------------------------------- |
| **Cube 3D**    | A cube made of lines that turns with the device                                       |
| **Sand**       | Your finger pours colored sand, and tilting the device changes the direction it falls |
| **Maze Ball**  | Tilt the device to roll the ball to the green ring. Every win creates a new maze      |
| **Level**      | A spirit level that shows the angle in degrees                                        |
| **Piano**      | One octave to play with your finger                                                   |
| **Echo**       | Records up to 8 seconds while you hold the button, and plays them when you let go     |
| **Music**      | Plays MP3 files from the memory card or the internal storage                          |
| **Sensor Lab** | Live values of the motion sensor, the battery, the clock and the memory               |
| **WiFi Scan**  | Lists the Wi-Fi networks around you with their signal strength                        |
| **BLE Scan**   | Lists the Bluetooth devices around you and pairs a keyboard                           |
| **Pad Lab**    | Shows every stick and button of an Xbox controller, and lets it vibrate               |
| **Disk**       | Shows how full the memory card is, and can erase it                                   |

The screenshots were made on a PC with the real code of the apps. The sensor values, songs and networks in them are examples.

| What you want to do     | How                                         |
| ----------------------- | ------------------------------------------- |
| Go back to the launcher | Swipe down from the top edge, or press BOOT |
| Change the brightness   | Press PWR, there are three levels           |
| Switch the device off   | Hold PWR for about six seconds              |

In Ghost BASIC, the BOOT button stops the running program. Only the swipe leads back to the launcher there.


## Ghost BASIC

On a Commodore 64, you could start programming as soon as it was switched on. Ghost BASIC works the same way. It shows a blue screen with 40×25 characters, the word `READY.` and a blinking cursor. You type a program, enter `RUN`, and see what it does.

### A program in one line

```basic
10 PRINT CHR$(205.5+RND(1)); : GOTO 10
```

<p align="center">
  <img src="Media/basic_maze.png" alt="Left: the blue screen with the typed line and the command RUN. Right: the same screen, filled with diagonal lines that form a maze.">
</p>

The characters with the numbers 205 and 206 are two diagonal lines, one falling and one rising. `RND(1)` is a random number between 0 and 1, so every round picks one of the two. `GOTO 10` starts the next round. The program runs until you stop it with the BOOT button.

### Typing

There is no keyboard on the screen. You use the keyboard of your computer or a Bluetooth keyboard.

**On the computer:** Connect the device over USB and open Ghost BASIC. Then start the serial monitor of PlatformIO in the project folder:

```bash
pio device monitor
```

Whatever you type there appears on the device, and you can paste whole programs. The BOOT button stops a running program, and `Ctrl+C` closes the monitor.

**With a Bluetooth keyboard:** The keyboard has to be [paired once](#connecting-a-keyboard). `Esc` stops a running program.

As on the C64, you edit a program directly on the screen. Move the cursor up to an old line, change it and press Enter, and the line is replaced.

### How POKE controls the machine

On a C64, everything you see and hear depends on numbers in the memory. The command `POKE` writes a number to an address. Ghost BASIC uses the same addresses as the original:

<p align="center">
  <img src="Media/basic_poke.png" alt="A blue screen with a black border, a white ghost and a small red heart. Labels show the commands: POKE 53280,0 makes the border black. POKE 53281,6 makes the background blue. POKE 53248,X moves the ghost sideways. POKE 1524,83 puts a heart on the screen, and POKE 55796,10 makes it light red.">
</p>

Every character on the screen has its own address. The first one is 1024, and each row has 40 of them. Counted from 0, row 12 and column 20 is at 1024 + 12 × 40 + 20 = 1524. That is where the heart appears.

This is the program behind the picture. Enter `NEW`, paste the lines into the serial monitor and enter `RUN`, and the ghost floats across the screen:

```basic
10 PRINT CHR$(147)
20 FOR I=0 TO 62 : READ B : POKE 832+I,B : NEXT
30 POKE 2040,13 : POKE 53287,1 : POKE 53269,1
40 POKE 53280,0
50 POKE 1524,83 : POKE 55796,10
60 FOR X=24 TO 255
70 POKE 53248,X : POKE 53249,110+8*SIN(X/8)
80 T=TI
90 IF TI=T THEN 90
100 NEXT : GOTO 60
110 DATA 0,255,0,3,255,192,7,255,224,15,255,240,31,255,248,31
120 DATA 255,248,62,60,124,60,24,60,60,88,188,60,88,188,60,24
130 DATA 60,62,60,124,63,255,252,63,255,252,63,255,252,63,255,252
140 DATA 63,255,252,63,255,252,63,255,252,59,231,220,17,195,136
```

| Lines    | What they do                                                                                         |
| -------- | ---------------------------------------------------------------------------------------------------- |
| 10       | Clear the screen                                                                                     |
| 20       | Copy the shape of the ghost from the `DATA` lines to address 832                                     |
| 30       | Set up sprite 0: the shape is in block 13 (13 × 64 = 832), the color is white, and it becomes visible |
| 40 to 50 | Make the border black and draw the heart                                                             |
| 60 to 70 | Move the ghost to the right, and up and down along a sine wave                                       |
| 80 to 90 | Wait for the next tick of the clock, which ticks 60 times per second                                 |

A sprite is a small picture that moves independently of the text, and there are eight of them. Other addresses control graphics with 320×200 pixels, your own character sets, and the sound chip with three voices and a filter. The [Ghost BASIC manual](docs/GHOST_BASIC.md) explains all of this and the whole language.

### Saving programs

```basic
SAVE "GHOST"
LOAD "GHOST"
DIRECTORY
```

`DIRECTORY` lists all saved programs. They are stored as plain text in the folder `/GHOST/BASIC` on the memory card, or in the internal storage if there is no card. Save your program before you leave the app, because it is gone when you come back.

### What is different from a real C64

- There is no 6502 processor, so machine code and the games of that time do not run.
- Programs run much faster. A waiting loop like `FOR T=1 TO 300 : NEXT` is over at once. Use the clock `TI` instead, as in lines 80 and 90 above.
- The font was drawn for this project. It looks similar, but it is not the original one.

The manual also lists [what is still missing](docs/GHOST_BASIC.md#8-what-doesnt-work-yet).


## Outer Pixels

You fly a spaceship through a small solar system, in the style of the game *Outer Wilds*. The planets, moons and comets move along their orbits all the time. You can dive into the atmosphere of every planet and fly over its landscape.

<p align="center">
  <img src="Media/solar_system.svg" alt="The sun Helion in the middle. Around it the planets Sylara with the moon Mica, Ione, Brontes with the moons Cinder and Ash, Caelum with the moon Flint, and Astrea with the moon Dust. In between are the four comets Wisp, Tine, Shard and Vane."><br>
  <sub>The solar system with the values from the code. Sizes and distances are to scale.</sub>
</p>

- **Planets:** Close to the ground, the view changes from space to the landscape. Climb high enough and you are back in space.
- **Moons:** They are too small for a landscape, but you can land on them. Touch the ground slowly, or you bounce off. A moon carries you along until you take off again.
- **Gravity:** The sun, the planets and the moons all pull on your ship at the same time.

### Controls

| In space                     | Xbox controller | Touch                             | Keyboard    |
| ---------------------------- | --------------- | --------------------------------- | ----------- |
| Steer                        | Left stick      | Hold and drag                     | Arrow keys  |
| Roll                         | Right stick     |                                   | `Q` and `E` |
| Accelerate                   | RT              | Hold, full thrust after a second  | `W`         |
| Brake                        | LT              | Let go                            | `S`         |
| Choose a target, or take off | A               | Tap the bottom left corner        | `A`         |
| Show the orbits              | Y               |                                   | `Y`         |

| Above a landscape | Xbox controller            | Touch         | Keyboard             |
| ----------------- | -------------------------- | ------------- | -------------------- |
| Turn              | Left stick, left and right | Drag sideways | Left and right arrow |
| Climb             | Pull the left stick down   | Drag up       | Up arrow             |
| Faster and slower | RT and LT                  |               | `W` and `S`          |
| Back to space     | B, or climb                | Climb         | `B`, or climb        |

The target is whatever is in the crosshair. Its name and its distance appear at the bottom of the screen. If it is out of view, a green dot shows the direction.

The keys work in the [serial monitor](#typing), and on a Bluetooth keyboard once it has connected in Ghost BASIC. While a controller is connected, the game ignores touch and keys.

### From space to the ground

<p align="center">
  <img src="Media/approach.png" alt="Four pictures of an approach to the planet Brontes. In space, 85 above the ground, the planet is a ball. At 27, the sky has turned orange. Then clouds cover the screen. After that, the view shows green hills and a lake under an orange sky.">
</p>

The game has two separate renderers, one for space and one for landscapes. The clouds hide the moment in which they change over. The landscape is calculated by the other processor core during the approach, so the flight does not have to stop for it.

### How a landscape is drawn

There is no 3D model of the landscape, only a map with 256×256 cells. Each cell has a height and a color for water, sand, grass, rock or snow. The map is made of random numbers that always start from the same value for each planet. So every planet looks different, but stays the same on every visit. The map repeats in all directions, and you never reach an edge.

<p align="center">
  <img src="Media/landscape.png" alt="Left: the map from above with the camera, its field of view and three numbered lines at different distances. Right: the picture after 20, 30, 73 and all 104 steps. First there is only a hill in front, then the mountain appears, then the lake behind it, and finally the distant mountains.">
</p>

The picture is drawn from near to far, in 104 steps. Each step takes one line of the map. For each point on this line, the program works out how high the ground appears on the screen, and fills the column from there down to what is already drawn. If the ground is lower than that, it is hidden behind a hill and skipped. The lake in picture 3 shows this: the part behind the mountain is missing.

Distant ground fades into the color of the sky. The technique is known from the helicopter game *Comanche* (1992).

### How a planet is drawn

In space, every planet is a circle. Its size depends on the distance, and the brightness of each pixel depends on the direction of the sun. This gives every planet a day side and a night side. The circles are drawn from far to near, so that close ones cover distant ones. When a planet gets very large, two or three pixels in each direction share one value to keep the game fast.


## Getting started

### What you need

| Part                                               | What for                                         |
| -------------------------------------------------- | ------------------------------------------------ |
| Waveshare ESP32-S3-Touch-AMOLED-1.8, **version 1** | Everything                                       |
| USB-C cable                                        | Uploading the firmware, typing from the computer |
| Bluetooth keyboard (optional)                      | Ghost BASIC without a computer                   |
| Xbox controller (optional)                         | Outer Pixels                                     |
| microSD card (optional)                            | More space for programs and music                |
| 3.7 V LiPo battery with an MX1.25 plug (optional)  | Use without a cable                              |

**Check the version of the board.** Since May 30, 2026, Waveshare ships version 2, which has a different display driver (CO5300) and a different touch chip (CST820). This firmware only supports version 1 with the SH8601 and the FT3168. The label on the back shows the version, see the [documentation of the manufacturer](https://docs.waveshare.com/ESP32-S3-Touch-AMOLED-1.8).

### Uploading the firmware

Install [PlatformIO](https://platformio.org/install), either as an extension for VS Code or on the command line. Connect the board over USB, then build and upload the firmware:

```bash
git clone https://github.com/GhostlyActive/Ghost-Pixel-Lab.git
cd Ghost-Pixel-Lab
pio run -t upload
```

The first build takes a while, because PlatformIO downloads the compiler and the libraries. With the extension, open the project folder in VS Code and use the terminal of PlatformIO for these commands, because other terminals do not know `pio`. If it cannot connect to the board, hold the BOOT button while you plug in the cable, and try again.

### Connecting a keyboard

1. Open *Others* and then *BLE Scan*.
2. Switch the keyboard to pairing mode and hold it close to the device. Keyboards are at the top of the list, followed by the closest devices.
3. Tap the keyboard. The device checks that it really is a keyboard and remembers it.

From then on, it connects by itself when you open Ghost BASIC. Please note:

- The ESP32-S3 only supports Bluetooth Low Energy. A keyboard that uses the older Bluetooth Classic does not show up in the list and cannot be used.
- The letters are arranged as on a US keyboard, and some signs are where the C64 has them. Shift and 2 types a quotation mark, Shift and the second key to the right of P types `*`.

### Connecting an Xbox controller

Open *Outer Pixels* or *Pad Lab* and hold the pair button of the controller until its logo blinks fast. This works with the controllers of the Xbox Series X and S. The controller of the Xbox One S (model 1708) works too, but needs an update with the app *Xbox Accessories* on Windows first.

### Memory card and music

Insert the card before you switch the device on, because it only looks for one at the start. Use a microSD card with the FAT32 format. Cards with up to 32 GB usually have it. Larger ones mostly come with exFAT, which the device cannot read. It leaves such a card untouched and uses the internal storage instead, so format the card as FAT32 on your computer first.

Copy your MP3 files to the top folder of the card, and they appear in the Music app. Without a card, put them into the folder [`data`](data) and upload them to the internal storage, which has room for about 3 MB:

```bash
pio run -t uploadfs
```

This replaces everything in the internal storage, including the BASIC programs and the paired keyboard saved there.


## Writing your own app

An app is a class with two main functions. `update` does the calculations, `render` draws the picture. Both are called once per frame. This complete app shows a ball that follows your finger:

```cpp
// src/apps/ball.h
#pragma once
#include "core/app.h"

namespace apps {

class Ball final : public core::App {
public:
    const char* name() const override { return "Ball"; }
    const char* info() const override { return "follows your finger"; }

    void update(const core::Input& in, float dt) override {
        if (in.pressed) {
            x_ = in.x;
            y_ = in.y;
        } else if (y_ < 428) {
            y_ += 300 * dt;   // falls down when you let go
        }
    }

    void render(board::gfx::Surface& s) override {
        s.clear(0x0000);
        s.filledCircle(int(x_), int(y_), 20, 0x07FF);
    }

private:
    float x_ = 184, y_ = 100;
};

} // namespace apps
```

To add it, put three lines into [`src/main.cpp`](src/main.cpp), each next to the matching lines of the other apps:

```cpp
#include "apps/ball.h"
apps::Ball          ballApp;
core::manager::add(ballApp);
```

After the upload, the app is in the launcher under *Others*. The [Developer Guide](docs/GUIDE.md) shows how to use touch, the motion sensor, sound, files, Wi-Fi, Bluetooth and the controller. This project is a playground, so apps and functions can still change.

### What happens in one frame

One frame has 368×448 pixels with two bytes each, which is 330 KB. Sending it to the display takes at least 8 ms. The processor has two cores that share the work:

<p align="center">
  <img src="Media/frame_timing.svg" alt="Top: a single core draws a frame, then sends it, then draws the next one. It finishes three frames. Bottom: core 1 draws the next frame while core 0 sends the previous one. In the same time, four frames are finished.">
</p>

While core 1 draws a frame, core 0 sends the one before it. Each of them works with its own frame buffer, and after every frame they swap. This leads to two rules for your own app:

- **Always draw the whole picture.** The buffer still contains the frame before the last one.
- **Never wait in `update`.** A `delay()` stops the whole device. Use `dt` instead, the time since the last frame in seconds.


## Settings

The settings for all apps are in [`src/config.h`](src/config.h):

| Setting            | Default      | Meaning                                                  |
| ------------------ | ------------ | -------------------------------------------------------- |
| `BRIGHTNESS_STEPS` | 255, 140, 50 | Brightness levels of the PWR button                      |
| `DEFAULT_VOLUME`   | 30           | Volume after switching on, from 0 to 100                 |
| `BOOT_BUTTON_HOME` | `true`       | The BOOT button leads back to the launcher               |
| `SWIPE_HOME`       | `true`       | The swipe from the top edge leads back to the launcher   |
| `PAD_DEADZONE`     | 0.10         | How far a stick has to move before it counts (0 to 1)    |
| `STATS_LOG_MS`     | 0 (off)      | Interval in ms for showing the frame rate in the monitor |

**Are the characters in Ghost BASIC too small?** Set `LANDSCAPE` to `true` in [`src/apps/ghost_basic/screen.cpp`](src/apps/ghost_basic/screen.cpp). The picture is then turned sideways and 1.4 times as large.


## Tests

Ghost BASIC and Outer Pixels can be tested on a computer without the board. This takes a few seconds and needs Bash and a C+&NoBreak;+ compiler (`g++`):

```bash
./test/ghost_basic/run.sh
./test/outer_pixels/run.sh
```

The first script runs 298 checks of the BASIC language, the editor, the keyboard, the graphics and the sound chip. The second one runs 35 checks of the orbits, the flight, the landscapes and both renderers. They cannot test the hardware itself, such as the display, Bluetooth and the memory card.


## Code overview

| Folder or file                                    | Content                                                                        |
| ------------------------------------------------- | ------------------------------------------------------------------------------ |
| [`src/main.cpp`](src/main.cpp)                    | Starts the hardware and registers the apps                                     |
| [`src/apps/`](src/apps)                           | The apps, one `.cpp` and one `.h` file each                                    |
| [`src/apps/ghost_basic/`](src/apps/ghost_basic)   | BASIC, editor, screen, graphics chip and sound chip                            |
| [`src/apps/outer_pixels/`](src/apps/outer_pixels) | Orbits, ship, landscapes and both renderers                                    |
| [`src/core/`](src/core)                           | Launcher, frame loop, files, keyboard, controller and sound                    |
| [`src/board/`](src/board)                         | Drivers for the parts of the board                                             |
| [`data/`](data)                                   | Files for the internal storage                                                 |
| [`docs/`](docs)                                   | [Ghost BASIC manual](docs/GHOST_BASIC.md) and [Developer Guide](docs/GUIDE.md) |
| [`test/`](test)                                   | Tests for the computer                                                         |

A good starting point is `tick` in [`src/core/app_manager.cpp`](src/core/app_manager.cpp). It shows one complete frame, from reading the touch screen to sending the picture.

The parts of the board and their drivers:

| Part                     | Chip                                                 | Driver                                   |
| ------------------------ | ---------------------------------------------------- | ---------------------------------------- |
| Processor                | ESP32-S3R8, 2 × 240 MHz, 8 MB PSRAM, 16 MB flash     |                                          |
| Display, 368×448 pixels  | SH8601                                               | [`display.cpp`](src/board/display.cpp)   |
| Touch screen             | FT3168                                               | [`touch.cpp`](src/board/touch.cpp)       |
| Motion sensor            | QMI8658                                              | [`imu.cpp`](src/board/imu.cpp)           |
| Speaker and microphone   | ES8311                                               | [`audio.cpp`](src/board/audio.cpp)       |
| Battery and PWR button   | AXP2101                                              | [`power.cpp`](src/board/power.cpp)       |
| Clock                    | PCF85063                                             | [`rtc.cpp`](src/board/rtc.cpp)           |
| Reset of display, touch  | TCA9554                                              | [`expander.cpp`](src/board/expander.cpp) |
| Storage                  | microSD slot and flash                               | [`storage.cpp`](src/board/storage.cpp)   |


## License

The project is released under the [MIT License](LICENSE). The libraries that PlatformIO downloads for the build have their own licenses.
