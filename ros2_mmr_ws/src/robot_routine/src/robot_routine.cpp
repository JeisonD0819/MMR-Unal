#include <chrono>
#include <memory>
#include <string>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include <vector>
#include "std_msgs/msg/float64_multi_array.hpp"

using namespace std::chrono_literals;

class MinimalPublisher : public rclcpp::Node
{
public:
  MinimalPublisher()
  : Node("routine_publisher"), count_(0)
  {
    publisher_ = this->create_publisher<std_msgs::msg::Float64MultiArray>("arm_joints_controller/commands", 10);
    
    auto timer_callback =
      [this]() -> void {
        auto message = std_msgs::msg::Float64MultiArray();
        
        message.data = {0.0,1.3,-1.0,-0.61,0.7};        
        RCLCPP_INFO(this->get_logger(), "Publishing %zu commands. First value: %.2f", message.data.size(), message.data[0]);
        this->publisher_->publish(message);
	rclcpp::sleep_for(1s);

        message.data = {0.0,1.3,-1.0,0.9,0.7};
        RCLCPP_INFO(this->get_logger(), "Publishing %zu commands. First value: %.2f", message.data.size(), message.data[0]);
        this->publisher_->publish(message);
	rclcpp::sleep_for(1s);	

	message.data = {0.0,0.36,-1.0,0.9,0.7};        
        RCLCPP_INFO(this->get_logger(), "Publishing %zu commands. First value: %.2f", message.data.size(), message.data[0]);
        this->publisher_->publish(message);
	rclcpp::sleep_for(1s);

        message.data = {0.0,-0.42,-1.0,1.5,0.7};
        RCLCPP_INFO(this->get_logger(), "Publishing %zu commands. First value: %.2f", message.data.size(), message.data[0]);
        this->publisher_->publish(message);
	rclcpp::sleep_for(1s);
	
	message.data = {0.0,-0.42,-1.0,1.5,0.1};
        RCLCPP_INFO(this->get_logger(), "Publishing %zu commands. First value: %.2f", message.data.size(), message.data[0]);
        this->publisher_->publish(message);
        rclcpp::sleep_for(1s);


	message.data = {0.0,1.3,-1.0,-0.61,0.1};        
        RCLCPP_INFO(this->get_logger(), "Publishing %zu commands. First value: %.2f", message.data.size(), message.data[0]);
        this->publisher_->publish(message);
	rclcpp::sleep_for(1s);

        message.data = {-3.14,1.3,-1.0,-0.61,0.1};
        RCLCPP_INFO(this->get_logger(), "Publishing %zu commands. First value: %.2f", message.data.size(), message.data[0]);
        this->publisher_->publish(message);
	rclcpp::sleep_for(1s);
	
	message.data = {-3.14,1.3,-1.0,0.85,0.1};        
        RCLCPP_INFO(this->get_logger(), "Publishing %zu commands. First value: %.2f", message.data.size(), message.data[0]);
        this->publisher_->publish(message);
	rclcpp::sleep_for(1s);

        message.data = {-3.14,1.3,-1.57,0.85,0.1};
        RCLCPP_INFO(this->get_logger(), "Publishing %zu commands. First value: %.2f", message.data.size(), message.data[0]);
        this->publisher_->publish(message);
	rclcpp::sleep_for(1s);

        message.data = {-3.14,0.407,-1.57,0.85,0.1};        
        RCLCPP_INFO(this->get_logger(), "Publishing %zu commands. First value: %.2f", message.data.size(), message.data[0]);
        this->publisher_->publish(message);
	rclcpp::sleep_for(1s);
	
	message.data = {-3.14,0.407,-1.57,0.85,0.7};
        RCLCPP_INFO(this->get_logger(), "Publishing %zu commands. First value: %.2f", message.data.size(), message.data[0]);
        this->publisher_->publish(message);
        rclcpp::sleep_for(1s);

        message.data = {-3.14,1.3,-1.57,0.85,0.7};        
        RCLCPP_INFO(this->get_logger(), "Publishing %zu commands. First value: %.2f", message.data.size(), message.data[0]);
        this->publisher_->publish(message);
        rclcpp::sleep_for(1s);

	message.data = {-3.14,1.3,-1.0,-0.61,0.7};        
        RCLCPP_INFO(this->get_logger(), "Publishing %zu commands. First value: %.2f", message.data.size(), message.data[0]);
        this->publisher_->publish(message);
	rclcpp::sleep_for(1s);

	message.data = {0.0,1.3,-1.0,-0.61,0.7};        
        RCLCPP_INFO(this->get_logger(), "Publishing %zu commands. First value: %.2f", message.data.size(), message.data[0]);
        this->publisher_->publish(message);
        rclcpp::sleep_for(10s);

	message.data = {-3.14,1.3,-1.57,0.85,0.7};
        RCLCPP_INFO(this->get_logger(), "Publishing %zu commands. First value: %.2f", message.data.size(), message.data[0]);
        this->publisher_->publish(message);
        rclcpp::sleep_for(1s);

        message.data = {-3.14,0.407,-1.57,0.85,0.7};        
        RCLCPP_INFO(this->get_logger(), "Publishing %zu commands. First value: %.2f", message.data.size(), message.data[0]);
        this->publisher_->publish(message);
        rclcpp::sleep_for(1s);
        
        message.data = {-3.14,0.407,-1.57,0.85,0.1};
        RCLCPP_INFO(this->get_logger(), "Publishing %zu commands. First value: %.2f", message.data.size(), message.data[0]);
        this->publisher_->publish(message);
        rclcpp::sleep_for(1s);

        message.data = {-3.14,1.3,-1.57,0.85,0.1};        
        RCLCPP_INFO(this->get_logger(), "Publishing %zu commands. First value: %.2f", message.data.size(), message.data[0]);
        this->publisher_->publish(message);
        rclcpp::sleep_for(1s);

        message.data = {-3.14,1.3,-1.0,-0.61,0.7};        
        RCLCPP_INFO(this->get_logger(), "Publishing %zu commands. First value: %.2f", message.data.size(), message.data[0]);
        this->publisher_->publish(message);
        rclcpp::sleep_for(1s);

	message.data = {0.0,1.3,-1.0,-0.61,0.7};        
        RCLCPP_INFO(this->get_logger(), "Publishing %zu commands. First value: %.2f", message.data.size(), message.data[0]);
        this->publisher_->publish(message);
        rclcpp::sleep_for(10s);



      };
    timer_ = this->create_wall_timer(500ms, timer_callback);
  }

private:
  rclcpp::TimerBase::SharedPtr timer_;
  rclcpp::Publisher<std_msgs::msg::Float64MultiArray>::SharedPtr publisher_;
  size_t count_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<MinimalPublisher>());
  rclcpp::shutdown();
  return 0;
}
