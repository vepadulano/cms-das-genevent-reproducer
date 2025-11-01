cmake_minimum_required(VERSION 3.24 FATAL_ERROR)

project(cms_das_genevent)

#---Locate the ROOT package and defines a number of variables (e.g. ROOT_INCLUDE_DIRS)
find_package(ROOT REQUIRED COMPONENTS Tree Core RIO)

#---Include a CMake module which makes use of the previous variables and loads modules 
#   with useful macros or functions such as ROOT_GENERATE_DICTIONARY
#   For further details: https://root-forum.cern.ch/t/how-to-integrate-root-into-my-project-with-cmake/37175
#   A more modern alternative to the two lines below is in https://github.com/root-project/root/issues/8308#issuecomment-856008466
include(${ROOT_USE_FILE})

#---Add include directory of ROOT to the build
include_directories(${CMAKE_SOURCE_DIR})

ROOT_GENERATE_DICTIONARY(
  DASClassesDict
  ${CMAKE_CURRENT_SOURCE_DIR}/DASClasses.hxx
  LINKDEF ${CMAKE_CURRENT_SOURCE_DIR}/LinkDef.hxx
)

add_executable(
  test
  test.cpp DASClassesDict.cxx
)
target_link_libraries(test ${ROOT_LIBRARIES})
