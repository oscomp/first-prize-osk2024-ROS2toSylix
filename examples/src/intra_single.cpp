/*
 * intra.cpp
 *
 *  Created on: 2024Äê7ÔÂ23ÈÕ
 *      Author: 14609
 */
#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include <pthread.h>
using std::placeholders::_1;
using namespace std::chrono_literals;

class MyNode final : public rclcpp::Node {
public:
  MyNode()
      : Node("helloworld_cpp_intra", rclcpp::NodeOptions().use_intra_process_comms(true)),
        count1_(0), count2_(0) {
    auto option_pub = rclcpp::PublisherOptions();
    auto option_sub = rclcpp::SubscriptionOptions();
    auto group1 = this->create_callback_group(rclcpp::CallbackGroupType::Reentrant);
    option_pub.callback_group = group1;
    option_sub.callback_group = group1;
    publisher_1 = create_publisher<std_msgs::msg::String>("topic1", 10, option_pub);
    publisher_2 = create_publisher<std_msgs::msg::String>("topic2", 10,  option_pub);
    subscription_1 = create_subscription<std_msgs::msg::String>(
        "topic1", 10, std::bind(&MyNode::topic_callback_1, this, _1), option_sub);
    subscription_2 = create_subscription<std_msgs::msg::String>(
        "topic2", 10, std::bind(&MyNode::topic_callback_2, this, _1), option_sub);
    timer_ = create_wall_timer(500ms, std::bind(&MyNode::timer_callback, this));
    timer2_ = create_wall_timer(500ms, std::bind(&MyNode::timer2_callback, this));
  }

private:
  void timer_callback() {
    auto message = std_msgs::msg::String::UniquePtr(new std_msgs::msg::String());
    message->data = std::to_string(count1_++);
    RCLCPP_INFO(this->get_logger(), "'Publisher 1: %s use threadid = %ld'", message->data.c_str(), pthread_self());
    rclcpp::sleep_for(100ms);
    publisher_1->publish(std::move(message));
  }
  void timer2_callback() {
    auto message = std_msgs::msg::String::UniquePtr(new std_msgs::msg::String());
    message->data = std::to_string(count2_++);
    RCLCPP_INFO(this->get_logger(), "'Publisher 2: %s use threadid = %ld'", message->data.c_str(), pthread_self());
    rclcpp::sleep_for(100ms);
    publisher_2->publish(std::move(message));
  }
  void topic_callback_1(std_msgs::msg::String::ConstSharedPtr msg) {
      rclcpp::sleep_for(300ms);
      RCLCPP_INFO(this->get_logger(), "'Subscription 1: %s' use threadid = %ld", msg->data.c_str(), pthread_self());
  }
  void topic_callback_2(std_msgs::msg::String::ConstSharedPtr msg) {
      rclcpp::sleep_for(300ms);
      RCLCPP_INFO(this->get_logger(), "'Subscription 2: %s' use threadid = %ld", msg->data.c_str(), pthread_self());
  }

  rclcpp::TimerBase::SharedPtr timer_;
  rclcpp::TimerBase::SharedPtr timer2_;
  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_1;
  rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_2;
  rclcpp::Subscription<std_msgs::msg::String>::ConstSharedPtr subscription_1;
  rclcpp::Subscription<std_msgs::msg::String>::ConstSharedPtr subscription_2;
  size_t count1_;
  size_t count2_;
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

