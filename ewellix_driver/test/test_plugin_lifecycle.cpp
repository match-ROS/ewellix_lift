#include <gtest/gtest.h>
#include <hardware_interface/system_interface.hpp>
#include <pluginlib/class_loader.hpp>
#include <rclcpp/rclcpp.hpp>

// Loading and unloading must be safe even before a serial port is configured.
TEST(EwellixPlugin, UnconfiguredPluginCanBeUnloaded)
{
  rclcpp::init(0, nullptr);
  {
    pluginlib::ClassLoader<hardware_interface::SystemInterface> loader(
      "hardware_interface", "hardware_interface::SystemInterface");
    auto hardware = loader.createUniqueInstance("ewellix_driver/EwellixHardwareInterface");
    EXPECT_NE(hardware.get(), nullptr);
  }
  rclcpp::shutdown();
}
