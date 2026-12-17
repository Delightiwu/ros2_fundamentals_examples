/*
@file cpp_minimal_subscriber.cpp
@author Delight Iwuchukwu
@brief Demonstrates a minimal ROS 2 C++ subscriber node that subscribes to a topic
@date December 2, 2026
*
*
*---------
* Subscription Topics:
*   String message
*   /cpp_example_topic - std_msgs::msg::String
*----------
* Publishing Topics:
*   None
*/

#include "rclcpp/rclcpp.hpp" // ROS 2 C++ client library
#include "std_msgs/msg/string.hpp" // HandlingString message type

using std::placeholders::_1; // Placeholders for callback function

class MinimalCppSubscriber : public rclcpp::Node
{
public:
    MinimalCppSubscriber() : Node("minimal_cpp_subscriber")
    {
        subscriber = create_subscription<std_msgs::msg::String>
        (
            "/cpp_example_topic", 
            10,
            std::bind(
                &MinimalCppSubscriber::topic_callback,
                this,
                _1
            )
        );
    };
    
    void topic_callback(const std_msgs::msg::String & msg) const
    {
        RCLCPP_INFO_STREAM(get_logger(), "I heard: " << msg.data.c_str());
    };

private:
    // Member variables
    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscriber;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv); // Initialize ROS 2
    auto minimal_cpp_subscriber_node = std::make_shared<MinimalCppSubscriber>(); // Create an instance of the subscriber node
    rclcpp::spin(minimal_cpp_subscriber_node); // Spin the node 

    rclcpp::shutdown(); // Shutdown ROS 2
    return 0;
};
