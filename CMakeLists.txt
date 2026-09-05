######################################################################
## CMakeLists.txt --- gsModuleTemplate
## This file is part of the G+Smo library.
##
## Template for optional G+Smo modules. Copy this repository, rename
## gsModuleTemplate to your module name, and adjust the source lists.
##
## Layout: headers live in the repository root, so that
##   #include <gsModuleTemplate/gsClass.h>
## resolves when the module is checked out as optional/gsModuleTemplate.
## (No symlinks: they require Developer Mode/admin rights on Windows.)
######################################################################

project(gsModuleTemplate)

# Apply G+Smo config
include(gsConfig)

# -----------------------------------------------------------------------
# Branch 1: runtime-loadable module library (gsModuleTemplate_module)
# -----------------------------------------------------------------------
if(GISMO_BUILD_LIB AND GISMO_BUILD_MODULE_LIB)

  include(gsModuleLib)
  gismo_add_module_lib(${PROJECT_NAME} "1.0.0"
    ${CMAKE_CURRENT_SOURCE_DIR}/gsModuleTemplateEntry.cpp)

# -----------------------------------------------------------------------
# Branch 2: compiled into libgismo (legacy) or header-only
# -----------------------------------------------------------------------
else()

  aux_header_directory     (${CMAKE_CURRENT_SOURCE_DIR} ${PROJECT_NAME}_H  )
  aux_cpp_directory        (${CMAKE_CURRENT_SOURCE_DIR} ${PROJECT_NAME}_CPP)
  aux_tmpl_header_directory(${CMAKE_CURRENT_SOURCE_DIR} ${PROJECT_NAME}_HPP)

  # the runtime-module entry point (branch 1) must not end up in libgismo
  list(REMOVE_ITEM ${PROJECT_NAME}_CPP ${CMAKE_CURRENT_SOURCE_DIR}/gsModuleTemplateEntry.cpp)

  if(NOT GISMO_BUILD_LIB)
    aux_instance_directory(${CMAKE_CURRENT_SOURCE_DIR} ${PROJECT_NAME}_INS)
    if(${PROJECT_NAME}_INS)
      list(REMOVE_ITEM ${PROJECT_NAME}_CPP ${${PROJECT_NAME}_INS})
    endif()
  endif()

  add_library(${PROJECT_NAME} OBJECT
    ${${PROJECT_NAME}_H}
    ${${PROJECT_NAME}_HPP}
    ${${PROJECT_NAME}_CPP})

  set_target_properties(${PROJECT_NAME} PROPERTIES
    COMPILE_DEFINITIONS gismo_EXPORTS
    POSITION_INDEPENDENT_CODE ON
    LINKER_LANGUAGE CXX
    FOLDER "G+Smo modules")

  set(gismo_MODULES ${gismo_MODULES} $<TARGET_OBJECTS:${PROJECT_NAME}>
    CACHE INTERNAL "G+Smo modules")

endif()

install(FILES ${${PROJECT_NAME}_H} ${${PROJECT_NAME}_HPP}
  DESTINATION include/gismo/${PROJECT_NAME})

# -----------------------------------------------------------------------
# Examples (both branches); each test carries the module label
# -----------------------------------------------------------------------
aux_cpp_directory(${CMAKE_CURRENT_SOURCE_DIR}/examples FILES)
foreach(file ${FILES})
    add_gismo_executable(${file})
    get_filename_component(tarname ${file} NAME_WE)
    set_property(TEST ${tarname} PROPERTY LABELS "${PROJECT_NAME}")
    set_target_properties(${tarname} PROPERTIES FOLDER "${PROJECT_NAME}")
    install(TARGETS ${tarname} DESTINATION "${BIN_INSTALL_DIR}" COMPONENT exe OPTIONAL)
endforeach(file ${FILES})

# -----------------------------------------------------------------------
# Unittests: a standalone per-module test binary, so that this module's
# CI runs ONLY its own tests (ctest -L gsModuleTemplate), never gismo's
# native suite. The sources are also appended to gismo_UNITTESTS so the
# aggregate gismo unittest binary still covers them.
# -----------------------------------------------------------------------
aux_gs_cpp_directory(${PROJECT_SOURCE_DIR}/unittests unittests_SRCS)
set(gismo_UNITTESTS ${gismo_UNITTESTS} ${unittests_SRCS}
  CACHE INTERNAL "gismo list of unittests")

if(GISMO_BUILD_UNITTESTS AND unittests_SRCS)
  add_executable(${PROJECT_NAME}_unittests
    ${unittests_SRCS}
    ${gismo_SOURCE_DIR}/unittests/main.cpp)
  target_include_directories(${PROJECT_NAME}_unittests PRIVATE
    ${gismo_SOURCE_DIR}/optional/gsUnitTest
    ${gismo_SOURCE_DIR}/unittests)
  target_link_libraries(${PROJECT_NAME}_unittests gismo UnitTestPP)
  set_target_properties(${PROJECT_NAME}_unittests PROPERTIES
    FOLDER "${PROJECT_NAME}"
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

  foreach(file ${unittests_SRCS})
    get_filename_component(testname ${file} NAME_WE)
    add_test(NAME ${PROJECT_NAME}_${testname}
      COMMAND $<TARGET_FILE:${PROJECT_NAME}_unittests> ${testname})
    set_property(TEST ${PROJECT_NAME}_${testname}
      PROPERTY LABELS ${PROJECT_NAME})
  endforeach()
endif()

set(EXECUTABLE_OUTPUT_PATH ${CMAKE_BINARY_DIR}/bin)
