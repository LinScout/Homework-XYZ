#pragma once
#include <memory>

#include "Block.h"
#include "Collidable.h"


namespace ArkanoidGame {
	class ThreeHitBlock : public SmoothDestroyableBlock
	{
	public:
		ThreeHitBlock(const sf::Vector2f& position);
		BlockType GetBlockType() const override { return BlockType::ThreeHit; }

	private:
		void OnHit() override;

		void StageChange();


	};
}

