#pragma once

namespace ArkanoidGame
{
	class Platform;

	// Strategy: изменение размера/скорости платформы
	class IPlatformModifier
	{
	public:
		virtual ~IPlatformModifier() = default;
		virtual void Apply(Platform& platform) = 0;
		virtual void Revert(Platform& platform) = 0;
	};

	class WidePlatformModifier final : public IPlatformModifier
	{
	public:
		void Apply(Platform& platform) override;
		void Revert(Platform& platform) override;
	};

	class FastPlatformModifier final : public IPlatformModifier
	{
	public:
		void Apply(Platform& platform) override;
		void Revert(Platform& platform) override;
	};
}
