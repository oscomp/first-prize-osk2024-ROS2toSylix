/*
 * intra.cpp
 *
 *  Created on: 2024Äê7ÔÂ23ÈÕ
 *      Author: 14609
 */






#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
using std::placeholders::_1;
using namespace std::chrono_literals;

class MyNode final : public rclcpp::Node {
public:
  MyNode()
      : Node("helloworld_cpp_intra", rclcpp::NodeOptions().use_intra_process_comms(true)), qos(10),
        count1_(0), count2_(0)
  {
    publisher_1 = create_publisher<std_msgs::msg::String>("topic1", qos);
     publisher_2 = create_publisher<std_msgs::msg::String>("topic2", qos);
    subscription_1 = create_subscription<std_msgs::msg::String>(
        "topic1", 10, std::bind(&MyNode::topic_callback_1, this, _1));
    subscription_2 = create_subscription<std_msgs::msg::String>(
        "topic2", 10, std::bind(&MyNode::topic_callback_2, this, _1));
    timer_ = create_wall_timer(100ms, std::bind(&MyNode::timer_callback, this));
    timer2_ = create_wall_timer(500ms, std::bind(&MyNode::timer_callback2, this));
  }

private:
  void timer_callback() {
    auto message = std_msgs::msg::String::UniquePtr(new std_msgs::msg::String());
    std::string str = "Publisher 2 Publishing with topic1 at " + std::to_string(count1_++) + "times";
    message->data = str;
    RCLCPP_INFO(this->get_logger(), "'%s'", message->data.c_str());
    publisher_1->publish(std::move(message));
  }
  void timer_callback2() {
    auto message = std_msgs::msg::String::UniquePtr(new std_msgs::msg::String());
    std::string str = "Publisher 2 Publishing with topic2 at " + std::to_string(count2_++) + "times";
    message->data = str;
    RCLCPP_INFO(this->get_logger(), "'%s'", message->data.c_str());
    publisher_1->publish(std::move(message));
  }
  void topic_callback_1(std_msgs::msg::String::ConstSharedPtr msg) {
    RCLCPP_INFO(this->get_logger(), "Subscriber 1 heard: '%s'", msg->data.c_str());
  }
  void topic_callback_2(std_msgs::msg::String::ConstSharedPtr msg) {
      RCLCPP_INFO(this->get_logger(), "Subscriber 2 heard: '%s'", msg->data.c_str());
  }

  rclcpp::TimerBase::SharedPtr timer_;
  rclcpp::TimerBase::SharedPtr timer2_;
  rclcpp::QoS qos;
  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_1;
  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_2;
  rclcpp::Subscription<std_msgs::msg::String>::ConstSharedPtr subscription_1;
  rclcpp::Subscription<std_msgs::msg::String>::ConstSharedPtr subscription_2;
  int count1_;
  int count2_;
};

int main(int argc, char **argv) {
  rclcpp::init(argc, argv);
  rclcpp::executors::SingleThreadedExecutor executor;
  auto node = std::make_shared<MyNode>();
  executor.add_node(node);
  executor.spin();

  // auto p = std::make_shared<Student>();
  // auto t = test();
  // sleep(2);
  return 0;
}

