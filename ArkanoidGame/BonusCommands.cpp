#include "BonusCommands.h"
#include "Block.h"
#include "ThreeHitBlock.h"

namespace ArkanoidGame
{
	MakeBlocksFragileCommand::MakeBlocksFragileCommand(std::vector<std::shared_ptr<Block>>* blocks)
		: blocks(blocks)
	{
	}

	void MakeBlocksFragileCommand::Execute()
	{
		savedHitCounts.clear();
		for (auto& block : *blocks)
		{
			if (dynamic_cast<UnbreackableBlock*>(block.get()))
			{
				continue;
			}
			savedHitCounts.push_back(block->GetHitCount());
			block->ForceHitCount(1);
		}
	}

	void MakeBlocksFragileCommand::Undo()
	{
		size_t index = 0;
		for (auto& block : *blocks)
		{
			if (dynamic_cast<UnbreackableBlock*>(block.get()))
			{
				continue;
			}
			if (index < savedHitCounts.size())
			{
				block->ForceHitCount(savedHitCounts[index++]);
			}
		}
		savedHitCounts.clear();
	}
}
