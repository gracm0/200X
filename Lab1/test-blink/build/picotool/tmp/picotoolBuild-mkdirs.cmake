# Distributed under the OSI-approved BSD 3-Clause License.  See accompanying
# file Copyright.txt or https://cmake.org/licensing for details.

cmake_minimum_required(VERSION 3.5)

file(MAKE_DIRECTORY
  "/home/grace/200x/Lab1/test-blink/build/_deps/picotool-src"
  "/home/grace/200x/Lab1/test-blink/build/_deps/picotool-build"
  "/home/grace/200x/Lab1/test-blink/build/_deps"
  "/home/grace/200x/Lab1/test-blink/build/picotool/tmp"
  "/home/grace/200x/Lab1/test-blink/build/picotool/src/picotoolBuild-stamp"
  "/home/grace/200x/Lab1/test-blink/build/picotool/src"
  "/home/grace/200x/Lab1/test-blink/build/picotool/src/picotoolBuild-stamp"
)

set(configSubDirs )
foreach(subDir IN LISTS configSubDirs)
    file(MAKE_DIRECTORY "/home/grace/200x/Lab1/test-blink/build/picotool/src/picotoolBuild-stamp/${subDir}")
endforeach()
if(cfgdir)
  file(MAKE_DIRECTORY "/home/grace/200x/Lab1/test-blink/build/picotool/src/picotoolBuild-stamp${cfgdir}") # cfgdir has leading slash
endif()
