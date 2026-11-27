#include "BleTxPower.h"

#include <initializer_list>

#include <esp_bt.h>
#include <esp_err.h>

#include <NimBLEDevice.h>

#include "DeviceConfig.h"
#include "Logger.h"

namespace w2b
{

namespace
{

constexpr const char* kTag = "ble";

// esp_power_level_t counts levels from ESP_PWR_LVL_N0 (0 dBm); dbm / step rounded up also gives the S3's +20 dBm, the step above +18
constexpr int powerLevel(int dbm)
{
	constexpr int step = DeviceConfig::kBleTxPowerStepDbm;

	return ESP_PWR_LVL_N0 + (dbm >= 0 ? (dbm + step - 1) / step : dbm / step);
}

static_assert(powerLevel(DeviceConfig::kMinBleTxPowerDbm) == 0, "BLE_TX_POWER_MIN_DBM: the chip's lowest esp_power_level_t, 0");

#if CONFIG_IDF_TARGET_ESP32
static_assert(powerLevel(DeviceConfig::kMaxBleTxPowerDbm) == ESP_PWR_LVL_P9, "BLE_TX_POWER_MAX_DBM: the ESP32's highest esp_power_level_t");
#elif CONFIG_IDF_TARGET_ESP32S3 || CONFIG_IDF_TARGET_ESP32C3
static_assert(powerLevel(DeviceConfig::kMaxBleTxPowerDbm) == ESP_PWR_LVL_P20, "BLE_TX_POWER_MAX_DBM: the chip's highest esp_power_level_t");
#else
#error "BleTxPower: the highest esp_power_level_t of this chip is not known"
#endif

}  // namespace

void BleTxPower::apply(int8_t dbm)
{
	if (!DeviceConfig::isBleTxPowerLevel(dbm))
	{
		Logger::error(kTag, "TX power %d dBm is not a level of this chip; the power stays as it is", dbm);
		return;
	}

	const esp_power_level_t level = static_cast<esp_power_level_t>(powerLevel(dbm));

	// the default is the power of every type that has none of its own: the connect and the connections
	for (esp_ble_power_type_t type : {ESP_BLE_PWR_TYPE_SCAN, ESP_BLE_PWR_TYPE_DEFAULT})
	{
		const esp_err_t result = esp_ble_tx_power_set(type, level);

		if (result != ESP_OK)
		{
			Logger::error(kTag, "setting TX power %d dBm failed: %s", dbm, esp_err_to_name(result));
			return;
		}
	}

	Logger::info(kTag, "TX power %d dBm from the next scan and connect on; the controller reports %d dBm for scans", dbm,
		NimBLEDevice::getPower(NimBLETxPowerType::Scan));
}

}  // namespace w2b
