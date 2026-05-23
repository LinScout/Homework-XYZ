#pragma once
#include "SFML/Graphics.hpp"
#include "GameObject.h"
#include "Collidable.h"
#include "IObserver.h"
#include "BallBehavior.h"

#include <memory>

namespace ArkanoidGame
{
	class Ball final : public GameObject, public Colladiable, public IObservable
	{
	public:
		Ball(const sf::Vector2f& position);
		~Ball() = default;
		void Update(float timeDelta) override;

		void InvertDirectionX();
		void InvertDirectionY();

		bool GetCollision(std::shared_ptr<Colladiable> collidable) const  override;
		void ChangeAngle(float x);
		void restart() override;

		bool IsPiercing() const;
		void SetBehavior(std::shared_ptr<IBallBehavior> newBehavior);
		std::shared_ptr<IBallBehavior> GetBehavior() const { return behavior; }

		sf::Vector2f GetDirection() const { return direction; }
		void SetDirection(const sf::Vector2f& newDirection) { direction = newDirection; }
		float GetLastAngle() const { return lastAngle; }
		void SetLastAngle(float angle) { lastAngle = angle; }

	private:
		void OnHit();
		sf::Vector2f direction;
		float lastAngle = 90;
		std::shared_ptr<IBallBehavior> behavior = std::make_shared<NormalBallBehavior>();
	};
}


