get_filename_component(DASH_REPO "${CMAKE_CURRENT_LIST_DIR}/../../.." ABSOLUTE)
set(DASH_UI "${DASH_REPO}/ui")
set(DASHBOARD "${DASH_REPO}/squareline/dashboard")

# Compile the SquareLine export with the firmware's own LVGL component.
file(STRINGS "${DASH_UI}/filelist.txt" UI_FILES REGEX "\\.c$")
list(TRANSFORM UI_FILES PREPEND "${DASH_UI}/")

idf_component_register(
    SRCS "main.cpp" "telemetry.cpp" "display.cpp" ${UI_FILES}
         "${DASHBOARD}/dashboard_values.cpp"
         "${DASHBOARD}/preview_demo.cpp"
    INCLUDE_DIRS "." "compat"
    PRIV_INCLUDE_DIRS "${DASH_UI}" "${DASHBOARD}"
    PRIV_REQUIRES esp_driver_gpio esp_driver_i2c esp_driver_twai esp_hw_support
                  esp_lcd esp_timer
)

# Check on every build, including incremental builds that skip CMake configuration.
idf_build_get_property(python PYTHON)
set(msm_can_dir "${CMAKE_CURRENT_BINARY_DIR}/msm_can")
add_custom_target(msm_can_release
    COMMAND "${python}" "${CMAKE_CURRENT_LIST_DIR}/update_msm_can.py" "${msm_can_dir}"
    BYPRODUCTS "${msm_can_dir}/MSM_CAN.cpp" "${msm_can_dir}/MSM_CAN.hpp"
               "${msm_can_dir}/release.txt"
    VERBATIM
)
add_dependencies(${COMPONENT_LIB} msm_can_release)
target_sources(${COMPONENT_LIB} PRIVATE "${msm_can_dir}/MSM_CAN.cpp")
target_include_directories(${COMPONENT_LIB} PRIVATE "${msm_can_dir}")

idf_component_get_property(lvgl_target lvgl__lvgl COMPONENT_LIB)
target_compile_definitions(${lvgl_target} PUBLIC LV_KCONFIG_IGNORE LV_CONF_PATH=${CMAKE_CURRENT_LIST_DIR}/lv_conf.h)


# LVGL 8 headers combine enum types that GCC 15 diagnoses in C++20+.
target_compile_options(${COMPONENT_LIB} PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-Wno-deprecated-enum-enum-conversion>)
