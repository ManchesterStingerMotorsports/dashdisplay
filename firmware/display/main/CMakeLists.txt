get_filename_component(DASH_REPO "${CMAKE_CURRENT_LIST_DIR}/../../.." ABSOLUTE)
set(DASH_UI "${DASH_REPO}/ui")

# The existing desktop build consumes SquareLine's source manifest in its own
# build. Read the same manifest here without creating a second LVGL library.
file(STRINGS "${DASH_UI}/filelist.txt" UI_FILES REGEX "\\.c$")
list(TRANSFORM UI_FILES PREPEND "${DASH_UI}/")

idf_component_register(
    SRCS "main.cpp" "telemetry.cpp" "display.cpp" ${UI_FILES}
         "${DASH_REPO}/src/dashboard_values.cpp"
         "${DASH_REPO}/src/preview_demo.cpp"
    INCLUDE_DIRS "." "compat"
    PRIV_INCLUDE_DIRS "${DASH_UI}" "${DASH_REPO}/include"
    PRIV_REQUIRES esp_driver_gpio esp_driver_i2c esp_driver_twai esp_hw_support
                  esp_lcd esp_timer
)

# MSM_CAN v1.1.0. Compile the library without its example app_main.
include(FetchContent)
FetchContent_Declare(msm_can
    GIT_REPOSITORY https://github.com/ManchesterStingerMotorsports/MSM_CAN.git
    GIT_TAG 2257cd79c3e300bd5148132bfa4802234d5f76b7
)
FetchContent_MakeAvailable(msm_can)
target_sources(${COMPONENT_LIB} PRIVATE "${msm_can_SOURCE_DIR}/main/MSM_CAN.cpp")
target_include_directories(${COMPONENT_LIB} PRIVATE "${msm_can_SOURCE_DIR}/main")

idf_component_get_property(lvgl_target lvgl__lvgl COMPONENT_LIB)
target_compile_definitions(${lvgl_target} PUBLIC LV_KCONFIG_IGNORE LV_CONF_PATH=${CMAKE_CURRENT_LIST_DIR}/lv_conf.h)


# LVGL 8 headers combine enum types that GCC 15 diagnoses in C++20+.
target_compile_options(${COMPONENT_LIB} PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-Wno-deprecated-enum-enum-conversion>)
