#pragma once

#include <array>
#include <atomic>
#include <cstddef>
#include <cstdint>

#include "Component.h"

namespace w2b
{

class Config;

// The battery on the board env's BATTERY_GPIO, through its divider; optional, one per board, firmware only. The voltage is the
// mean of the last kSamples readings, times the configuration's battery scale; under kPresentFromMv it is 0: no battery. Without
// BATTERY_GPIO it reads nothing. canBeUsed() and isEmpty() say when the relay must sleep instead of running on an empty battery.
class Battery : public Component
{
public:
	// pin readings the mean spans, one per update
	static constexpr size_t kSamples = 20;

	// from here a battery is present; below it the voltage is 0: no battery, or one too low to run the chip
	static constexpr uint32_t kPresentFromMv = 2500;

	// below this the battery is empty
	static constexpr uint32_t kEmptyBelowMv = 3000;

	// the lowest voltage the relay starts from after a sleep; a cell at rest shows about 100 mV more than under load, so from
	// kEmptyBelowMv it would start, go down and sleep again every minute
	static constexpr uint32_t kMinOperatingMv = 3200;

	// the voltage must stay below kEmptyBelowMv this long without a break; a radio burst pulls it down for a moment
	static constexpr uint32_t kEmptyForMs = 10000;

	// the period of the debug line with the voltage
	static constexpr uint32_t kLogPeriodMs = 60000;

	// config: holds the battery scale, read by setup()
	explicit Battery(const Config& config);

	// the voltage from the mean, scaled; 0: no battery
	inline static uint32_t millivolts() { return lastMillivolts.load(); }

	// the voltage from the mean through the divider alone: no scale, no kPresentFromMv
	inline static uint32_t uncalibratedMillivolts() { return lastUncalibratedMillivolts.load(); }

	// ppm: the configuration's battery_scale_ppm, in use from the next reading
	static void setScale(uint32_t ppm);

	// sets the pin's attenuation to 11 dB (the range up to about 2.45 V), reads the scale and takes kSamples readings at once, so
	// millivolts() and canBeUsed() are ready before the first update()
	void setup() override;

	// reads the pin once into the ring of the last kSamples readings and counts how long the battery has been empty
	void update(uint32_t dtMs) override;

	// false: a battery is present but too low to start. The limit is kEmptyBelowMv, the same as isEmpty() uses; afterSleep, the
	// wake-up from deep sleep, raises it to kMinOperatingMv
	bool canBeUsed(bool afterSleep) const;

	// true once a battery has been below kEmptyBelowMv for kEmptyForMs; the relay must sleep
	bool isEmpty() const;

private:
	void read();

	// a battery is present and empty
	static bool isLow(uint32_t millivolts);

	void logVoltage() const;

	uint32_t pinSum() const;

	uint32_t scaledMillivolts(uint32_t uncalibrated) const;

	static std::atomic<uint32_t> lastMillivolts;

	static std::atomic<uint32_t> lastUncalibratedMillivolts;

	// the configuration's battery scale, parts per million
	static std::atomic<uint32_t> scalePpm;

	const Config& config;

	// the pin's last readings, mV; the first `count` hold readings
	std::array<uint16_t, kSamples> samples{};

	// where the next reading goes
	size_t next = 0;

	size_t count = 0;

	uint32_t sinceLogMs = 0;

	// how long the voltage has been low, at most kEmptyForMs
	uint32_t lowMs = 0;
};

}  // namespace w2b
