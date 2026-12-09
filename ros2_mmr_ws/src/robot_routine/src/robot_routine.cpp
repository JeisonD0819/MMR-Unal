#include <chrono>
#include <memory>
#include <string>
#include <vector>
#include <thread>
#include <atomic>
#include <cmath>
#include <mutex>

#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include "std_msgs/msg/float64_multi_array.hpp"
#include "nav_msgs/msg/odometry.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "tf2/LinearMath/Quaternion.h"
#include "tf2/LinearMath/Matrix3x3.h"

using namespace std::chrono_literals;
using std::placeholders::_1;

class MinimalPublisher : public rclcpp::Node
{
public:
  MinimalPublisher()
  : Node("routine_publisher"),
    rutina_en_curso_(false),
    secuencia_completada_(false),
    current_x_(0.0),
    current_y_(0.0),
    current_yaw_(0.0)
  {
    publisher_ = this->create_publisher<std_msgs::msg::Float64MultiArray>("arm_joints_controller/commands", 10);
    cmd_vel_publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("/cmd_vel", 10);

    odom_subscription_ = this->create_subscription<nav_msgs::msg::Odometry>(
      "/odom",
      10,
      std::bind(&MinimalPublisher::odom_callback, this, _1));

    RCLCPP_INFO(this->get_logger(), "Nodo iniciado. Avanzando hasta X >= 2.0 metros...");
  }

  ~MinimalPublisher()
  {
    if (rutina_thread_.joinable()) {
      rutina_thread_.join();
    }
  }

private:
  void publicar_puntos(const std::vector<double>& angulos)
  {
    auto message = std_msgs::msg::Float64MultiArray();
    message.data = angulos;
    this->publisher_->publish(message);
  }

  void odom_callback(const nav_msgs::msg::Odometry::SharedPtr msg)
  {
    double x = msg->pose.pose.position.x;
    double y = msg->pose.pose.position.y;

    {
      std::lock_guard<std::mutex> lock(odom_mutex_);
      current_x_ = x;
      current_y_ = y;
      tf2::Quaternion q(
        msg->pose.pose.orientation.x,
        msg->pose.pose.orientation.y,
        msg->pose.pose.orientation.z,
        msg->pose.pose.orientation.w
      );
      tf2::Matrix3x3 m(q);
      double roll, pitch;
      m.getRPY(roll, pitch, current_yaw_);
    }

    if (secuencia_completada_.load()) {
      auto stop_msg = geometry_msgs::msg::Twist();
      cmd_vel_publisher_->publish(stop_msg);
      return;
    }

    evaluar_inicio(x);

    if (!rutina_en_curso_.load()) {
      auto twist_msg = geometry_msgs::msg::Twist();
      twist_msg.linear.x = 0.1;
      twist_msg.angular.z = 0.0;
      cmd_vel_publisher_->publish(twist_msg);
    }
  }

  void get_current_pose(double &x, double &y, double &yaw)
  {
    std::lock_guard<std::mutex> lock(odom_mutex_);
    x = current_x_;
    y = current_y_;
    yaw = current_yaw_;
  }

  void evaluar_inicio(double x)
  {
    if (x >= 2.0 && !rutina_en_curso_.load() && !secuencia_completada_.load()) {
      rutina_en_curso_.store(true);

      auto stop_msg = geometry_msgs::msg::Twist();
      cmd_vel_publisher_->publish(stop_msg);

      RCLCPP_INFO(this->get_logger(), "¡Llegó a X=%.2f! Iniciando secuencia completa...", x);

      if (rutina_thread_.joinable()) {
        rutina_thread_.join();
      }
      rutina_thread_ = std::thread(&MinimalPublisher::secuencia_maestra, this);
    }
  }

  // --- SECUENCIA MAESTRA ---
  void secuencia_maestra()
  {
    RCLCPP_INFO(this->get_logger(), "--- PASO 1: Ejecutando Rutina 1 ---");
    ejecutar_rutina();

    RCLCPP_INFO(this->get_logger(), "--- PASO 2: Girando 180 grados ---");
    girar_grados(175.0, 0.5);

    RCLCPP_INFO(this->get_logger(), "--- PASO 3: Retornando hasta X = 0 ---");
    moverse_hasta_x_cero();

    RCLCPP_INFO(this->get_logger(), "--- PASO 4: Ejecutando Segunda Rutina ---");
    segunda_rutina();

    RCLCPP_INFO(this->get_logger(), "--- PASO 5: Girando 180 grados finales ---");
    girar_grados(175.0, 0.5);

    RCLCPP_INFO(this->get_logger(), "=== ¡Secuencia completa finalizada con éxito! ===");
    rutina_en_curso_.store(false);
    secuencia_completada_.store(true);
  }

  // --- MOVIMIENTOS DE LA BASE ---
  void girar_grados(double grados_objetivo, double velocidad_angular)
  {
    double initial_yaw, dummy_x, dummy_y;
    get_current_pose(dummy_x, dummy_y, initial_yaw);

    double target_rads = grados_objetivo * (M_PI / 180.0);
    double accumulated_rotation = 0.0;
    double last_yaw = initial_yaw;

    auto twist = geometry_msgs::msg::Twist();
    twist.linear.x = 0.0;
    twist.angular.z = velocidad_angular;

    while (rclcpp::ok() && std::abs(accumulated_rotation) < target_rads) {
      cmd_vel_publisher_->publish(twist);
      rclcpp::sleep_for(50ms);

      double current_yaw;
      get_current_pose(dummy_x, dummy_y, current_yaw);

      double diff = current_yaw - last_yaw;
      if (diff > M_PI) diff -= 2.0 * M_PI;
      if (diff < -M_PI) diff += 2.0 * M_PI;

      accumulated_rotation += std::abs(diff);
      last_yaw = current_yaw;
    }

    twist.angular.z = 0.0;
    cmd_vel_publisher_->publish(twist);
    rclcpp::sleep_for(1s);
  }

  void moverse_hasta_x_cero()
  {
    auto twist = geometry_msgs::msg::Twist();
    twist.linear.x = 0.2;
    twist.angular.z = 0.0;

    double x, y, yaw;
    while (rclcpp::ok()) {
      get_current_pose(x, y, yaw);

      RCLCPP_INFO_THROTTLE(this->get_logger(), *this->get_clock(), 1000, "Volviendo a X=0. Posición actual X: %.2f", x);

      if (x <= 0.05) {
        break;
      }

      cmd_vel_publisher_->publish(twist);
      rclcpp::sleep_for(50ms);
    }

    twist.linear.x = 0.0;
    cmd_vel_publisher_->publish(twist);
    rclcpp::sleep_for(1s);
  }

  // --- PRIMERA RUTINA ---
  void ejecutar_rutina()
  {
    rclcpp::sleep_for(500ms);

    std::vector<std::vector<double>> puntos = {
      {0.0, 1.3, -1.0, -0.61, 0.7},     // 0       // 1
      {0.0, 0.36, -1.0, 0.9, 0.7},      // 2
      {0.0, -0.42, -1.0, 1.5, 0.7},     // 3
      {0.0, -0.42, -1.0, 1.5, 0.1},     // 4     // 5
      {-3.14, 1.3, -1.0, -0.61, 0.1},   // 6
      {-3.14, 1.3, -1.0, 0.85, 0.1},    // 7   // 8
      {-3.14, 0.407, -1.57, 0.85, 0.1}, // 9
      {-3.14, 0.407, -1.57, 0.85, 0.7}, // 10
      {-3.14, 1.3, -1.57, 0.85, 0.7},   // 11
      {-3.14, 1.3, -1.0, -0.61, 0.7}    // 12
    };

    for (size_t i = 0; i < puntos.size(); ++i) {
      if (!rclcpp::ok()) return;
      RCLCPP_INFO(this->get_logger(), "[Rutina 1] Enviando punto %zu", i);
      publicar_puntos(puntos.at(i));
      rclcpp::sleep_for(1s);
    }

    RCLCPP_INFO(this->get_logger(), "Rutina 1 terminada.");
  }

  // --- SEGUNDA RUTINA ---
  void segunda_rutina()
  {
    rclcpp::sleep_for(1s);

    std::vector<std::vector<double>> puntos = {
      {-3.14, 1.3, -1.0, 0.85, 0.7},   // 0
      {-3.14, 0.407, -1.57, 0.85, 0.7}, // 1
      {-3.14, 0.407, -1.57, 0.85, 0.1}, // 2   // 4
      {0.0, 1.3, -1.0, -0.61, 0.1},     // 5
      {0.0, 1.3, -1.0, 0.9, 0.1},       // 6      // 7
      {0.0, -0.42, -1.0, 1.5, 0.1},     // 8
      {0.0, -0.42, -1.0, 1.5, 0.7},     // 9
      {0.0, 1.3, -1.0, -0.61, 0.7}      // 10
    };

    std::vector<double> fin_rutina_1 = {-3.14, 1.3, -1.0, -0.61, 0.7};
    RCLCPP_INFO(this->get_logger(), "[Rutina 2] Enviando posición inicial...");
    publicar_puntos(fin_rutina_1);
    rclcpp::sleep_for(1s);

    for (size_t i = 0; i < puntos.size(); ++i) {
      if (!rclcpp::ok()) return;
      RCLCPP_INFO(this->get_logger(), "[Rutina 2] Enviando punto %zu", i);
      publicar_puntos(puntos.at(i));
      rclcpp::sleep_for(1s);
    }

    rclcpp::sleep_for(3s);
    RCLCPP_INFO(this->get_logger(), "Rutina 2 terminada.");
  }

  rclcpp::Publisher<std_msgs::msg::Float64MultiArray>::SharedPtr publisher_;
  rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr cmd_vel_publisher_;
  rclcpp::Subscription<nav_msgs::msg::Odometry>::SharedPtr odom_subscription_;

  std::atomic<bool> rutina_en_curso_;
  std::atomic<bool> secuencia_completada_;
  std::thread rutina_thread_;

  std::mutex odom_mutex_;
  double current_x_;
  double current_y_;
  double current_yaw_;
};

int main(int argc, char * argv[])
{
  rclcpp::init(argc, argv);
  auto nodo = std::make_shared<MinimalPublisher>();
  rclcpp::spin(nodo);
  rclcpp::shutdown();
  return 0;
}
