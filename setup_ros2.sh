#!/bin/bash

# ROS2 Jazzy Installation Script for Ubuntu 24.04 (Noble)
# This script installs ROS2 Jazzy Jalisco and associated development tools

set -e  # Exit on error

echo "================================================"
echo "ROS2 Jazzy Installation Script"
echo "Target: Ubuntu 24.04 (Noble Numbat)"
echo "================================================"
echo ""

# Update system
echo "[1/8] Updating system packages..."
sudo apt update && sudo apt upgrade -y

# Set locale
echo "[2/8] Setting up UTF-8 locale..."
sudo apt install -y locales
sudo locale-gen en_US en_US.UTF-8
sudo update-locale LC_ALL=en_US.UTF-8 LANG=en_US.UTF-8
export LANG=en_US.UTF-8

# Install required tools
echo "[3/8] Installing required tools..."
sudo apt install -y software-properties-common
sudo add-apt-repository universe -y
sudo apt update

# Add ROS2 repository
echo "[4/8] Adding ROS2 apt repository..."
sudo apt install -y curl gnupg lsb-release
sudo curl -sSL https://raw.githubusercontent.com/ros/rosdistro/master/ros.key -o /usr/share/keyrings/ros-archive-keyring.gpg
echo "deb [arch=$(dpkg --print-architecture) signed-by=/usr/share/keyrings/ros-archive-keyring.gpg] http://packages.ros.org/ros2/ubuntu $(. /etc/os-release && echo $UBUNTU_CODENAME) main" | sudo tee /etc/apt/sources.list.d/ros2.list > /dev/null

# Update after adding repository
echo "[5/8] Updating package list with ROS2 repository..."
sudo apt update

# Install ROS2 Jazzy Desktop (includes RViz, demos, tutorials)
echo "[6/8] Installing ROS2 Jazzy Desktop (this may take 10-20 minutes)..."
sudo apt install -y ros-jazzy-desktop

# Install development tools
echo "[7/8] Installing development tools..."
sudo apt install -y \
    python3-pip \
    python3-rosdep \
    python3-colcon-common-extensions \
    python3-argcomplete \
    build-essential \
    cmake \
    git \
    wget

# Initialize rosdep (ROS dependency management tool)
echo "[8/8] Initializing rosdep..."
if [ ! -f /etc/ros/rosdep/sources.list.d/20-default.list ]; then
    sudo rosdep init
fi
rosdep update

# Setup bashrc for automatic sourcing
echo ""
echo "Setting up ROS2 environment in ~/.bashrc..."
if ! grep -q "source /opt/ros/jazzy/setup.bash" ~/.bashrc; then
    echo "" >> ~/.bashrc
    echo "# ROS2 Jazzy Setup" >> ~/.bashrc
    echo "source /opt/ros/jazzy/setup.bash" >> ~/.bashrc
    echo "# Enable colcon autocompletion" >> ~/.bashrc
    echo "source /usr/share/colcon_argcomplete/hook/colcon-argcomplete.bash" >> ~/.bashrc
fi

echo ""
echo "================================================"
echo "✓ ROS2 Jazzy installation completed successfully!"
echo "================================================"
echo ""
echo "Next steps:"
echo "1. Close and reopen your terminal, or run: source ~/.bashrc"
echo "2. Verify installation: ros2 --version"
echo "3. Test with a demo: ros2 run demo_nodes_cpp talker"
echo ""
echo "Your ROS2 workspace is ready at: $(pwd)"
echo "================================================"
