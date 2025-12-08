# Quick Start Guide - ROS2 in WSL

## ✅ ROS2 Jazzy Installation Complete!

Your ROS2 environment is successfully installed! However, there's an important note about building in the current location.

## ⚠️ Important: Building in WSL

Due to Windows/WSL file system permission limitations, building ROS2 packages on mounted Windows drives (like `/mnt/d/`) can cause permission errors.

You have **two options**:

### Option 1: Build in Native WSL Directory (Recommended)

Copy your workspace to WSL's native file system:

```bash
# Enter WSL
wsl -d Ubuntu

# Copy workspace to WSL home directory
cp -r /mnt/d/Learn\ Robotics/getting-started-ros2 ~/ros2_ws
cd ~/ros2_ws

# Build
source /opt/ros/jazzy/setup.bash
colcon build --symlink-install

# Source the workspace
source install/setup.bash

# Test
ros2 run cpp_basics talker
```

### Option 2: Continue in Windows Directory with Workaround

Stay in the current location but set WSL metadata support:

1. Create/edit `/etc/wsl.conf` in WSL:
```bash
wsl -d Ubuntu
sudo nano /etc/wsl.conf
```

2. Add these lines:
```ini
[automount]
options = "metadata"
```

3. Restart WSL:
```powershell
wsl --shutdown
wsl -d Ubuntu
```

4. Then try building again:
```bash
cd /mnt/d/Learn\ Robotics/getting-started-ros2
source /opt/ros/jazzy/setup.bash
colcon build --symlink-install
```

## 🚀 How to Use ROS2 in WSL

### Method 1: Interactive Shell (Recommended for Learning)

```powershell
# From PowerShell, enter WSL
wsl -d Ubuntu

# Now you're in bash, source ROS2 (already in ~/.bashrc)
source ~/.bashrc

# Navigate to workspace
cd /mnt/d/Learn\ Robotics/getting-started-ros2

# Build packages
source /opt/ros/jazzy/setup.bash
colcon build

# Source workspace
source install/setup.bash

# Run examples
ros2 run cpp_basics talker
```

### Method 2: Single Commands from PowerShell

```powershell
# Run single ROS2 commands from PowerShell
wsl -d Ubuntu bash -c "source /opt/ros/jazzy/setup.bash && ros2 topic list"

# Run a publisher
wsl -d Ubuntu bash -c "source /opt/ros/jazzy/setup.bash && ros2 run demo_nodes_cpp talker"
```

## 🎯 Quick Test - ROS2 is Working!

Try this demo to verify ROS2 is working:

```bash
# Terminal 1 (PowerShell)
wsl -d Ubuntu bash -c "source /opt/ros/jazzy/setup.bash && ros2 run demo_nodes_cpp talker"

# Terminal 2 (PowerShell)
wsl -d Ubuntu bash -c "source /opt/ros/jazzy/setup.bash && ros2 run demo_nodes_cpp listener"
```

You should see the talker sending messages and the listener receiving them!

## 📝 Next Steps

1. **Choose your build location** (Option 1 or 2 above)
2. **Build the workspace** with `colcon build`
3. **Run the examples** from the packages:
   - `cpp_basics` - Publisher/Subscriber
   - `cpp_intermediate` - Services & Parameters
   - `simple_robot` - Simulation (requires Gazebo setup)

## 📚 Learning Resources

All documentation is ready in the `docs/` folder:
- `README.md` - Complete guide with commands
- `docs/ros2_concepts.md` - ROS2 fundamentals
- `docs/cpp_development.md` - C++ best practices
- `docs/simulation_guide.md` - Gazebo and URDF

## 🐛 Troubleshooting

**"command not found: ros2"**
- Run: `source /opt/ros/jazzy/setup.bash`

**Permission errors during build**
- Follow Option 1 above (build in native WSL directory)

**Packages not found after build**
- Run: `source install/setup.bash` in your workspace

Happy learning! 🤖🚀
