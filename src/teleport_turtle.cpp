#include "rclcpp/rclcpp.hpp"
#include "turtlesim/srv/teleport_absolute.hpp"
#include "turtlesim/srv/set_pen.hpp"
#include "std_srvs/srv/empty.hpp"
#include <memory>
#include <chrono>

bool reset_canvas(std::shared_ptr<rclcpp::Node> node) {
    // Create a client for the clear service
    auto clear_client = node->create_client<std_srvs::srv::Empty>("/clear");
    
    // Wait for the service to be available
    if (!clear_client->wait_for_service(std::chrono::seconds(1))) {
        RCLCPP_ERROR(node->get_logger(), "Clear service not available");
        return false;
    }
    
    // Create and send the request
    auto request = std::make_shared<std_srvs::srv::Empty::Request>();
    auto result_future = clear_client->async_send_request(request);
    
    if (rclcpp::spin_until_future_complete(node->get_node_base_interface(), result_future) ==
        rclcpp::FutureReturnCode::SUCCESS) {
        RCLCPP_INFO(node->get_logger(), "Canvas cleared successfully");
        return true;
    } else {
        RCLCPP_ERROR(node->get_logger(), "Failed to clear canvas");
        return false;
    }
}

bool teleport_turtle(std::shared_ptr<rclcpp::Node> node, 
                    rclcpp::Client<turtlesim::srv::TeleportAbsolute>::SharedPtr client,
                    float x, float y, float theta) {
    auto request = std::make_shared<turtlesim::srv::TeleportAbsolute::Request>();
    request->x = x;
    request->y = y;
    request->theta = theta;
    
    auto result_future = client->async_send_request(request);
    if (rclcpp::spin_until_future_complete(node->get_node_base_interface(), result_future) ==
        rclcpp::FutureReturnCode::SUCCESS) {
        RCLCPP_INFO(node->get_logger(), "Teleported to x: %f, y: %f, theta: %f", x, y, theta);
        return true;
    } else {
        RCLCPP_ERROR(node->get_logger(), "Failed to call service teleport_absolute");
        return false;
    }
}

// function to lift the pen
bool lift_pen(std::shared_ptr<rclcpp::Node> node,
               rclcpp::Client<turtlesim::srv::SetPen>::SharedPtr client,
               bool lift) {
    auto request = std::make_shared<turtlesim::srv::SetPen::Request>();
    request->off = lift ? 1 : 0; // 1 to lift the pen, 0 to put it down

    auto result_future = client->async_send_request(request);
    if (rclcpp::spin_until_future_complete(node->get_node_base_interface(), result_future) ==
        rclcpp::FutureReturnCode::SUCCESS) {
        RCLCPP_INFO(node->get_logger(), "%s pen", lift ? "Lifted" : "Lowered");
        return true;
    } else {
        RCLCPP_ERROR(node->get_logger(), "Failed to call service set_pen");
        return false;
    }
}

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    auto start_time = std::chrono::steady_clock::now();
    std::shared_ptr<rclcpp::Node> node = rclcpp::Node::make_shared("teleport_absolute_client");
    rclcpp::Client<turtlesim::srv::TeleportAbsolute>::SharedPtr client =
            node->create_client<turtlesim::srv::TeleportAbsolute>("turtle1/teleport_absolute");
    auto penclient = node->create_client<turtlesim::srv::SetPen>("/turtle1/set_pen");
        
    while (!client->wait_for_service(std::chrono::seconds(1))) {
        if (!rclcpp::ok()) {
            RCLCPP_ERROR(node->get_logger(), "Interrupted while waiting for the service. Exiting.");
            return 0;
        }
        RCLCPP_INFO(node->get_logger(), "Service not available, waiting again...");
    }

    // wait 2 seconds to ensure turtlesim is ready
    rclcpp::sleep_for(std::chrono::seconds(2));
    RCLCPP_INFO(node->get_logger(), "Turtlesim is ready.");

    // Example of using the teleport function multiple times
    lift_pen(node, penclient, true); // Lift the pen before teleporting
    teleport_turtle(node, client, 1.0, 5.0, 0.0);  // Start point
    lift_pen(node, penclient, false); // Lower the pen to draw
    rclcpp::sleep_for(std::chrono::seconds(1));    // Wait a second between teleports
    /*
                LETTER A
    */
    teleport_turtle(node, client, 1.0, 7.0, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));    
    teleport_turtle(node, client, 2.0, 7.0, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 2.0, 5.0, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 1.66, 5.0, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 1.66, 6.0, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 1.33, 6.0, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 1.33, 5.0, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 1.0, 5.0, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    lift_pen(node, penclient, true); // draw hole
    teleport_turtle(node, client, 1.33, 6.33, 0.0);
    lift_pen(node, penclient, false);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 1.66, 6.33, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 1.66, 6.66, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 1.33, 6.66, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 1.33, 6.33, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    lift_pen(node, penclient, true); // Lift the pen after drawing
    /*
                LETTER L
    */
    teleport_turtle(node, client, 2, 5.0, 0.0); // Move to starting point of L
    lift_pen(node, penclient, false); // Lower the pen to draw
    rclcpp::sleep_for(std::chrono::seconds(1));    
    teleport_turtle(node, client, 2, 7.0, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));    
    teleport_turtle(node, client, 2.33, 7.0, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));    
    teleport_turtle(node, client, 2.33, 5.33, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));    
    teleport_turtle(node, client, 3, 5.33, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 3, 5.0, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 2, 5.0, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    lift_pen(node, penclient, true); // Lift the pen after drawing
    /*
                LETTER A
    */
    teleport_turtle(node, client, 3.0, 5.0, 0.0); // Move to starting point of A
    lift_pen(node, penclient, false); // Lower the pen to draw
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 3.0, 7.0, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));    
    teleport_turtle(node, client, 4.0, 7.0, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 4.0, 5.0, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 3.66, 5.0, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 3.66, 6.0, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 3.33, 6.0, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1)); 
    teleport_turtle(node, client, 3.33, 5.0, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 3.0, 5.0, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    lift_pen(node, penclient, true); // draw hole
    teleport_turtle(node, client, 3.33, 6.33, 0.0);
    lift_pen(node, penclient, false);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 3.66, 6.33, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 3.66, 6.66, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 3.33, 6.66, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 3.33, 6.33, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    lift_pen(node, penclient, true); // Lift the pen after drawing
    /*
                LETTER I
    */
    teleport_turtle(node, client, 4, 5.0, 0.0); // Move to starting point of I
    lift_pen(node, penclient, false); // Lower the pen to draw
    rclcpp::sleep_for(std::chrono::seconds(1));    
    teleport_turtle(node, client, 4, 5.33, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 4.33, 5.33, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 4.33, 6.66, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 4, 6.66, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));    
    teleport_turtle(node, client, 4, 6.66, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));    
    teleport_turtle(node, client, 4, 7, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));    
    teleport_turtle(node, client, 5, 7, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 5, 6.66, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 4.66, 6.66, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 4.66, 5.33, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));    
    teleport_turtle(node, client, 5, 5.33, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 5, 5.0, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 4, 5.0, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    lift_pen(node, penclient, true); // Lift the pen after drawing
    /*
                LETTER K
    */
    teleport_turtle(node, client, 5.0, 5.0, 0.0); // Move to starting point of K
    lift_pen(node, penclient, false); // Lower the pen to draw
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 5, 7, 0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 5.33, 7, 0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 5.33, 6, 0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 5.66, 7, 0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 6, 7, 0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 5.66, 6, 0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 6, 5, 0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 5.66, 5, 0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 5.33, 6, 0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 5.33, 5, 0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 5, 5, 0);
    lift_pen(node, penclient, true); // Lift the pen after drawing
    /*
                LETTER A
    */
    teleport_turtle(node, client, 6.0, 5.0, 0.0); // Move to starting point of A
    lift_pen(node, penclient, false); // Lower the pen to draw
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 6.0, 7.0, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));    
    teleport_turtle(node, client, 7.0, 7.0, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 7.0, 5.0, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 6.66, 5.0, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 6.66, 6.0, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 6.33, 6.0, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1)); 
    teleport_turtle(node, client, 6.33, 5.0, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 6.0, 5.0, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    lift_pen(node, penclient, true); // draw hole
    teleport_turtle(node, client, 6.33, 6.33, 0.0);
    lift_pen(node, penclient, false);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 6.66, 6.33, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 6.66, 6.66, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 6.33, 6.66, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 6.33, 6.33, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    lift_pen(node, penclient, true); // Lift the pen after drawing
    /*
                LETTER L
    */
    teleport_turtle(node, client, 7, 5.0, 0.0); // Move to starting point of L
    lift_pen(node, penclient, false); // Lower the pen to draw
    rclcpp::sleep_for(std::chrono::seconds(1));    
    teleport_turtle(node, client, 7, 7.0, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));    
    teleport_turtle(node, client, 7.33, 7.0, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));    
    teleport_turtle(node, client, 7.33, 5.33, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));    
    teleport_turtle(node, client, 8, 5.33, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 8, 5.0, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    teleport_turtle(node, client, 7, 5.0, 0.0);
    rclcpp::sleep_for(std::chrono::seconds(1));
    lift_pen(node, penclient, true); // Lift the pen after drawing

    // Wait for a moment before clearing
    rclcpp::sleep_for(std::chrono::seconds(2));
    
    // Reset the canvas and return turtle to starting position
    lift_pen(node, penclient, true); // Lift the pen after drawing
    reset_canvas(node);
    teleport_turtle(node, client, 5.544445, 5.544445, 0.0);  // Default turtlesim starting position

    // Calculate and display elapsed time
    auto end_time = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::seconds>(end_time - start_time);
    int minutes = duration.count() / 60;
    int seconds = duration.count() % 60;
    RCLCPP_INFO(node->get_logger(), "Total time elapsed: %d minutes and %d seconds", minutes, seconds);

    rclcpp::shutdown();
    return 0;
}