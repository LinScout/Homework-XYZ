#include "Bonus.h"
#include "Ball.h"
#include "Platform.h"
#include "BallBehavior.h"
#include "BonusCommands.h"
#include "PlatformModifier.h"
#include "GameSettings.h"
#include "randomizer.h"

#include <algorithm>

namespace ArkanoidGame
{
	namespace
	{
		constexpr float BONUS_FALL_SPEED = 180.f;
		constexpr float BONUS_SIZE = 18.f;
	}

	std::shared_ptr<Bonus> BonusFactory::CreateRandomBonus(const sf::Vector2f& position)
	{
		const int roll = random<int>(0, 2);
		const BonusType type = static_cast<BonusType>(roll);
		return std::make_shared<Bonus>(type, position);
	}

	Bonus::Bonus(BonusType type, const sf::Vector2f& position)
		: GameObject(SETTINGS.TEXTURES_PATH + "ball.png", position, BONUS_SIZE, BONUS_SIZE)
		, bonusType(type)
	{
		switch (bonusType)
		{
		case BonusType::FireBall:
			sprite.setColor(sf::Color(255, 120, 0));
			break;
		case BonusType::FragileBlocks:
			sprite.setColor(sf::Color(180, 80, 255));
			break;
		case BonusType::WidePlatform:
			sprite.setColor(sf::Color(80, 220, 120));
			break;
		}
	}

	void Bonus::Update(float timeDelta)
	{
		const auto pos = sprite.getPosition() + sf::Vector2f(0.f, BONUS_FALL_SPEED * timeDelta);
		sprite.setPosition(pos);
	}

	bool Bonus::GetCollision(std::shared_ptr<Colladiable> collidable) const
	{
		auto platform = std::dynamic_pointer_cast<Platform>(collidable);
		if (!platform)
		{
			return false;
		}
		return GetRect().intersects(platform->GetRect());
	}

	void ActiveBonusManager::ApplyBonus(BonusType type,
		const std::shared_ptr<Ball>& ball,
		const std::shared_ptr<Platform>& platform,
		std::vector<std::shared_ptr<Block>>* blocks)
	{
		ActiveEffect effect;
		effect.type = type;
		effect.remainingTime = random<float>(5.f, 10.f);

		switch (type)
		{
		case BonusType::FireBall:
			effect.previousBallBehavior = ball->GetBehavior();
			ball->SetBehavior(std::make_shared<FireBallDecorator>(ball->GetBehavior()));
			break;
		case BonusType::FragileBlocks:
			effect.command = std::make_unique<MakeBlocksFragileCommand>(blocks);
			effect.command->Execute();
			break;
		case BonusType::WidePlatform:
			effect.platformModifier = std::make_unique<WidePlatformModifier>();
			effect.platformModifier->Apply(*platform);
			break;
		}

		activeEffects.push_back(std::move(effect));
	}

	void ActiveBonusManager::Update(float timeDelta,
		const std::shared_ptr<Ball>& ball,
		const std::shared_ptr<Platform>& platform,
		std::vector<std::shared_ptr<Block>>* blocks)
	{
		(void)blocks;

		for (auto& effect : activeEffects)
		{
			effect.remainingTime -= timeDelta;
		}

		activeEffects.erase(
			std::remove_if(activeEffects.begin(), activeEffects.end(),
				[&](ActiveEffect& effect) {
					if (effect.remainingTime > 0.f)
					{
						return false;
					}

					switch (effect.type)
					{
					case BonusType::FireBall:
						if (effect.previousBallBehavior)
						{
							ball->SetBehavior(effect.previousBallBehavior);
						}
						break;
					case BonusType::FragileBlocks:
						if (effect.command)
						{
							effect.command->Undo();
						}
						break;
					case BonusType::WidePlatform:
						if (effect.platformModifier)
						{
							effect.platformModifier->Revert(*platform);
						}
						break;
					}
					return true;
				}),
			activeEffects.end());
	}
}
