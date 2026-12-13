# Device Monitoring System

A simple and efficient Device Monitoring System developed in C language. This project helps to manage, monitor, and store information about different devices, their Block/Unblock status, packet activity, and logs using file handling.

## 📌 Project Overview

In this system, users can add devices, view device details, check if a device is Blocked or Unblocked, track packet count, failed attempts, and save all data permanently in a file. Even if the program is closed, the data is not lost because it is stored in `devices.txt` and `log.txt`.

This project is created for learning purposes, especially for understanding:
- Structures in C
- File Handling in C
- Functions and Menus
- Data Management
- Device Blocking System

## ✨ Features

- Add new devices with ID, Name, and Type
- View all saved devices
- Block a device - Blocked device cannot send packets
- Unblock a device - Unblocked device can work normally
- Track Packet Count for each device
- Track Failed Attempts for each device
- Save devices automatically to `devices.txt`
- Load devices automatically when program starts
- Save activity logs in `log.txt`
- Simple and user-friendly menu system
- Data remains saved even after program closes

## 📦 Packet Handling System - 5 Steps

The most important part of this project is Packet Handling. It works in 5 steps:

**Step 1: Generate Packet**
The user generates a packet from a device using the `generatePacket()` function. The system first checks whether the device is Blocked or Unblocked.

**Step 2: Check Block Status**
If the device is Blocked, the packet will not be generated. The system counts it as a Failed Attempt.
If the device is Unblocked, the packet moves forward.

**Step 3: Increase Packet Count**
When the packet is successfully generated, the `packetCount` of that device is increased by +1.

**Step 4: Count Failed Attempts**
When someone tries to generate a packet from a Blocked device, or if the packet fails, the `failedAttempts` of that device is increased by +1.

**Step 5: Save Log**
Every packet detail, Block/Unblock action, and Failed Attempt is saved in `log.txt` using the `savelog()` function, so it can be checked later.

## 🛠️ Technologies Used

- **Language:** C Language
- **Compiler:** GCC / MinGW
- **Editor:** VS Code
- **File Handling:** .txt files

## 📁 Project Structure

device-monitoring-system/
│
├── code.c           - Main source code file
├── devices.txt      - Stores all device data
├── log.txt          - Stores activity logs
└── README.md        - Project documentation

## ▶️ How to Run This Project

1. Download or Clone this repository
2. Open the folder in VS Code
3. Make sure `code.c` file is there
4. Open terminal and compile the code:

   gcc code.c -o device_monitor

5. Then run the program:

   ./device_monitor

   For Windows:
   device_monitor.exe

## ⚙️ How It Works

1. When the program starts, it loads old data from `devices.txt` using `loadFromFile()` function.
2. User selects an option from the menu.
3. When a new device is added, it is saved using `saveDeviceToFile()` function.
4. When a device is Blocked, its status becomes Blocked. When Unblocked, it becomes Unblocked.
5. Every packet generate, block, unblock action is recorded in `log.txt` using `savelog()` function.
6. When the program closes, all data is already saved in the files.

## 🧩 Main Functions

- `saveDeviceToFile()` - Saves all devices to file
- `loadFromFile()` - Loads devices from file when program starts
- `savelog()` - Saves activity logs
- `addDevice()` - Adds a new device
- `displayDevice()` - Shows all devices
- `blockDevice()` - Blocks a device
- `unblockDevice()` - Unblocks a device
- `generatePacket()` - Generates packet and updates packetCount / failedAttempts

## 📊 Example Device Data

ID | Name | Type | Status | Packets | Failed Attempts
---|------|------|--------|---------|----------------
1  | Router1 | Router | Unblocked | 150 | 2
2  | PC1 | Computer | Unblocked | 90 | 0
3  | Printer1 | Printer | Blocked | 20 | 5

## 🚀 Future Improvements

- Add password protection
- Add graphical user interface (GUI)

## 👩‍💻 Author

Created by Sibgha Shah
Project for learning C Programming and File Handling.
