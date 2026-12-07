cmake_minimum_required(VERSION 3.8)
project(robot_routine)

if(CMAKE_COMPILER_IS_GNUCXX OR CMAKE_CXX_COMPILER_ID MATCHES "Clang")
  add_compile_options(-Wall -Wextra -Wpedantic)
endif()

# find dependencies
find_package(ament_cmake REQUIRED)
find_package(rclcpp REQUIRED)
find_package(std_msgs REQUIRED)


add_executable(robot_routine src/robot_routine.cpp)
ament_target_dependencies(robot_routine rclcpp std_msgs)

install(TARGETS
	robot_routine
	DESTINATION lib/${PROJECT_NAME}
)

ament_package()
