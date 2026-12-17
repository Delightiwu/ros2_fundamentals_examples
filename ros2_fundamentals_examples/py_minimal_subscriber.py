#!/usr/bin/env python3

"""

Description:
    This ROS 2 node subscribes to a "Hello World" messages.

------
Publishing Topics:
    None
------
Subscription Topics:
    The channel containing the "Hello World" messages
    /py_example_topic - std_msgs/String

------
Author: Delight Iwuchukwu
Date: December 2, 2026

"""
import rclpy # Import the ROS 2 client library for python
from rclpy.node import Node # Import the Node class, used for creating nodes

from std_msgs.msg import String # Import String message type for ROS 2

class MinimalPySubscriber(Node):
    """Create a minimal subscriber node.

    """
    def __init__(self):
        """ Create a custom node class for subscribing to messages
        """
        # Initialize the node with a Name
        super().__init__('minimal_py_subscriber')

        #Create a subscriber on the topic with a queue size of 10 messages
        self.subscriber_1 = self.create_subscription(
            String,
            '/py_example_topic',
            self.listener_callback,
            10)

    def listener_callback(self, msg):
        """Callback function executed when a message is received
        """
        # Log a message indicating the message has been received
        self.get_logger().info(f'I heard: "{msg.data}"')

def main(args=None):
    """Main function to run the subscriber node
    """
    # Initialize the ROS 2 Python client library
    rclpy.init(args=args)

    # Create an instance of the MinimalPySubscriber class
    minimal_py_subscriber = MinimalPySubscriber()

    # Spin the node so the callback function is called when messages are received
    rclpy.spin(minimal_py_subscriber)

    # Destroy the node explicitly (optional)
    minimal_py_subscriber.destroy_node()

    # Shutdown the ROS 2 Python client library
    rclpy.shutdown()

if __name__=='__main__':
    main()
