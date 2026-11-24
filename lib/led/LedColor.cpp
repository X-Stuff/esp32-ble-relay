#include "LedColor.h"

#include <algorithm>

namespace w2b
{

namespace
{

uint8_t scaleChannel(uint8_t channel, uint32_t percent)
{
	return static_cast<uint8_t>((channel * percent + 50) / 100);
}

}  // namespace

LedColor LedColor::scaled(uint8_t percent) const
{
	const uint32_t share = std::min<uint32_t>(percent, 100);

	return LedColor(scaleChannel(r, share), scaleChannel(g, share), scaleChannel(b, share));
}

}  // namespace w2b
