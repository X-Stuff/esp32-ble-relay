#pragma once

#include "DigitalOut.h"
#include "Led.h"

namespace w2b
{

// A plain LED on one pin: on for every color but off.
class GpioLed : public Led
{
public:
	// pin: the LED's pin; activeLow: the LED is on while the pin is low
	GpioLed(DigitalOut& pin, bool activeLow);

	// configures the pin as an output
	void setup() override;

	// drives the pin: the LED on for every color but off
	void show(const LedColor& color) override;

private:
	DigitalOut& pin;

	bool activeLow;
};

}  // namespace w2b
