#pragma once

#include "GameObject.h"
#include "Collidable.h"
#include "BallBehavior.h"
#include "BonusCommands.h"
#include "PlatformModifier.h"
#include "SFML/Graphics.hpp"

#include <memory>
#include <vector>

namespace ArkanoidGame
{
	class Platform;
	class Ball;
	class Block;
	class ActiveBonusManager;

	enum class BonusType
	{
		FireBall,
		FragileBlocks,
		WidePlatform
	};

	// Factory Method: создаёт падающие бонусы
	class BonusFactory
	{
	public:
		static std::shared_ptr<class Bonus> CreateRandomBonus(const sf::Vector2f& position);
	};

	class Bonus final : public GameObject, public Colladiable
	{
	public:
		Bonus(BonusType type, const sf::Vector2f& position);

		void Update(float timeDelta) override;
		bool GetCollision(std::shared_ptr<Colladiable> collidable) const override;
		void OnHit() override {}

		BonusType GetType() const { return bonusType; }
		bool IsCollected() const { return collected; }
		void MarkCollected() { collected = true; }

	private:
		BonusType bonusType;
		bool collected = false;
	};

	class ActiveBonusManager
	{
	public:
		void ApplyBonus(BonusType type,
			const std::shared_ptr<Ball>& ball,
			const std::shared_ptr<Platform>& platform,
			std::vector<std::shared_ptr<Block>>* blocks);

		void Update(float timeDelta,
			const std::shared_ptr<Ball>& ball,
			const std::shared_ptr<Platform>& platform,
			std::vector<std::shared_ptr<Block>>* blocks);

		bool HasActiveBonus() const { return !activeEffects.empty(); }

	private:
		struct ActiveEffect
		{
			BonusType type = BonusType::FireBall;
			float remainingTime = 0.f;
			std::unique_ptr<IGameCommand> command;
			std::unique_ptr<IPlatformModifier> platformModifier;
			std::shared_ptr<IBallBehavior> previousBallBehavior;
		};

		std::vector<ActiveEffect> activeEffects;
	};
}
