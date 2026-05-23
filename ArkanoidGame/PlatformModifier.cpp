#include "PlatformModifier.h"
#include "Platform.h"

namespace ArkanoidGame
{
	void WidePlatformModifier::Apply(Platform& platform)
	{
		platform.SetSizeScale(1.6f);
	}

	void WidePlatformModifier::Revert(Platform& platform)
	{
		platform.SetSizeScale(1.f);
	}

	void FastPlatformModifier::Apply(Platform& platform)
	{
		platform.SetSpeedMultiplier(1.5f);
	}

	void FastPlatformModifier::Revert(Platform& platform)
	{
		platform.SetSpeedMultiplier(1.f);
	}
}
