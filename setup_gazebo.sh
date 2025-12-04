#!/bin/bash

# Gazebo and Simulation Tools Installation Script
# For use with ROS2 Jazzy on Ubuntu 24.04

set -e

echo "================================================"
echo "Gazebo Harmonic Installation for ROS2 Jazzy"
echo "================================================"
echo ""

# Install Gazebo Harmonic (compatible with ROS2 Jazzy)
echo "[1/4] Installing Gazebo Harmonic..."
sudo apt-get update
sudo apt-get install -y ros-jazzy-ros-gz

# Install additional simulation tools
echo "[2/4] Installing ROS2-Gazebo bridge and related packages..."
sudo apt-get install -y \
    ros-jazzy-ros-gz-bridge \
    ros-jazzy-ros-gz-sim \
    ros-jazzy-ros-gz-image \
    ros-jazzy-ros-gz-sim-demos

# Install robot description packages
echo "[3/4] Installing robot description tools..."
sudo apt-get install -y \
    ros-jazzy-robot-state-publisher \
    ros-jazzy-joint-state-publisher \
    ros-jazzy-joint-state-publisher-gui \
    ros-jazzy-xacro

# Install visualization tools
echo "[4/4] Installing RViz and related packages..."
sudo apt-get install -y \
    ros-jazzy-rviz2 \
    ros-jazzy-rqt \
    ros-jazzy-rqt-common-plugins

echo ""
echo "================================================"
echo "✓ Gazebo and simulation tools installed!"
echo "================================================"
echo ""
echo "Note: To run Gazebo on WSL, you need an X server on Windows."
echo "Recommended: Install VcXsrv or X410"
echo ""
echo "After installing X server, set in WSL:"
echo "  export DISPLAY=:0"
echo "  export LIBGL_ALWAYS_INDIRECT=0"
echo "================================================"
