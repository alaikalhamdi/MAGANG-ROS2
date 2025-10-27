# generated from ament/cmake/core/templates/nameConfig.cmake.in

# prevent multiple inclusion
if(_tsim_name_CONFIG_INCLUDED)
  # ensure to keep the found flag the same
  if(NOT DEFINED tsim_name_FOUND)
    # explicitly set it to FALSE, otherwise CMake will set it to TRUE
    set(tsim_name_FOUND FALSE)
  elseif(NOT tsim_name_FOUND)
    # use separate condition to avoid uninitialized variable warning
    set(tsim_name_FOUND FALSE)
  endif()
  return()
endif()
set(_tsim_name_CONFIG_INCLUDED TRUE)

# output package information
if(NOT tsim_name_FIND_QUIETLY)
  message(STATUS "Found tsim_name: 0.0.0 (${tsim_name_DIR})")
endif()

# warn when using a deprecated package
if(NOT "" STREQUAL "")
  set(_msg "Package 'tsim_name' is deprecated")
  # append custom deprecation text if available
  if(NOT "" STREQUAL "TRUE")
    set(_msg "${_msg} ()")
  endif()
  # optionally quiet the deprecation message
  if(NOT ${tsim_name_DEPRECATED_QUIET})
    message(DEPRECATION "${_msg}")
  endif()
endif()

# flag package as ament-based to distinguish it after being find_package()-ed
set(tsim_name_FOUND_AMENT_PACKAGE TRUE)

# include all config extra files
set(_extras "")
foreach(_extra ${_extras})
  include("${tsim_name_DIR}/${_extra}")
endforeach()
