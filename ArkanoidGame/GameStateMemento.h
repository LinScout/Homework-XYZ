#pragma once

#include "BlockTypes.h"
#include "SFML/Graphics.hpp"

#include <memory>
#include <string>
#include <vector>

namespace ArkanoidGame
{
	class Block;
	class Ball;
	class Platform;
	class GameStatePlayingData;

	struct BlockMementoData
	{
		sf::Vector2f position;
		BlockType type = BlockType::Simple;
		int hitCount = 1;
	};

	// Memento: снимок состояния уровня
	class PlayingStateMemento
	{
	public:
		sf::Vector2f platformPosition;
		sf::Vector2f ballPosition;
		sf::Vector2f ballDirection;
		float ballAngle = 90.f;
		std::vector<BlockMementoData> blocks;
		int currentLevel = 0;
		int score = 0;
		int breakableBlocksCount = 0;
		int lives = 0;
	};

	// Caretaker: создаёт, восстанавливает и сохраняет Memento
	class PlayingStateCaretaker
	{
	public:
		void SaveCheckpoint(GameStatePlayingData& playingState);
		void RestoreCheckpoint(GameStatePlayingData& playingState);
		bool HasCheckpoint() const { return checkpoint != nullptr; }

		void SaveToFile(const std::string& path) const;
		bool LoadFromFile(const std::string& path);

		const PlayingStateMemento* GetCheckpoint() const { return checkpoint.get(); }

	private:
		std::unique_ptr<PlayingStateMemento> checkpoint;
	};
}
