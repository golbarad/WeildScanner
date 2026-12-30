# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Release")
  file(REMOVE_RECURSE
  "CMakeFiles\\WeildScanner_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\WeildScanner_autogen.dir\\ParseCache.txt"
  "CMakeFiles\\camerals2_tests_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\camerals2_tests_autogen.dir\\ParseCache.txt"
  "WeildScanner_autogen"
  "camerals2_tests_autogen"
  )
endif()
