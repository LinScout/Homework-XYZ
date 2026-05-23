#pragma once
#include "SFML/Graphics.hpp"
#include "GameObject.h"
#include "Collidable.h"

namespace ArkanoidGame
{
	class Platform : public GameObject, public Colladiable
	{
	public:
		Platform(const sf::Vector2f& position);
		void Update(float timeDelta) override;
		
		bool GetCollision(std::shared_ptr<Colladiable> collidable) const override;
		void OnHit() override {}
		bool CheckCollision(std::shared_ptr<Colladiable> collidable) override;

		void SetSizeScale(float scale);
		void SetSpeedMultiplier(float multiplier);
		float GetSizeScale() const { return sizeScale; }
		float GetSpeedMultiplier() const { return speedMultiplier; }

	private:
		void Move(float speed);
		float sizeScale = 1.f;
		float speedMultiplier = 1.f;
	};
}