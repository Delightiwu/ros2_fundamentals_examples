/*
"""
Description:
    This ROS 2 node periodically publishes "Hello World" messeges to a topic.

------
Publishing Topics:
    The channel containing th "Hello World" messages
    /cpp_example_topic - std_msgs::msg::String
Subscription Topics:
    None
------
Author: Delight Iwuchukwu
Date: December 2, 2026
*/

#include "rclcpp/rclcpp.hpp" //ROS 2 C++ Client Library
#include "std_msgs/msg/string.hpp" // Standard message type for String

using namespace std::chrono_literals; // Handles time duration

class MinimalCppPublisher : public rclcpp::Node
{
    public:
        MinimalCppPublisher() : Node("minimal_cpp_publisher"), count_(0)
        {
            // Create a publisher on the topic "topic" with a queue size of 10
            publisher_ = create_publisher<std_msgs::msg::String>(
                "/cpp_example_topic", 10);

            // Create a timer that calls the timer_callback function every 500 milliseconds
            timer_ = create_wall_timer(500ms, 
                std::bind(&MinimalCppPublisher::timer_callback, this));

            RCLCPP_INFO(get_logger(), "Publishing at 2Hz");    
        }

        void timer_callback()
        {
            // Create a new String message
            auto message = std_msgs::msg::String();
            message.data = "Hello World: " + std::to_string(count_++);

            // Publish the message to the topic
            publisher_->publish(message);
        }
    private:
        size_t count_; // Keeps track of the number of messages published
        rclcpp::Publisher<std_msgs::msg::String>::SharedPtr 
            publisher_; // Publisher object
    rclcpp::TimerBase::SharedPtr timer_; // Timer object
};

int main(int argc, char * argv[])
{
    // Initialize the ROS 2 C++ client library
    rclcpp::init(argc, argv);

    // Create an instance of the MinimalCppPublisher node
    auto minimal_cpp_publisher_node = std::make_shared<MinimalCppPublisher>();

    // Spin the node to process callbacks
    rclcpp::spin(minimal_cpp_publisher_node);

    // Shutdown the ROS 2 client library
    rclcpp::shutdown();
    return 0;
}