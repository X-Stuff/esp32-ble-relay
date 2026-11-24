#include "Esp32RgbLed.h"

#include <Arduino.h>

namespace w2b
{

Esp32RgbLed::Esp32RgbLed(uint8_t gpio, uint8_t brightnessPercent)
	: gpio(gpio), brightnessPercent(brightnessPercent)
{
}

void Esp32RgbLed::setup()
{
	send(LedColor());
}

void Esp32RgbLed::show(const LedColor& color)
{
	if (color == shown)
	{
		return;
	}

	send(color);
}

void Esp32RgbLed::send(const LedColor& color)
{
	const LedColor sent = color.scaled(brightnessPercent);

	rgbLedWrite(gpio, sent.red(), sent.green(), sent.blue());
	shown = color;
}

}  // namespace w2b
