#include "GpioLed.h"

namespace w2b
{

GpioLed::GpioLed(DigitalOut& pin, bool activeLow)
	: pin(pin), activeLow(activeLow)
{
}

void GpioLed::setup()
{
	pin.setup();
}

void GpioLed::show(const LedColor& color)
{
	pin.write(!color.isOff() != activeLow);
}

}  // namespace w2b
