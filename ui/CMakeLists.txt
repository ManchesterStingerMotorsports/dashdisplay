SET(SOURCES screens/ui_driver_dash.c
    screens/ui_HVbattscreen.c
    screens/ui_Screen1.c
    screens/ui_LVscreen.c
    ui.c
    components/ui_comp_hook.c
    ui_helpers.c
    images/ui_img_rpm_lights_png.c
    fonts/ui_font_degrees.c
    fonts/ui_font_lvdegrees.c
    fonts/ui_font_LVSCREENTITLES.c
    fonts/ui_font_lvvals.c
    fonts/ui_font_percentages.c
    fonts/ui_font_powerbatteryval.c
    fonts/ui_font_powerbattrpmtitle.c
    fonts/ui_font_RPM.c
    fonts/ui_font_rpm_new_val.c
    fonts/ui_font_SDCSTATESTITLE.c
    fonts/ui_font_speedunit.c
    fonts/ui_font_speedunit2.c
    fonts/ui_font_speedunita.c
    fonts/ui_font_speedunititalic.c
    fonts/ui_font_speedunititalic2.c
    fonts/ui_font_speedunititalic3.c
    fonts/ui_font_speedunititalic4.c
    fonts/ui_font_speedval3.c
    fonts/ui_font_speedvala.c
    fonts/ui_font_speedvalue.c
    fonts/ui_font_states.c
    fonts/ui_font_states2.c
    fonts/ui_font_subtitles.c
    fonts/ui_font_subtitlevals.c)

add_library(ui ${SOURCES})
