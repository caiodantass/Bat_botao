cmake_minimum_required(VERSION 3.16)

# OneDrive path "Área de Trabalho" is UTF-8; kconfgen otherwise opens
# build/config.env as Windows cp1252 and crashes (byte 0x81).
set(ENV{PYTHONUTF8} "1")
set(ENV{PYTHONIOENCODING} "utf-8")
# ccache also chokes on that path (illegal byte sequence).
set(ENV{IDF_CCACHE_ENABLE} "0")

include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(bat_button)
