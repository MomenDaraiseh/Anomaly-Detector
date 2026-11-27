#include <gtest/gtest.h>

#include <type_traits>

#include "types.hpp"

using namespace netpulse;

// Compile-time sanity checks on the data contracts.
static_assert(std::is_default_constructible_v<RawPacket>);
static_assert(std::is_default_constructible_v<ParsedPacket>);
static_assert(std::is_default_constructible_v<Alert>);
static_assert(std::is_default_constructible_v<MetricsSnapshot>);
static_assert(std::is_trivially_copyable_v<ParsedPacket>);
static_assert(std::is_trivially_copyable_v<MetricsSnapshot>);

TEST(TypesSmoke, RawPacketDefaults) {
    RawPacket p;
    EXPECT_TRUE(p.data.empty());
    EXPECT_EQ(p.timestamp_us, 0u);
    EXPECT_EQ(p.original_len, 0u);
}

TEST(TypesSmoke, ParsedPacketDefaults) {
    ParsedPacket p;
    EXPECT_EQ(p.src_ip, 0u);
    EXPECT_EQ(p.dst_ip, 0u);
    EXPECT_EQ(p.src_port, 0u);
    EXPECT_EQ(p.dst_port, 0u);
    EXPECT_EQ(p.payload_size, 0u);
    EXPECT_EQ(p.protocol, Protocol::Unknown);
    EXPECT_EQ(p.tcp_flags, 0u);
    EXPECT_EQ(p.timestamp_us, 0u);
}

TEST(TypesSmoke, AlertDefaults) {
    Alert a;
    EXPECT_EQ(a.type, AlertType::PortScan);
    EXPECT_EQ(a.src_ip, 0u);
    EXPECT_EQ(a.timestamp_us, 0u);
    EXPECT_DOUBLE_EQ(a.observed_value, 0.0);
    EXPECT_DOUBLE_EQ(a.threshold, 0.0);
    EXPECT_TRUE(a.description.empty());
}

TEST(TypesSmoke, MetricsSnapshotDefaults) {
    MetricsSnapshot m;
    EXPECT_EQ(m.timestamp_us, 0u);
    EXPECT_EQ(m.total_packets, 0u);
    EXPECT_EQ(m.total_bytes, 0u);
    EXPECT_EQ(m.tcp_packets, 0u);
    EXPECT_EQ(m.udp_packets, 0u);
    EXPECT_EQ(m.icmp_packets, 0u);
    EXPECT_EQ(m.other_packets, 0u);
    EXPECT_DOUBLE_EQ(m.packets_per_sec, 0.0);
    EXPECT_DOUBLE_EQ(m.bytes_per_sec, 0.0);
    EXPECT_EQ(m.alerts_raised, 0u);
    EXPECT_EQ(m.dropped_packets, 0u);
}

TEST(TypesSmoke, EnumsAndFlags) {
    EXPECT_NE(Protocol::TCP, Protocol::UDP);
    EXPECT_NE(AlertType::SynFlood, AlertType::BandwidthSpike);
    EXPECT_EQ(tcp_flag::SYN | tcp_flag::ACK, 0x12);
}