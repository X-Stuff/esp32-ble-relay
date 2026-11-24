#pragma once

#include "LedColor.h"

namespace w2b
{

// The status LED's output. The firmware drives an RGB LED (lib/esp32/Esp32RgbLed) or a plain one on a GPIO (GpioLed); tests record
// what it shows.
class Led
{
public:
	virtual ~Led() = default;

	// prepares the output
	virtual void setup() = 0;

	// shows color; LedColor() is off
	virtual void show(const LedColor& color) = 0;
};

}  // namespace w2b
