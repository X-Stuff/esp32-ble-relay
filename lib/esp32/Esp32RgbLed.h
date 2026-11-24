#pragma once

#include <cstdint>

#include "Led.h"
#include "LedColor.h"

namespace w2b
{

// A WS2812-type RGB LED on one GPIO, sent in GRB order through the core's RMT driver (rgbLedWrite). Firmware only.
class Esp32RgbLed : public Led
{
public:
	// gpio: the LED's data in; brightnessPercent: every color is shown at this percent of its value
	Esp32RgbLed(uint8_t gpio, uint8_t brightnessPercent);

	// sends off
	void setup() override;

	// sends color at brightnessPercent; the color the LED shows already is not sent again
	void show(const LedColor& color) override;

private:
	void send(const LedColor& color);

	uint8_t gpio;

	uint8_t brightnessPercent;

	// the color last sent, before scaling
	LedColor shown;
};

}  // namespace w2b
