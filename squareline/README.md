# Working on the DashDisplay UI

Clone DashDisplay (or download and unzip the whole repo) and open
`squareline/SquareLine_Project.spj` in SquareLine Studio 1.6.3. Keep the
`squareline/` folder together so the images and fonts load. The project is
already set up for the 800 × 480 display, with LVGL 8.3.11 and 16-bit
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

For a fresh checkout, install Make, GCC, SDL2 and pkg-config in MSYS2
UCRT64 or MINGW64. Set `FSDASH_MSYS2_ROOT` if MSYS2 is installed outside
the locations checked by `dash.cmd`. From the repository root, fetch the
two preview dependencies once.

```powershell
git clone --depth 1 --branch v8.3.11 https://github.com/lvgl/lvgl.git deps/lvgl
git clone --depth 1 --branch release/v8.3 https://github.com/lvgl/lv_drivers.git deps/lv_drivers
```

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

The ESP32-P4 firmware also consumes `ui/filelist.txt` and the shared
dashboard renderer and demo. Commit the SquareLine project and generated
`ui/` files together.

[SquareLine's export guide](https://docs.squareline.io/docs/introduction/typical_dev/)
