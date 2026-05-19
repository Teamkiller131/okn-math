# CMake generated Testfile for 
# Source directory: D:/OmniKillerNexus/modules/okn-math
# Build directory: D:/OmniKillerNexus/modules/okn-math/build
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
if(CTEST_CONFIGURATION_TYPE MATCHES "^([Dd][Ee][Bb][Uu][Gg])$")
  add_test([=[okn-math_tests]=] "D:/OmniKillerNexus/modules/okn-math/build/Debug/okn-math_tests.exe")
  set_tests_properties([=[okn-math_tests]=] PROPERTIES  _BACKTRACE_TRIPLES "D:/OmniKillerNexus/modules/okn-math/CMakeLists.txt;42;add_test;D:/OmniKillerNexus/modules/okn-math/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Rr][Ee][Ll][Ee][Aa][Ss][Ee])$")
  add_test([=[okn-math_tests]=] "D:/OmniKillerNexus/modules/okn-math/build/Release/okn-math_tests.exe")
  set_tests_properties([=[okn-math_tests]=] PROPERTIES  _BACKTRACE_TRIPLES "D:/OmniKillerNexus/modules/okn-math/CMakeLists.txt;42;add_test;D:/OmniKillerNexus/modules/okn-math/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Mm][Ii][Nn][Ss][Ii][Zz][Ee][Rr][Ee][Ll])$")
  add_test([=[okn-math_tests]=] "D:/OmniKillerNexus/modules/okn-math/build/MinSizeRel/okn-math_tests.exe")
  set_tests_properties([=[okn-math_tests]=] PROPERTIES  _BACKTRACE_TRIPLES "D:/OmniKillerNexus/modules/okn-math/CMakeLists.txt;42;add_test;D:/OmniKillerNexus/modules/okn-math/CMakeLists.txt;0;")
elseif(CTEST_CONFIGURATION_TYPE MATCHES "^([Rr][Ee][Ll][Ww][Ii][Tt][Hh][Dd][Ee][Bb][Ii][Nn][Ff][Oo])$")
  add_test([=[okn-math_tests]=] "D:/OmniKillerNexus/modules/okn-math/build/RelWithDebInfo/okn-math_tests.exe")
  set_tests_properties([=[okn-math_tests]=] PROPERTIES  _BACKTRACE_TRIPLES "D:/OmniKillerNexus/modules/okn-math/CMakeLists.txt;42;add_test;D:/OmniKillerNexus/modules/okn-math/CMakeLists.txt;0;")
else()
  add_test([=[okn-math_tests]=] NOT_AVAILABLE)
endif()
