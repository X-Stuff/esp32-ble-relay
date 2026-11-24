#pragma once

#include <cstdint>

#include "Component.h"
#include "Led.h"
#include "LedColor.h"

namespace w2b
{

// A pattern of the status LED, each in its own color (LedIndicator::colorOf); a plain LED shows the timing only
enum class LedPattern : uint8_t
{
	// always off; white while flicker() inverts it
	Off,

	// always on, cyan: BLE connected
	Solid,

	// on 500 ms, off 500 ms, blue: captive portal / access point
	Blink1Hz,

	// on 100 ms, off 100 ms, yellow: WiFi connecting
	Blink5Hz,

	// on 50 ms every 3 s, green: WiFi up, no BLE
	Heartbeat3s,

	// two 100 ms blinks every 2 s, magenta: rule paused
	DoubleBlink,

	// on 100 ms, off 100 ms, red: battery empty, the relay goes to sleep
	BatteryEmpty,
};

// The status LED: plays a LedPattern in its color, stepped by update(dtMs), inverted briefly by flicker(). set() and flicker()
// may be called from a task other than update()'s: a torn write costs at most one glitch of one update period.
class LedIndicator : public Component
{
public:
	// how long flicker() inverts the pattern's level, marking traffic
	static constexpr uint32_t kFlickerMs = 50;

	// output: the LED
	explicit LedIndicator(Led& output);

	// the pattern being played
	inline LedPattern pattern() const { return current; }

	// the color pattern is shown in while on
	static LedColor colorOf(LedPattern pattern);

	// sets up the LED and shows the current color
	void setup() override;

	// advances the pattern and the flicker by dtMs and shows the color
	void update(uint32_t dtMs) override;

	// Switching to another pattern restarts its phase; the same pattern is a no-op.
	void set(LedPattern pattern);

	// inverts the pattern's level for kFlickerMs
	void flicker();

	// the level: the pattern's, inverted while a flicker lasts
	bool isOn() const;

	// what setup() and update() show: the pattern's color while isOn(), else off
	LedColor color() const;

private:
	// the pattern's level at phaseMs
	bool patternOn() const;

	void showColor();

	Led& output;

	LedPattern current = LedPattern::Off;

	// position inside the pattern period
	uint32_t phaseMs = 0;

	// remaining inverted time
	uint32_t flickerLeftMs = 0;
};

}  // namespace w2b
