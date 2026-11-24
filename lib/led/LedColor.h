#pragma once

#include <cstdint>

namespace w2b
{

// A color of the status LED, 0 to 255 a channel; all three 0 is off. A plain LED shows every other color as on.
class LedColor
{
public:
	// off
	constexpr LedColor() = default;

	// red, green, blue: 0 to 255 each
	constexpr LedColor(uint8_t red, uint8_t green, uint8_t blue)
		: r(red), g(green), b(blue)
	{
	}

	// the red channel
	inline constexpr uint8_t red() const { return r; }

	// the green channel
	inline constexpr uint8_t green() const { return g; }

	// the blue channel
	inline constexpr uint8_t blue() const { return b; }

	// all three channels 0
	inline constexpr bool isOff() const { return r == 0 && g == 0 && b == 0; }

	// the same three channels
	bool operator==(const LedColor& other) const = default;

	// every channel at percent of its value, rounded; above 100 counts as 100
	LedColor scaled(uint8_t percent) const;

private:
	uint8_t r = 0;

	uint8_t g = 0;

	uint8_t b = 0;
};

}  // namespace w2b
