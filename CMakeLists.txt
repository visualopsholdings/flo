#   CMakeLists.txt
#
#   Author: Paul Hamilton (paul@visualops.com)
#   Date: 27-May-2024
#
#   Input file for building flo.
#
#   Licensed under [version 3 of the GNU General Public License] contained in LICENSE.
#   
#   https://github.com/visualopsholdings/flo

cmake_minimum_required(VERSION 3.5)

if(NOT DEFINED CMAKE_TOOLCHAIN_FILE AND DEFINED ENV{VCPKG_ROOT})
  set(CMAKE_TOOLCHAIN_FILE "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake"
      CACHE STRING "vcpkg toolchain file")
endif()
if(NOT DEFINED VCPKG_INSTALLED_DIR AND DEFINED ENV{VCPKG_ROOT})
  set(VCPKG_INSTALLED_DIR "/vcpkg-shared-installed"
      CACHE STRING "vcpkg install dir")
endif()

cmake_policy(SET CMP0167 NEW) # Boost

project (flo)
if (WIN32)
  find_package(reflectcpp CONFIG REQUIRED)
endif ()
if(IOS)
  find_package(Boost 1.85.0 COMPONENTS log_setup log url REQUIRED)
else()
  find_package(Boost 1.85.0 COMPONENTS program_options unit_test_framework log_setup log url REQUIRED)
  add_definitions(-DBOOST_ALL_DYN_LINK)
  enable_testing()
endif()

if(PROJECT_IS_TOP_LEVEL AND NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "" FORCE)
endif()

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# we might supoort YAML, but it isn/t linking properly on the pi4.
#set(USE_YAML ON)

if (WIN32)
  set(REFLECT_LIB reflectcpp::reflectcpp)
else ()
  set(REFLECT_LIB reflectcpp)
endif ()

include(FetchContent)

FetchContent_Declare(
  dict
  GIT_REPOSITORY https://github.com/visualopsholdings/dict.git
  GIT_TAG main
)
FetchContent_MakeAvailable(dict)

include_directories(${dict_SOURCE_DIR}/include)

FetchContent_Declare(
  dates
  GIT_REPOSITORY https://github.com/visualopsholdings/dates.git
  GIT_TAG main
)
FetchContent_MakeAvailable(dates)

include_directories(${dates_SOURCE_DIR}/include)

set(BOOSTLIBS ${Boost_LOG_SETUP_LIBRARY} ${Boost_LOG_LIBRARY} ${Boost_URL_LIBRARY})

include_directories(include)
include_directories(/usr/local/include)
link_directories(/usr/local/lib)

add_library(FloLib STATIC     
    src/processor.cpp 
    src/functions.cpp
    src/transform.cpp 
    src/state.cpp
    src/functions/if.cpp
    src/functions/true.cpp
    src/functions/dict.cpp
    src/functions/equal.cpp
    src/functions/getmember.cpp
    src/functions/setmember.cpp
    src/functions/string.cpp
    src/functions/select.cpp
    src/functions/apply.cpp
    src/functions/cur.cpp
    src/functions/pass.cpp
    src/functions/quote.cpp
    src/functions/list.cpp
    src/functions/map.cpp
    src/functions/filter.cpp
    src/functions/head.cpp
    src/functions/tail.cpp
    src/functions/length.cpp
    src/functions/stringcat.cpp
    src/functions/arg.cpp
    src/functions/getvar.cpp
    src/functions/divide.cpp
    src/functions/integer.cpp
    src/functions/subtract.cpp
    src/functions/number.cpp
    src/functions/multiply.cpp
    src/functions/add.cpp
    src/functions/convertDate.cpp
    src/functions/parseDate.cpp
    src/functions/debug.cpp
    src/functions/nextState.cpp
    src/functions/zero.cpp
    src/functions/elements.cpp
    src/functions/and.cpp
    src/functions/or.cpp
    src/functions/complete.cpp
    src/functions/nil.cpp
    src/functions/value.cpp
    src/functions/false.cpp
    src/functions/past.cpp
    src/functions/present.cpp
    src/functions/last.cpp
    src/functions/future.cpp
    src/functions/not.cpp
    src/functions/single.cpp
    src/functions/data.cpp
    src/functions/statename.cpp
    src/functions/empty.cpp
    src/functions/now.cpp
    src/functions/firstState.cpp
    src/functions/formatDate.cpp
  )
  target_link_libraries(FloLib DatesLib DictLib ${REFLECT_LIB} ${BOOSTLIBS})

set(LIBS FloLib DictLib DatesLib)

if(NOT IOS)

add_executable(flo src/flo.cpp)
  target_link_libraries(flo ${LIBS} ${Boost_UNIT_TEST_FRAMEWORK_LIBRARY} ${BOOSTLIBS} ${Boost_PROGRAM_OPTIONS_LIBRARY})

add_executable(SimpleTest test/simpletest.cpp test/utils.cpp)
  target_link_libraries(SimpleTest ${LIBS} ${Boost_UNIT_TEST_FRAMEWORK_LIBRARY} ${BOOSTLIBS})

add_test(SimpleTest SimpleTest)

add_executable(HelloWorldTest test/helloworldtest.cpp)
  target_link_libraries(HelloWorldTest ${LIBS} ${Boost_UNIT_TEST_FRAMEWORK_LIBRARY} ${BOOSTLIBS})

add_test(HelloWorldTest HelloWorldTest)

add_executable(LibTest test/libtest.cpp)
  target_link_libraries(LibTest ${LIBS} ${Boost_UNIT_TEST_FRAMEWORK_LIBRARY} ${BOOSTLIBS})

add_test(LibTest LibTest)

add_executable(ApplyTest test/applytest.cpp test/utils.cpp)
  target_link_libraries(ApplyTest ${LIBS} ${Boost_UNIT_TEST_FRAMEWORK_LIBRARY} ${BOOSTLIBS})

add_test(ApplyTest ApplyTest)

add_executable(MapTest test/maptest.cpp test/utils.cpp)
  target_link_libraries(MapTest ${LIBS} ${Boost_UNIT_TEST_FRAMEWORK_LIBRARY} ${BOOSTLIBS})

add_test(MapTest MapTest)

add_executable(FilterTest test/filtertest.cpp test/utils.cpp)
  target_link_libraries(FilterTest ${LIBS} ${Boost_UNIT_TEST_FRAMEWORK_LIBRARY} ${BOOSTLIBS})

add_test(FilterTest FilterTest)

add_executable(LengthTest test/lengthtest.cpp test/utils.cpp)
  target_link_libraries(LengthTest ${LIBS} ${Boost_UNIT_TEST_FRAMEWORK_LIBRARY} ${BOOSTLIBS})

add_test(LengthTest LengthTest)

add_executable(StringCatTest test/stringcattest.cpp test/utils.cpp)
  target_link_libraries(StringCatTest ${LIBS} ${Boost_UNIT_TEST_FRAMEWORK_LIBRARY} ${BOOSTLIBS})

add_test(StringCatTest StringCatTest)

add_executable(ArgTest test/argtest.cpp test/utils.cpp)
  target_link_libraries(ArgTest ${LIBS} ${Boost_UNIT_TEST_FRAMEWORK_LIBRARY} ${BOOSTLIBS})

add_test(ArgTest ArgTest)

add_executable(DataTest test/datatest.cpp test/utils.cpp)
  target_link_libraries(DataTest ${LIBS} ${Boost_UNIT_TEST_FRAMEWORK_LIBRARY} ${BOOSTLIBS})

add_test(DataTest DataTest)

add_executable(MathTest test/mathtest.cpp test/utils.cpp)
  target_link_libraries(MathTest ${LIBS} ${Boost_UNIT_TEST_FRAMEWORK_LIBRARY} ${BOOSTLIBS})

add_test(MathTest MathTest)

add_executable(DateTest test/datetest.cpp test/utils.cpp)
  target_link_libraries(DateTest ${LIBS} ${Boost_UNIT_TEST_FRAMEWORK_LIBRARY} ${BOOSTLIBS})

add_test(DateTest DateTest)

add_executable(EqualTest test/equaltest.cpp test/utils.cpp)
  target_link_libraries(EqualTest ${LIBS} ${Boost_UNIT_TEST_FRAMEWORK_LIBRARY} ${BOOSTLIBS})

add_test(EqualTest EqualTest)

endif()

