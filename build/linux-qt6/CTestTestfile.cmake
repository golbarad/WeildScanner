# CMake generated Testfile for 
# Source directory: /workspaces/WeildScanner
# Build directory: /workspaces/WeildScanner/build/linux-qt6
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(dualframe_overlay "/workspaces/WeildScanner/build/linux-qt6/dualframe_tests" "-platform" "offscreen")
set_tests_properties(dualframe_overlay PROPERTIES  TIMEOUT "20" _BACKTRACE_TRIPLES "/workspaces/WeildScanner/CMakeLists.txt;100;add_test;/workspaces/WeildScanner/CMakeLists.txt;0;")
add_test(scanner_smoke "/workspaces/WeildScanner/build/linux-qt6/WeildScanner" "-platform" "offscreen" "--synthetic" "--smoke" "--quit-after-ms=1000")
set_tests_properties(scanner_smoke PROPERTIES  TIMEOUT "20" _BACKTRACE_TRIPLES "/workspaces/WeildScanner/CMakeLists.txt;102;add_test;/workspaces/WeildScanner/CMakeLists.txt;0;")
add_test(camerals2_loopback "/workspaces/WeildScanner/build/linux-qt6/camerals2_tests")
set_tests_properties(camerals2_loopback PROPERTIES  TIMEOUT "20" _BACKTRACE_TRIPLES "/workspaces/WeildScanner/CMakeLists.txt;113;add_test;/workspaces/WeildScanner/CMakeLists.txt;0;")
