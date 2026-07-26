# 💡 Blink Programs

A collection of embedded homework projects for the Bettroot Academy course, built on the Arduino framework (ESP32-S3, PlatformIO).

## 📁 Project Structure

```
src/
├── homework_1_3_LED_Blinker/
├── homework_1_4_LED_Blinker_with_button/
├── main.cpp
└── config.h
```

Each homework lives in its own subfolder under `src/`. Only one homework is compiled and flashed at a time.

## 🚀 How to Run a Specific Homework

To build and check a homework separately, two things need to be switched:

1. **`src/main.cpp`** — uncomment the `#include` for the homework you want to run, and comment out the others.
2. **`platformio.ini`** — uncomment the `build_src_filter` line for the same homework, and comment out the others.

Once both match the same homework, the project will compile correctly and can be uploaded to the microcontroller.

### Example

**`main.cpp`:**
```cpp
#include "homework_1_4_LED_Blinker_with_button/blinker.h"
// #include "homework_1_3_LED_Blinker/simpleBlinker.h"

void setup() {
    programSetup();
}

void loop() {
    programLoop();
}
```

**`platformio.ini`:**
```ini
build_src_filter = +<*.cpp> +<*.h> +<homework_1_4_LED_Blinker_with_button/>
; build_src_filter = +<*.cpp> +<*.h> +<homework_1_3_LED_Blinker/>
```

## ⚠️ Note

`main.cpp` and `platformio.ini` must always point to the **same** homework folder — otherwise the build will fail with a linker error (`undefined reference to 'setup()'` or similar).
