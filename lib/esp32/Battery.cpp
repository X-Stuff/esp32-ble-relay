#include "Battery.h"

#include <algorithm>

#include <Arduino.h>

#include "Config.h"
#include "DeviceConfig.h"
#include "Logger.h"

namespace w2b
{

namespace
{

#ifdef BATTERY_GPIO
static_assert(BATTERY_DIVIDER_BOTTOM_KOHM > 0, "BATTERY_DIVIDER_BOTTOM_KOHM: the divider's lower resistor, not 0");

constexpr int kGpio = BATTERY_GPIO;

constexpr uint32_t kTopKOhm = BATTERY_DIVIDER_TOP_KOHM;

constexpr uint32_t kBottomKOhm = BATTERY_DIVIDER_BOTTOM_KOHM;
#else
// no battery pin on this board
constexpr int kGpio = -1;

constexpr uint32_t kTopKOhm = 0;

constexpr uint32_t kBottomKOhm = 1;
#endif

}  // namespace

std::atomic<uint32_t> Battery::lastMillivolts{0};

std::atomic<uint32_t> Battery::lastUncalibratedMillivolts{0};

std::atomic<uint32_t> Battery::scalePpm{DeviceConfig::kUncalibratedBatteryScalePpm};

Battery::Battery(const Config& config)
	: config(config)
{
}

void Battery::setScale(uint32_t ppm)
{
	scalePpm.store(ppm);
}

void Battery::setup()
{
	if (kGpio < 0)
	{
		Logger::info("battery", "none: the board's env sets no BATTERY_GPIO");
		return;
	}

	// analogReadMilliVolts calibrates for the global attenuation, 11 dB by default; the pin must match it
	analogSetPinAttenuation(kGpio, ADC_11db);
	Logger::debug("battery", "GPIO%d through a %lu k / %lu k divider", kGpio, (unsigned long)kTopKOhm, (unsigned long)kBottomKOhm);

	setScale(config.device().batteryScalePpm());

	for (size_t i = 0; i < kSamples; ++i)
	{
		read();
	}

	logVoltage();
}

void Battery::update(uint32_t dtMs)
{
	if (kGpio < 0)
	{
		return;
	}

	read();
	lowMs = isLow(millivolts()) ? std::min(lowMs + dtMs, kEmptyForMs) : 0;
	sinceLogMs += dtMs;

	if (sinceLogMs >= kLogPeriodMs)
	{
		sinceLogMs = 0;
		logVoltage();
	}
}

bool Battery::canBeUsed(bool afterSleep) const
{
	const uint32_t mv = millivolts();

	return mv < kPresentFromMv || mv >= (afterSleep ? kMinOperatingMv : kEmptyBelowMv);
}

bool Battery::isEmpty() const
{
	return lowMs >= kEmptyForMs;
}

void Battery::read()
{
	samples[next] = (uint16_t)analogReadMilliVolts(kGpio);
	next = (next + 1) % kSamples;
	count = std::min(count + 1, kSamples);

	const uint32_t uncalibrated = pinSum() * (kTopKOhm + kBottomKOhm) / (count * kBottomKOhm);
	const uint32_t scaled = scaledMillivolts(uncalibrated);

	lastUncalibratedMillivolts.store(uncalibrated);
	lastMillivolts.store(scaled >= kPresentFromMv ? scaled : 0);
}

bool Battery::isLow(uint32_t millivolts)
{
	return millivolts >= kPresentFromMv && millivolts < kEmptyBelowMv;
}

void Battery::logVoltage() const
{
	const uint32_t scaled = scaledMillivolts(lastUncalibratedMillivolts.load());
	const uint32_t centivolts = (scaled + 5) / 10;

	Logger::debug("battery", "%s%lu.%02lu V, GPIO%d %lu mV", scaled >= kPresentFromMv ? "" : "no battery: ", (unsigned long)(centivolts / 100),
		(unsigned long)(centivolts % 100), kGpio, (unsigned long)(pinSum() / count));
}

uint32_t Battery::pinSum() const
{
	uint32_t sum = 0;

	for (size_t i = 0; i < count; ++i)
	{
		sum += samples[i];
	}

	return sum;
}

uint32_t Battery::scaledMillivolts(uint32_t uncalibrated) const
{
	return (uint32_t)((uint64_t)uncalibrated * scalePpm.load() / DeviceConfig::kUncalibratedBatteryScalePpm);
}

}  // namespace w2b
