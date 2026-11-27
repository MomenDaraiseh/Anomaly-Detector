#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace netpulse {

// ---------------------------------------------------------------------------
// RawPacket: bytes exactly as captured off the wire (starting at the L2 header).
// ---------------------------------------------------------------------------
struct RawPacket {
    std::vector<std::uint8_t> data{};   // captured bytes
    std::uint64_t timestamp_us{0};      // capture time, microseconds since Unix epoch
    std::uint32_t original_len{0};      // length on the wire (may exceed data.size())
};

// ---------------------------------------------------------------------------
// Protocol
// ---------------------------------------------------------------------------
enum class Protocol : std::uint8_t {
    Unknown = 0,
    TCP,
    UDP,
    ICMP,
};

// TCP flag bits (as they appear in the TCP header flags byte).
namespace tcp_flag {
inline constexpr std::uint8_t FIN = 0x01;
inline constexpr std::uint8_t SYN = 0x02;
inline constexpr std::uint8_t RST = 0x04;
inline constexpr std::uint8_t PSH = 0x08;
inline constexpr std::uint8_t ACK = 0x10;
inline constexpr std::uint8_t URG = 0x20;
}  // namespace tcp_flag

// ---------------------------------------------------------------------------
// ParsedPacket: decoded L3/L4 summary.
// IP addresses are stored in HOST byte order (e.g. 192.168.1.1 == 0xC0A80101).
// Ports are also stored in host byte order.
// ---------------------------------------------------------------------------
struct ParsedPacket {
    std::uint32_t src_ip{0};            // host byte order
    std::uint32_t dst_ip{0};            // host byte order
    std::uint16_t src_port{0};          // host byte order (0 for ICMP / unknown)
    std::uint16_t dst_port{0};          // host byte order (0 for ICMP / unknown)
    std::uint32_t payload_size{0};      // L4 payload bytes
    Protocol protocol{Protocol::Unknown};
    std::uint8_t tcp_flags{0};          // valid only when protocol == TCP
    std::uint64_t timestamp_us{0};      // microseconds since Unix epoch
};

// ---------------------------------------------------------------------------
// Alerts
// ---------------------------------------------------------------------------
enum class AlertType : std::uint8_t {
    PortScan = 0,
    SynFlood,
    BandwidthSpike,
};

struct Alert {
    AlertType type{AlertType::PortScan};
    std::uint32_t src_ip{0};            // offending source, host byte order
    std::uint64_t timestamp_us{0};      // when the alert fired
    double observed_value{0.0};         // measured value that tripped the rule
    double threshold{0.0};              // configured threshold that was exceeded
    std::string description{};          // human-readable summary
};

// ---------------------------------------------------------------------------
// MetricsSnapshot: point-in-time aggregate statistics.
// ---------------------------------------------------------------------------
struct MetricsSnapshot {
    std::uint64_t timestamp_us{0};

    std::uint64_t total_packets{0};
    std::uint64_t total_bytes{0};

    std::uint64_t tcp_packets{0};
    std::uint64_t udp_packets{0};
    std::uint64_t icmp_packets{0};
    std::uint64_t other_packets{0};

    double packets_per_sec{0.0};
    double bytes_per_sec{0.0};

    std::uint64_t alerts_raised{0};
    std::uint64_t dropped_packets{0};
};

}  // namespace netpulse