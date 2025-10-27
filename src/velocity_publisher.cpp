#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include "turtlesim/srv/set_pen.hpp"
#include "turtlesim/srv/teleport_absolute.hpp"
#include "std_srvs/srv/empty.hpp"
#include <memory>
#include <chrono>
#include <cmath>

class TurtleController : public rclcpp::Node {
public:
    TurtleController() : Node("turtle_controller") {
        // Create publisher for velocity commands
        velocity_publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("/turtle1/cmd_vel", 10);
        
        // Create clients for pen control and teleport
        pen_client_ = this->create_client<turtlesim::srv::SetPen>("/turtle1/set_pen");
        teleport_client_ = this->create_client<turtlesim::srv::TeleportAbsolute>("/turtle1/teleport_absolute");
        clear_client_ = this->create_client<std_srvs::srv::Empty>("/clear");

        // Wait for services
        while (!pen_client_->wait_for_service(std::chrono::seconds(1))) {
            RCLCPP_INFO(this->get_logger(), "Waiting for pen service...");
        }
        while (!teleport_client_->wait_for_service(std::chrono::seconds(1))) {
            RCLCPP_INFO(this->get_logger(), "Waiting for teleport service...");
        }
        while (!clear_client_->wait_for_service(std::chrono::seconds(1))) {
            RCLCPP_INFO(this->get_logger(), "Waiting for clear service...");
        }
    }

    void move_to(double x, double y) {
        // Calculate distance and angle to target
        double dx = x - current_x_;
        double dy = y - current_y_;
        double distance = std::sqrt(dx * dx + dy * dy);
        double target_angle = std::atan2(dy, dx);

        // First rotate to face the target
        double angle_diff = target_angle - current_theta_;
        if (angle_diff > M_PI) angle_diff -= 2 * M_PI;
        if (angle_diff < -M_PI) angle_diff += 2 * M_PI;

        geometry_msgs::msg::Twist twist;
        
        // Rotate to face target
        const double angular_speed = 1.0;
        double rotation_time = std::abs(angle_diff) / angular_speed;
        twist.angular.z = angle_diff > 0 ? angular_speed : -angular_speed;
        auto start_time = this->now();
        
        while (rclcpp::ok() && (this->now() - start_time).seconds() < rotation_time) {
            velocity_publisher_->publish(twist);
            rclcpp::sleep_for(std::chrono::milliseconds(100));
        }

        // Stop rotation
        twist.angular.z = 0.0;
        velocity_publisher_->publish(twist);
        current_theta_ = target_angle;

        // Move forward
        const double linear_speed = 1.0;
        double forward_time = distance / linear_speed;
        twist.linear.x = linear_speed;
        
        start_time = this->now();
        while (rclcpp::ok() && (this->now() - start_time).seconds() < forward_time) {
            velocity_publisher_->publish(twist);
            rclcpp::sleep_for(std::chrono::milliseconds(100));
        }

        // Stop movement
        twist.linear.x = 0.0;
        velocity_publisher_->publish(twist);
        
        // Update current position
        current_x_ = x;
        current_y_ = y;
    }

    void set_pen(bool up) {
        auto request = std::make_shared<turtlesim::srv::SetPen::Request>();
        request->off = up ? 1 : 0;
        request->r = 255;
        request->g = 255;
        request->b = 255;
        request->width = 2;
        auto result_future = pen_client_->async_send_request(request);
        rclcpp::spin_until_future_complete(this->get_node_base_interface(), result_future);
    }

    void teleport(double x, double y, double theta) {
        auto request = std::make_shared<turtlesim::srv::TeleportAbsolute::Request>();
        request->x = x;
        request->y = y;
        request->theta = theta;
        auto result_future = teleport_client_->async_send_request(request);
        rclcpp::spin_until_future_complete(this->get_node_base_interface(), result_future);
        current_x_ = x;
        current_y_ = y;
        current_theta_ = theta;
    }

    void clear_canvas() {
        auto request = std::make_shared<std_srvs::srv::Empty::Request>();
        auto result_future = clear_client_->async_send_request(request);
        rclcpp::spin_until_future_complete(this->get_node_base_interface(), result_future);
    }

    void draw_text() {
        // Initialize position
        teleport(1.0, 5.0, 0.0);
        set_pen(true);

        // Draw first A
        draw_letter_a(1.0, 5.0);
        
        // Draw L
        draw_letter_l(2.0, 5.0);
        
        // Draw A
        draw_letter_a(3.0, 5.0);
        
        // Draw I
        draw_letter_i(4.0, 5.0);
        
        // Draw K
        draw_letter_k(5.0, 5.0);
        
        // Draw A
        draw_letter_a(6.0, 5.0);
        
        // Draw L
        draw_letter_l(7.0, 5.0);

        // Reset position
        set_pen(true);
        clear_canvas();
        teleport(5.544445, 5.544445, 0.0);
    }

private:
    void draw_letter_a(double start_x, double start_y) {
        set_pen(false);
        move_to(start_x, start_y + 2.0);  // Top of A
        move_to(start_x + 1.0, start_y + 2.0);
        move_to(start_x + 1.0, start_y);
        move_to(start_x + 0.66, start_y);
        move_to(start_x + 0.66, start_y + 1.0);
        move_to(start_x + 0.33, start_y + 1.0);
        move_to(start_x + 0.33, start_y);
        move_to(start_x, start_y);
        
        // Draw the hole in A
        set_pen(true);
        move_to(start_x + 0.33, start_y + 1.33);
        set_pen(false);
        move_to(start_x + 0.66, start_y + 1.33);
        move_to(start_x + 0.66, start_y + 1.66);
        move_to(start_x + 0.33, start_y + 1.66);
        move_to(start_x + 0.33, start_y + 1.33);
        set_pen(true);
    }

    void draw_letter_l(double start_x, double start_y) {
        set_pen(false);
        move_to(start_x, start_y + 2.0);
        move_to(start_x + 0.33, start_y + 2.0);
        move_to(start_x + 0.33, start_y + 0.33);
        move_to(start_x + 1.0, start_y + 0.33);
        move_to(start_x + 1.0, start_y);
        move_to(start_x, start_y);
        set_pen(true);
    }

    void draw_letter_i(double start_x, double start_y) {
        set_pen(false);
        move_to(start_x, start_y + 0.33);
        move_to(start_x + 0.33, start_y + 0.33);
        move_to(start_x + 0.33, start_y + 1.66);
        move_to(start_x, start_y + 1.66);
        move_to(start_x, start_y + 2.0);
        move_to(start_x + 1.0, start_y + 2.0);
        move_to(start_x + 1.0, start_y + 1.66);
        move_to(start_x + 0.66, start_y + 1.66);
        move_to(start_x + 0.66, start_y + 0.33);
        move_to(start_x + 1.0, start_y + 0.33);
        move_to(start_x + 1.0, start_y);
        move_to(start_x, start_y);
        set_pen(true);
    }

    void draw_letter_k(double start_x, double start_y) {
        set_pen(false);
        move_to(start_x, start_y + 2.0);
        move_to(start_x + 0.33, start_y + 2.0);
        move_to(start_x + 0.33, start_y + 1.0);
        move_to(start_x + 0.66, start_y + 2.0);
        move_to(start_x + 1.0, start_y + 2.0);
        move_to(start_x + 0.66, start_y + 1.0);
        move_to(start_x + 1.0, start_y);
        move_to(start_x + 0.66, start_y);
        move_to(start_x + 0.33, start_y + 1.0);
        move_to(start_x + 0.33, start_y);
        move_to(start_x, start_y);
        set_pen(true);
    }

    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr velocity_publisher_;
    rclcpp::Client<turtlesim::srv::SetPen>::SharedPtr pen_client_;
    rclcpp::Client<turtlesim::srv::TeleportAbsolute>::SharedPtr teleport_client_;
    rclcpp::Client<std_srvs::srv::Empty>::SharedPtr clear_client_;
    
    double current_x_ = 5.544445;
    double current_y_ = 5.544445;
    double current_theta_ = 0.0;
};

int main(int argc, char **argv) {
    rclcpp::init(argc, argv);
    auto start_time = std::chrono::steady_clock::now();

    // Create and use the turtle controller
    auto controller = std::make_shared<TurtleController>();
    
    // Wait a moment for turtlesim to be ready
    rclcpp::sleep_for(std::chrono::seconds(2));
    
    // Draw the text
    controller->draw_text();

    // Calculate and display elapsed time
    auto end_time = std::chrono::steady_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::seconds>(end_time - start_time);
    int minutes = duration.count() / 60;
    int seconds = duration.count() % 60;
    RCLCPP_INFO(controller->get_logger(), "Total time elapsed: %d minutes and %d seconds", minutes, seconds);

    rclcpp::shutdown();
    return 0;
}