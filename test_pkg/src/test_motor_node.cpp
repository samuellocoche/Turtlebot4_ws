/*
Ce noeud est un premier noeud test pour contrôler le turtlebot4
Il envoie une commande sur /cmd_vel
*/

#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist_stamped.hpp"

using namespace std::chrono_literals;

class TestMotor : public rclcpp::Node{

  public:

  TestMotor() : Node("TestMotor"){
    RCLCPP_INFO(this->get_logger(), "Initialisation du noeud test des moteurs");

    // Publisher
    publisher_ = this->create_publisher<geometry_msgs::msg::TwistStamped>("/cmd_vel", 10);

    // Timer
    auto _timer_callback = [this]() -> void {
        // Préparation du message à publier
        auto twist_msg = geometry_msgs::msg::TwistStamped();
        twist_msg.twist.linear.x = 100;

        // Publication du message
        publisher_->publish(twist_msg);
        RCLCPP_INFO(this->get_logger(), "Commande de vitesse envoyée !");
      };
    
    timer_ = create_timer(1s, _timer_callback);
  }

  private:

  rclcpp::Publisher<geometry_msgs::msg::TwistStamped>::SharedPtr publisher_;
  rclcpp::TimerBase::SharedPtr timer_;

};

int main(int argc, char* argv[]){
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<TestMotor>());
  rclcpp::shutdown();
  return 0;
}