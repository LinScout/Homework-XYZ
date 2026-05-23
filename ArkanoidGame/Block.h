#pragma once
#include "Ball.h"
#include "GameObject.h"
#include "Collidable.h"
#include "IDelayedAction.h"
#include "IObserver.h"
#include "BlockTypes.h"

namespace ArkanoidGame
{
	class Block : public GameObject, public Colladiable, public IObservable
	{
	protected:
		virtual void OnHit();
		int hitCount = 1;
	public:
		Block(const sf::Vector2f& position, const sf::Color& color = sf::Color::Green);
		virtual ~Block();
		bool GetCollision(std::shared_ptr<Colladiable> collidableObject) const override;
		void Update(float timeDelta) override;
		bool IsBroken();

		virtual BlockType GetBlockType() const { return BlockType::Simple; }
		int GetHitCount() const { return hitCount; }
		void ForceHitCount(int value) { hitCount = value; }
	};

	class SmoothDestroyableBlock : public Block, public IDelayedAction
	{
	protected:
		void OnHit() override;
		sf::Color color;
	public:
		SmoothDestroyableBlock(const sf::Vector2f& position, const sf::Color& color = sf::Color::Green);
		~SmoothDestroyableBlock() = default;
		void Update(float timeDelta) override;

		bool GetCollision(std::shared_ptr<Colladiable> collidableObject) const override;
		void FinalAction() override;
		void EachTickAction(float deltaTime) override;
	};

	class UnbreackableBlock : public Block
	{
	public:
		UnbreackableBlock(const sf::Vector2f& position);
		void OnHit() override;
		BlockType GetBlockType() const override { return BlockType::Unbreackable; }
		void Update(float) {
			int i = 0;
			++i;
		};
	};
}

