#pragma once

#include "BlockTypes.h"
#include <memory>

namespace ArkanoidGame
{
	// Strategy: разные типы блоков дают разное количество очков
	class IScoreStrategy
	{
	public:
		virtual ~IScoreStrategy() = default;
		virtual int GetPointsForBlock(BlockType type) const = 0;
	};

	class DefaultScoreStrategy final : public IScoreStrategy
	{
	public:
		int GetPointsForBlock(BlockType type) const override;
	};

	class ScoreManager
	{
	public:
		explicit ScoreManager(std::unique_ptr<IScoreStrategy> strategy = std::make_unique<DefaultScoreStrategy>());

		void AddBlockScore(BlockType type);
		int GetScore() const { return score; }
		void SetScore(int value) { score = value; }
		void Reset();
		void SetStrategy(std::unique_ptr<IScoreStrategy> newStrategy);

	private:
		int score = 0;
		std::unique_ptr<IScoreStrategy> strategy;
	};
}
