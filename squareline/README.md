# Working on the DashDisplay UI

Clone DashDisplay (or download and unzip the whole repo) and open
`squareline/SquareLine_Project.spj` in SquareLine Studio 1.6.3. Keep the
`squareline/` folder together so the images and fonts load. The project is
already set up for the Pi's 800 × 480 display, with LVGL 8.3.11 and 16-bit
RGB565 with byte swapping off.

## Run the Windows animation

From the repository root, run:

```powershell
.\dash.cmd preview
```

`dash.cmd` builds and loops the demo until you close the dashboard window.
Use `dash.cmd once` to play one 32-second pass and exit, or `dash.cmd build`
to compile without opening a window.

The demo shows the driver dash at rest, the HV battery screen during
precharge, ready-to-drive and an RPM sweep, a battery temperature warning
with reduced power, and an HV shutdown before returning to the driver dash.
The speed widgets are hidden in the SquareLine design. The Shutdown Debug
screen currently contains only a title.

Edit the timestamps and readings in [preview_demo.cpp](../src/preview_demo.cpp)
to change the sequence. Readings interpolate between rows. Screen, traction and
warning states change at each timestamp.

The launcher uses MSYS2 UCRT64 with Make, GCC, pkg-config and SDL2, plus
LVGL 8.3.11 and `lv_drivers` under `deps/`. Set `FSDASH_MSYS2_ROOT`
if MSYS2 is installed outside the locations checked by `dash.cmd`.

## Make a change and export it

1. Edit the driver dash or HV battery screen. Hit **Play** to see how it looks, then
   save the project.
2. Choose **Export → Export UI Files** and point it at the repo's
   [`ui/` folder](../ui/). SquareLine remembers that folder on your machine.
   The Makefile builds from `ui/`.
3. Take a quick look at `git diff` before you commit. If you rename a widget
   used by [the C++ bindings](../src/dashboard_values.cpp), update its binding
   as well. Remove orphaned generated files when a screen, image or font is
   removed from the project.

## Try it out

Once the LVGL dependencies are set up, run `make clean && make` on the Pi.
If you're on Linux with SDL2, you can also preview the dash on your desktop.

```sh
make UI_BACKEND=sdl clean && make UI_BACKEND=sdl
./fsdash
```

The Pi uses the existing CAN mappings for RPM, speed and coolant temperature.
The EV-specific readings and states display a dash until live mappings are
provided. The preview supplies synthetic values through the same UI bindings.
Commit your saved SquareLine project and the generated `ui/` files together.

[SquareLine's export guide](https://docs.squareline.io/docs/introduction/typical_dev/)
