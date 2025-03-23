cmake_minimum_required(VERSION 3.16.0)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
set(EXTRA_COMPONENT_DIRS 
    ${CMAKE_CURRENT_SOURCE_DIR}/lib
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/patch/adc
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/comm/i2c
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/comm/spi
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/psu
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/bno055
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/w25qxx
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/bmp390l
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/h3lis331dl
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/sam_m10q
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/lora
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/hardware_io/pyro
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/indicator
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    
)

# Inform the build system that your main component lives in the 'src' directory.
set(PROJECT_COMPONENTS src)

project(ascent-hw-validation)
