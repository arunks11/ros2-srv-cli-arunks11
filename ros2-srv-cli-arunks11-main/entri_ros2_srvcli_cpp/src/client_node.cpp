#include <chrono>
#include <cstdlib>
#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "entri_ros2_srvcli_cpp/srv/robot_task.hpp"

using namespace std::chrono_literals;

int main(int argc, char **argv)
{
  // Initialize ROS 2
  rclcpp::init(argc, argv);

  // Create node
  auto node = std::make_shared<rclcpp::Node>("task_trigger_client");

  // Create client
  auto client = node->create_client<entri_ros2_srvcli_cpp::srv::RobotTask>("allocate_robot_task");

  // Create request
  auto request = std::make_shared<entri_ros2_srvcli_cpp::srv::RobotTask::Request>();

  request->task_id = 42;
  request->task_name = "Move_To_A";

  // Wait for service
  while (!client->wait_for_service(1s))
  {
    if (!rclcpp::ok())
    {
      RCLCPP_ERROR(rclcpp::get_logger("rclcpp"), "Interrupted while waiting for the service. Exiting.");
      return 0;
    }
    RCLCPP_INFO(rclcpp::get_logger("rclcpp"), "Service not available, waiting again...");
  }

  // Send async request
  auto result = client->async_send_request(request);

  // Wait for response
  if (rclcpp::spin_until_future_complete(node, result) ==
      rclcpp::FutureReturnCode::SUCCESS)
  {
    auto response = result.get();
    RCLCPP_INFO(rclcpp::get_logger("rclcpp"),
                "Task allocation status: %s. Response: %s",
                response->success ? "True" : "False",
                response->task_response.c_str());
  }
  else
  {
    RCLCPP_ERROR(rclcpp::get_logger("rclcpp"),
                 "Failed to call service allocate_robot_task");
  }

  // Shutdown ROS 2
  rclcpp::shutdown();
  return 0;
}