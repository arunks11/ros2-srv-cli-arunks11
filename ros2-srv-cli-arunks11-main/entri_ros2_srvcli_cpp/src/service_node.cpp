#include <memory>

#include "rclcpp/rclcpp.hpp"
#include "entri_ros2_srvcli_cpp/srv/robot_task.hpp"

void allocate_task(
  const std::shared_ptr<entri_ros2_srvcli_cpp::srv::RobotTask::Request> request,
  std::shared_ptr<entri_ros2_srvcli_cpp::srv::RobotTask::Response> response)
{
  // Print incoming request
  RCLCPP_INFO(rclcpp::get_logger("rclcpp"),
              "Incoming request\nTask ID: %d\nTask Name: %s",
              request->task_id,
              request->task_name.c_str());

  // Task allocation logic
  if (request->task_id % 2 == 0)
  {
    response->success = true;
    response->task_response =
      "Task " + request->task_name + " allocated successfully.";
  }
  else
  {
    response->success = false;
    response->task_response =
      "Task " + request->task_name + " rejected.";
  }
}

int main(int argc, char **argv)
{
  // Initialize ROS 2
  rclcpp::init(argc, argv);

  // Create node
  auto node = std::make_shared<rclcpp::Node>("task_allocator_service");

  // Create service
  auto service = node->create_service<entri_ros2_srvcli_cpp::srv::RobotTask>(
    "allocate_robot_task",
    &allocate_task);

  RCLCPP_INFO(rclcpp::get_logger("rclcpp"),
              "Task Allocator Service is ready.");

  // Spin node
  rclcpp::spin(node);

  // Shutdown ROS 2
  rclcpp::shutdown();
  return 0;
}