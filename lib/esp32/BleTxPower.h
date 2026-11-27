#pragma once

#include <cstdint>

namespace w2b
{

// The BLE radio's transmit power: one for scans, connects and every connection.
class BleTxPower
{
public:
	// Changes state: the radio sends at dbm, a level of DeviceConfig::isBleTxPowerLevel(), from the next scan and connect on, and logs
	// the power the controller reports. After NimBLE started.
	static void apply(int8_t dbm);
};

}  // namespace w2b
