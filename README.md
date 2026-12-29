# ros2_ws

A personal ROS 2 workspace for experimenting with custom nodes, communication patterns, containerization with **Docker**, and visualization/debugging with **Foxglove**.

## Objectives

- Build and test ROS 2 nodes (`rclcpp` / `rclpy`) covering topics, services, actions, and parameters
- Containerize the development environment with Docker for reproducible builds
- Stream, inspect, and visualize live and recorded data (`rosbag2`) in Foxglove Studio

## Workspace Structure

```text
ros2_ws/
├── src/                # Custom ROS 2 packages and experiments
├── docker/             # Dockerfile and docker-compose setup (optional)
├── README.md
└── .gitignore
