# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Release")
  file(REMOVE_RECURSE
  "CMakeFiles\\button_check_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\button_check_autogen.dir\\ParseCache.txt"
  "button_check_autogen"
  )
endif()
