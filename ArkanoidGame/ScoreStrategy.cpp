#include "ScoreStrategy.h"

namespace ArkanoidGame
{
	int DefaultScoreStrategy::GetPointsForBlock(BlockType type) const
	{
		switch (type)
		{
		case BlockType::Simple:
			return 10;
		case BlockType::ThreeHit:
			return 30;
		case BlockType::Unbreackable:
			return 0;
		default:
			return 0;
		}
	}

	ScoreManager::ScoreManager(std::unique_ptr<IScoreStrategy> strategy)
		: strategy(std::move(strategy))
	{
	}

	void ScoreManager::AddBlockScore(BlockType type)
	{
		score += strategy->GetPointsForBlock(type);
	}

	void ScoreManager::Reset()
	{
		score = 0;
	}

	void ScoreManager::SetStrategy(std::unique_ptr<IScoreStrategy> newStrategy)
	{
		strategy = std::move(newStrategy);
	}
}
