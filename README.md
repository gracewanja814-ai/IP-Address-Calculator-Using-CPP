# IP Address Calculator Using C++

## Project description
A menu-driven C++ application that accepts an IPv4 address and CIDR prefix, validates the input, and calculates the subnet details.

## Features
- IPv4 address validation
- Subnet mask and wildcard mask calculation
- Network and broadcast address calculation
- First and last usable host addresses
- Usable host count
- Prefix support from `/0` to `/32`
- Basic ping connectivity test

## Requirements
- A C++ compiler supporting C++17 (for example, g++, Code::Blocks, or Visual Studio)
- Internet/network access is not required for subnet calculations. The ping option requires a working operating-system ping utility and network connectivity.

## Compile and run (Windows with MinGW)
Open Command Prompt in this folder:
```bash
g++ -std=c++17 -Wall -Wextra -pedantic ip_address_calculator.cpp -o ipcalc.exe
ipcalc.exe
```

## Compile and run (Linux/macOS)
```bash
g++ -std=c++17 -Wall -Wextra -pedantic ip_address_calculator.cpp -o ipcalc
./ipcalc
```

## Sample test
Input:
- Menu option: `1`
- IP address: `192.168.1.10`
- Prefix: `24`

Expected key results:
- Subnet mask: `255.255.255.0`
- Network address: `192.168.1.0`
- Broadcast address: `192.168.1.255`
- First usable host: `192.168.1.1`
- Last usable host: `192.168.1.254`
- Usable hosts: `254`

Try additional tests such as `10.20.30.40/8`, `172.16.5.9/16`, and `192.168.5.7/24`.

## Notes
The ping option invokes the operating system's standard ping command after validating the IPv4 address. A failed ping does not always mean the destination is offline; a firewall may block ICMP traffic.
