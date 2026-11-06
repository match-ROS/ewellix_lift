cmake_minimum_required(VERSION 3.5)
project(ewellix_driver)

# Default to C++14
if(NOT CMAKE_CXX_STANDARD)
  set(CMAKE_CXX_STANDARD 14)
endif()

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic -fPIC)
endif()

find_package(ament_cmake REQUIRED)
find_package(ewellix_interfaces REQUIRED)
find_package(hardware_interface REQUIRED)
find_package(pluginlib REQUIRED)
find_package(rclcpp REQUIRED)
find_package(rclcpp_lifecycle REQUIRED)
find_package(std_msgs REQUIRED)
find_package(serial REQUIRED)

include_directories(include)
# serial predates imported CMake targets.
include_directories(SYSTEM ${serial_INCLUDE_DIRS})

set(THIS_PACKAGE_INCLUDE_DEPENDS
  ewellix_interfaces
  hardware_interface
  pluginlib
  rclcpp
  rclcpp_lifecycle
  std_msgs
)

# Link the imported targets exported by each dependency (Lyrical).
set(THIS_PACKAGE_TARGETS)
foreach(dependency IN LISTS THIS_PACKAGE_INCLUDE_DEPENDS)
  list(APPEND THIS_PACKAGE_TARGETS ${${dependency}_TARGETS})
endforeach()

# Plugin
add_library(
  ewellix_driver_plugin
  SHARED
  src/ewellix_driver_plugin/hardware_interface.cpp
)
target_link_libraries(
  ewellix_driver_plugin
  ewellix_serial
)
target_include_directories(
  ewellix_driver_plugin
  PRIVATE
  include
)
target_link_libraries(ewellix_driver_plugin
  ${THIS_PACKAGE_TARGETS}
)
pluginlib_export_plugin_description_file(hardware_interface hardware_interface_plugin.xml)

# Serial API
add_library(
  ewellix_serial
  SHARED
  src/ewellix_serial/ewellix_serial.cpp
)
target_include_directories(
  ewellix_serial
  PRIVATE
  include
)
target_link_libraries(ewellix_serial
  ${serial_LIBRARIES}
)

# Node
add_executable(
  ewellix_node
  src/ewellix_node/ewellix_node.cpp
)
target_link_libraries(
  ewellix_node
  ewellix_serial
)
target_include_directories(
  ewellix_node
  PRIVATE
  include
)
target_link_libraries(ewellix_node
  ${THIS_PACKAGE_TARGETS}
)

# INSTALL
install(
  TARGETS ewellix_driver_plugin ewellix_serial
  DESTINATION lib
)
install(
  TARGETS ewellix_node
  DESTINATION lib/${PROJECT_NAME}
)
install(
  DIRECTORY include/
  DESTINATION include
)

## EXPORTS
ament_export_include_directories(
  include
)
ament_export_libraries(
  ewellix_driver_plugin
  ewellix_serial
)
ament_export_dependencies(
  ${THIS_PACKAGE_INCLUDE_DEPENDS}
  serial
)

if(BUILD_TESTING)
  find_package(ament_cmake_gtest REQUIRED)
  ament_add_gtest(test_plugin_lifecycle test/test_plugin_lifecycle.cpp)
  target_link_libraries(test_plugin_lifecycle
    ${hardware_interface_TARGETS}
    ${pluginlib_TARGETS}
    ${rclcpp_TARGETS}
  )
endif()

ament_package()
