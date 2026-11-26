# UE1 Blinki - ESP-IDF project (target esp32s3 = Seeed Studio XIAO ESP32S3)
#
#   idf.py set-target esp32s3
#   idf.py build
#   idf.py -p PORT flash monitor      (PORT e.g. /dev/cu.usbmodem1101, /dev/ttyACM0, COM5)
#
# These lines have to stay in this order for CMake to find ESP-IDF.
cmake_minimum_required(VERSION 3.16)
include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(ue1_blinki_idf)
