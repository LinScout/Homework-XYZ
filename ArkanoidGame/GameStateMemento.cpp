#include "GameStateMemento.h"
#include "GameStatePlaying.h"
#include "Block.h"
#include "Ball.h"
#include "Platform.h"
#include "GameSettings.h"

#include <fstream>
#include <sstream>

namespace ArkanoidGame
{
	void PlayingStateCaretaker::SaveCheckpoint(GameStatePlayingData& playingState)
	{
		checkpoint = std::make_unique<PlayingStateMemento>(playingState.CreateMemento());
		SaveToFile(SETTINGS.RESOURCES_PATH + "last_save.dat");
	}

	void PlayingStateCaretaker::RestoreCheckpoint(GameStatePlayingData& playingState)
	{
		if (!checkpoint)
		{
			return;
		}
		playingState.RestoreMemento(*checkpoint);
	}

	void PlayingStateCaretaker::SaveToFile(const std::string& path) const
	{
		if (!checkpoint)
		{
			return;
		}

		std::ofstream file(path);
		if (!file.is_open())
		{
			return;
		}

		file << checkpoint->platformPosition.x << ' ' << checkpoint->platformPosition.y << '\n';
		file << checkpoint->ballPosition.x << ' ' << checkpoint->ballPosition.y << '\n';
		file << checkpoint->ballDirection.x << ' ' << checkpoint->ballDirection.y << '\n';
		file << checkpoint->ballAngle << '\n';
		file << checkpoint->currentLevel << '\n';
		file << checkpoint->score << '\n';
		file << checkpoint->breakableBlocksCount << '\n';
		file << checkpoint->lives << '\n';
		file << checkpoint->blocks.size() << '\n';

		for (const auto& block : checkpoint->blocks)
		{
			file << block.position.x << ' ' << block.position.y << ' '
				<< static_cast<int>(block.type) << ' ' << block.hitCount << '\n';
		}
	}

	bool PlayingStateCaretaker::LoadFromFile(const std::string& path)
	{
		std::ifstream file(path);
		if (!file.is_open())
		{
			return false;
		}

		auto memento = std::make_unique<PlayingStateMemento>();
		file >> memento->platformPosition.x >> memento->platformPosition.y;
		file >> memento->ballPosition.x >> memento->ballPosition.y;
		file >> memento->ballDirection.x >> memento->ballDirection.y;
		file >> memento->ballAngle;
		file >> memento->currentLevel;
		file >> memento->score;
		file >> memento->breakableBlocksCount;
		file >> memento->lives;

		size_t blockCount = 0;
		file >> blockCount;
		memento->blocks.reserve(blockCount);
		for (size_t i = 0; i < blockCount; ++i)
		{
			BlockMementoData data;
			int type = 0;
			file >> data.position.x >> data.position.y >> type >> data.hitCount;
			data.type = static_cast<BlockType>(type);
			memento->blocks.push_back(data);
		}

		checkpoint = std::move(memento);
		return true;
	}
}
