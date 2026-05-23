#pragma once

#include <memory>

namespace ArkanoidGame
{
	// Decorator: поведение мяча (скорость и пробивание блоков)
	class IBallBehavior
	{
	public:
		virtual ~IBallBehavior() = default;
		virtual float GetSpeedMultiplier() const = 0;
		virtual bool IsPiercing() const = 0;
	};

	class NormalBallBehavior final : public IBallBehavior
	{
	public:
		float GetSpeedMultiplier() const override { return 1.f; }
		bool IsPiercing() const override { return false; }
	};

	class FireBallDecorator final : public IBallBehavior
	{
	public:
		explicit FireBallDecorator(std::shared_ptr<IBallBehavior> inner)
			: wrapped(std::move(inner))
		{
		}

		float GetSpeedMultiplier() const override { return wrapped->GetSpeedMultiplier() * 1.8f; }
		bool IsPiercing() const override { return true; }

	private:
		std::shared_ptr<IBallBehavior> wrapped;
	};
}
