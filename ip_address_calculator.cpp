/*
 * IP Address Calculator Using C++
 * Student portfolio project
 *
 * Features:
 * - Validates IPv4 addresses and CIDR prefixes
 * - Calculates network and broadcast addresses
 * - Calculates subnet mask, wildcard mask and usable host range
 * - Supports CIDR prefixes /0 through /32
 * - Includes a basic ping diagnostic option
 *
 * Compile: g++ -std=c++17 -Wall -Wextra -pedantic ip_address_calculator.cpp -o ipcalc
 * Run:     ./ipcalc
 */

#include <iostream>
#include <sstream>
#include <string>
#include <array>
#include <cstdint>
#include <limits>
#include <cstdlib>

using std::cin;
using std::cout;
using std::string;

bool parseIPv4(const string& text, uint32_t& result) {
    std::stringstream ss(text);
    string part;
    std::array<unsigned int, 4> octets{};
    int index = 0;

    while (std::getline(ss, part, '.')) {
        if (index >= 4 || part.empty()) return false;
        if (part.size() > 3) return false;

        for (char ch : part) {
            if (ch < '0' || ch > '9') return false;
        }

        unsigned long value = 0;
        try {
            value = std::stoul(part);
        } catch (...) {
            return false;
        }
        if (value > 255) return false;
        octets[index++] = static_cast<unsigned int>(value);
    }

    if (index != 4) return false;
    result = (static_cast<uint32_t>(octets[0]) << 24) |
             (static_cast<uint32_t>(octets[1]) << 16) |
             (static_cast<uint32_t>(octets[2]) << 8)  |
             static_cast<uint32_t>(octets[3]);
    return true;
}

string toIPv4(uint32_t value) {
    std::ostringstream out;
    out << ((value >> 24) & 255) << '.'
        << ((value >> 16) & 255) << '.'
        << ((value >> 8) & 255) << '.'
        << (value & 255);
    return out.str();
}

uint32_t prefixMask(int prefix) {
    if (prefix == 0) return 0;
    return 0xFFFFFFFFu << (32 - prefix);
}

string askAddress() {
    string address;
    cout << "Enter IPv4 address (e.g. 192.168.1.10): ";
    cin >> address;
    return address;
}

int askPrefix() {
    int prefix;
    cout << "Enter CIDR prefix (0-32), e.g. 24: ";
    while (!(cin >> prefix) || prefix < 0 || prefix > 32) {
        cout << "Invalid prefix. Enter a number from 0 to 32: ";
        cin.clear();
        cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    return prefix;
}

void calculateSubnet() {
    string address = askAddress();
    uint32_t ip = 0;

    if (!parseIPv4(address, ip)) {
        cout << "\nError: Invalid IPv4 address. Use four octets from 0 to 255.\n";
        return;
    }

    int prefix = askPrefix();
    uint32_t mask = prefixMask(prefix);
    uint32_t network = ip & mask;
    uint32_t broadcast = network | (~mask);
    uint32_t wildcard = ~mask;

    cout << "\n========== SUBNET INFORMATION ==========\n";
    cout << "IP address       : " << toIPv4(ip) << '/' << prefix << '\n';
    cout << "Subnet mask      : " << toIPv4(mask) << '\n';
    cout << "Wildcard mask    : " << toIPv4(wildcard) << '\n';
    cout << "Network address  : " << toIPv4(network) << '\n';
    cout << "Broadcast address: " << toIPv4(broadcast) << '\n';

    if (prefix <= 30) {
        cout << "First usable host: " << toIPv4(network + 1) << '\n';
        cout << "Last usable host : " << toIPv4(broadcast - 1) << '\n';
        uint64_t total = 1ULL << (32 - prefix);
        cout << "Usable hosts     : " << (total - 2) << '\n';
    } else if (prefix == 31) {
        cout << "Usable range     : Point-to-point subnet (/31); both addresses may be used.\n";
        cout << "Usable hosts     : 2 (RFC 3021 point-to-point use)\n";
    } else {
        cout << "Usable host      : " << toIPv4(ip) << " (single-address /32 route)\n";
        cout << "Usable hosts     : 1\n";
    }
    cout << "========================================\n";
}

void pingDiagnostic() {
    string address = askAddress();
    uint32_t parsed = 0;
    if (!parseIPv4(address, parsed)) {
        cout << "\nError: Invalid IPv4 address.\n";
        return;
    }

    cout << "\nRunning a basic ping test to " << toIPv4(parsed) << "...\n";
#ifdef _WIN32
    string command = "ping -n 4 " + toIPv4(parsed);
#else
    string command = "ping -c 4 " + toIPv4(parsed);
#endif
    int status = std::system(command.c_str());
    if (status == 0) {
        cout << "\nPing command completed successfully. Review the replies above.\n";
    } else {
        cout << "\nNo successful ping result was reported. Check connectivity and firewall settings.\n";
    }
}

int main() {
    cout << "========================================\n";
    cout << "       IP ADDRESS CALCULATOR (C++)\n";
    cout << "========================================\n";

    while (true) {
        cout << "\nMAIN MENU\n";
        cout << "1. Calculate IP address and subnet details\n";
        cout << "2. Test connectivity using ping\n";
        cout << "3. Exit\n";
        cout << "Choose an option: ";

        int choice;
        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter 1, 2 or 3.\n";
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 1) {
            calculateSubnet();
        } else if (choice == 2) {
            pingDiagnostic();
        } else if (choice == 3) {
            cout << "Thank you for using IP Address Calculator. Goodbye!\n";
            break;
        } else {
            cout << "Please choose 1, 2 or 3.\n";
        }
    }
    return 0;
}
