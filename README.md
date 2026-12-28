# Smart Plant Pot (Arduino / PlatformIO)

> **Note:** The code in this repository was drafted with AI assistance. Because learning full C++/IDE workflows takes time—and this is a school technology assignment where the class did not formally teach C++—I used AI to help build the baseline so I could submit on time while still using it to learn.

This is a school technology project (`Arduino-PJ_sco`) for a simple **Smart Plant Pot** using a soil moisture sensor, an LDR light sensor, a push button to switch screens, and a 16x2 I2C LCD display.

### How to Use
* **Copy & Wire:** You can copy the code from `src/main.cpp` and wire up the components directly (`A0` for soil moisture, `A1` for LDR, `D2` with `INPUT_PULLUP` for the mode button, and `0x27` I2C LCD).
* **Libraries & Fixes (DIY):** Installing or updating extra libraries (such as `LiquidCrystal_I2C`), checking board/environment settings in `platformio.ini`, and debugging build/IntelliSense issues are intentionally left for you to search, test, and fix on your own.

### Learning Note
* I'm not treating this as a finished production codebase—just a record of what I built under time constraints and what I'm learning next in embedded/C++ workflows.
