cmake_minimum_required(VERSION 3.30)

set(ROOT_DIR ${CMAKE_SOURCE_DIR}/root)
include(${ROOT_DIR}/cmake/general.cmake)

project(rdn-sdk LANGUAGES CXX VERSION ${RDN_SDK_VERSION_MAJOR}.${RDN_SDK_VERSION_MINOR}.${RDN_SDK_VERSION_HOTFIX})

option(BUILD_TESTS ON)

if (${RDN_SUPPORTED_GRAPHICAL_BACKEND_VULKAN})
    include(${ROOT_DIR}/cmake/graphical_backend/vulkan.cmake)
endif()
include(${ROOT_DIR}/cmake/target_properties.cmake)
include(${ROOT_DIR}/cmake/compiler_checks/cpp.cmake)
message(STATUS "BUILD_TESTS: ${BUILD_TESTS}")

include_directories(${ROOT_DIR}/include)

set(TARGET_SOURCE_LIST
        errlib
        file_descriptor
        locale
)
set(TARGET_UTILITY rdn-utility)
add_library(${TARGET_UTILITY} STATIC ${CMAKE_SOURCE_DIR}/source/placeholder.cpp)
foreach (ITERATOR ${TARGET_SOURCE_LIST})
    add_subdirectory(${CMAKE_SOURCE_DIR}/source/${ITERATOR})
endforeach()

if (${BUILD_TESTS})
    include(CTest)
    enable_testing()
    add_subdirectory(${CMAKE_SOURCE_DIR}/tests-source)
endif()