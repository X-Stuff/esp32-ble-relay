#pragma once

#ifndef BLE_TX_POWER_MIN_DBM
#error "BLE_TX_POWER_MIN_DBM comes from platformio.ini's [common] build_flags"
#endif

#ifndef BLE_TX_POWER_MAX_DBM
#error "BLE_TX_POWER_MAX_DBM comes from platformio.ini's [common] build_flags"
#endif

#include <cstdint>
#include <string>

#include "FixedString.h"
#include "JsonSerializable.h"
#include "Logger.h"
#include "TimeZones.h"

namespace w2b
{

// Device settings, "device" in /config.json: hostname, log level, time zone, BLE address and transmit power, heartbeat period, battery
// scale. The default state is valid, see DeviceConfig().
class DeviceConfig : public IJsonSerializable<DeviceConfig>
{
public:
	// the chip's lowest BLE transmit power, dBm (platformio.ini)
	static constexpr int8_t kMinBleTxPowerDbm = BLE_TX_POWER_MIN_DBM;

	// the chip's highest BLE transmit power, dBm (platformio.ini)
	static constexpr int8_t kMaxBleTxPowerDbm = BLE_TX_POWER_MAX_DBM;

	// the distance between two BLE transmit power levels of the chip, the highest excepted, dBm
	static constexpr int8_t kBleTxPowerStepDbm = 3;

	// the BLE transmit power of a new configuration, dBm: a level of every chip
	static constexpr int8_t kDefaultBleTxPowerDbm = 0;

	// the longest period between two heartbeat lines, seconds
	static constexpr uint16_t kMaxHeartbeatS = 3600;

	// the period of a new configuration, seconds
	static constexpr uint16_t kDefaultHeartbeatS = 15;

	// a battery scale of 1 in parts per million, the divider's ratio alone: a new configuration's
	static constexpr uint32_t kUncalibratedBatteryScalePpm = 1000000;

	// how far the battery scale may be from kUncalibratedBatteryScalePpm, parts per million: 10 %
	static constexpr uint32_t kMaxBatteryCorrectionPpm = 100000;

	// an RFC 1123 label
	using Hostname = FixedString<63>;

	// w2b, info, UTC, the public BLE address, kDefaultBleTxPowerDbm, a heartbeat every kDefaultHeartbeatS, an uncalibrated battery
	DeviceConfig() = default;

	// each argument as its getter says; zone: an entry of the TimeZones table
	DeviceConfig(const Hostname& hostname, LogLevel logLevel, const TimeZone& zone, bool useRandomBleAddress, int8_t bleTxPowerDbm,
		uint16_t heartbeatS, uint32_t batteryScalePpm);

	// the mDNS and DHCP name
	inline const Hostname& hostname() const { return name; }

	// the lowest level the log keeps
	inline LogLevel logLevel() const { return level; }

	// the local time of the log and the status
	inline const TimeZone& timeZone() const { return *zone; }

	// BLE connects and scans use a random static address, new at each start, instead of the chip's public one; read at start
	inline bool useRandomBleAddress() const { return randomBleAddress; }

	// the power BLE scans, connects and connections send at, dBm: one of the chip's levels, see isBleTxPowerLevel()
	inline int8_t bleTxPowerDbm() const { return bleTxPower; }

	// seconds between two heartbeat lines in the log; 0: no line
	inline uint16_t heartbeatS() const { return heartbeatPeriodS; }

	// the factor on the battery's voltage from the pin and the divider, parts per million; kUncalibratedBatteryScalePpm: none
	inline uint32_t batteryScalePpm() const { return batteryScale; }

	// dbm is a BLE transmit power level of the chip: kBleTxPowerStepDbm apart from kMinBleTxPowerDbm on, below kMaxBleTxPowerDbm, or
	// kMaxBleTxPowerDbm itself
	static constexpr bool isBleTxPowerLevel(int dbm)
	{
		return dbm == kMaxBleTxPowerDbm || (dbm >= kMinBleTxPowerDbm && dbm < kMaxBleTxPowerDbm && (dbm - kMinBleTxPowerDbm) % kBleTxPowerStepDbm == 0);
	}

	// The hostname is an RFC 1123 label that fits; the BLE transmit power is a level of the chip; the heartbeat period is at most
	// kMaxHeartbeatS; the battery scale is at most kMaxBatteryCorrectionPpm from kUncalibratedBatteryScalePpm.
	bool validate(std::string& error) const;

	// hostname, log_level, timezone, use_random_ble_address, ble_tx_power_dbm, heartbeat_s, battery_scale_ppm
	void toJson(JsonObject& json) const override;

	// Keys the JSON leaves out keep their value. log_level: error, warn, info, debug; timezone: a name of the TimeZones table;
	// ble_tx_power_dbm: see isBleTxPowerLevel(); heartbeat_s: 0 to kMaxHeartbeatS.
	bool fromJson(const JsonObjectConst& json, std::string& error) override;

	// every field equal
	bool operator==(const DeviceConfig& other) const;

private:
	Hostname name = "w2b";

	LogLevel level = LogLevel::Info;

	// never null
	const TimeZone* zone = &defaultTimeZone();

	bool randomBleAddress = false;

	int8_t bleTxPower = kDefaultBleTxPowerDbm;

	uint16_t heartbeatPeriodS = kDefaultHeartbeatS;

	uint32_t batteryScale = kUncalibratedBatteryScalePpm;
};

static_assert(DeviceConfig::isBleTxPowerLevel(DeviceConfig::kDefaultBleTxPowerDbm), "DeviceConfig::kDefaultBleTxPowerDbm: a level of the chip");

}  // namespace w2b
