#pragma once

#include <memory>
#include <vector>

namespace ArkanoidGame
{
	class Block;

	// Command: временно меняет правила игры
	class IGameCommand
	{
	public:
		virtual ~IGameCommand() = default;
		virtual void Execute() = 0;
		virtual void Undo() = 0;
	};

	// Command: все разрушаемые блоки ломаются с одного удара
	class MakeBlocksFragileCommand final : public IGameCommand
	{
	public:
		explicit MakeBlocksFragileCommand(std::vector<std::shared_ptr<Block>>* blocks);

		void Execute() override;
		void Undo() override;

	private:
		std::vector<std::shared_ptr<Block>>* blocks;
		std::vector<int> savedHitCounts;
	};
}
