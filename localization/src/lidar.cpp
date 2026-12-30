#include "rclcpp/rclcpp.hpp"
#include "sensor_msgs/msg/laser_scan.hpp"

using ScanMsg = sensor_msgs::msg::LaserScan; 
using std::placeholders::_1;

class Lidar : public rclcpp::Node{

    public:

    Lidar() : Node("lidar_node"){

        // Subscriber : sensorDataQos pour le mettre en best effort, et non en Reliable
        subscriber_ = this->create_subscription<ScanMsg>("/scan", rclcpp::SensorDataQoS(), std::bind(&Lidar::scan_callback, this, _1));

        // Timer pour afficher le scan_time et les angles toutes les secondes
        auto timer_duration = std::chrono::milliseconds(1000);
        timer_ = this->create_timer(timer_duration, std::bind(&Lidar::timer_callback, this));

        scan_time_ = 0;
        angle_min_ = 0;
        angle_max_ = 0;
        RCLCPP_INFO(this->get_logger(), "Lecture du lidar prête");
    }

    private:

    // callbacks functions
    void scan_callback(const ScanMsg &msg){
        scan_time_ = msg.scan_time;
        angle_min_ = msg.angle_min;
        angle_max_ = msg.angle_max;
    }

    void timer_callback(){
        RCLCPP_INFO(this->get_logger(), "angles : [%f ; %f]", angle_min_, angle_max_);
        RCLCPP_INFO(this->get_logger(), "temps entre deux scans : %f", scan_time_);
    }

    // attributes
    float scan_time_; 
    float angle_max_;
    float angle_min_;
    rclcpp::Subscription<ScanMsg>::SharedPtr subscriber_;
    rclcpp::TimerBase::SharedPtr timer_;

};

int main(int argc, char* argv[]){
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<Lidar>());
    rclcpp::shutdown();
    return 0;
}