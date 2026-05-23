#pragma once
#include "SFML/Graphics.hpp"
#include "SFML/Audio.hpp"
#include "GameStateData.h"
#include "Platform.h"
#include "Ball.h"
#include "LevelLoader.h"
#include "BlockFactory.h"
#include "IObserver.h"
#include "ScoreStrategy.h"
#include "GameStateMemento.h"
#include "Bonus.h"

#include <unordered_map>

namespace ArkanoidGame
{
	class Game;
	class Block;
	class BlockFactory;
	class PlayingStateCaretaker;

	class GameStatePlayingData : public GameStateData, public IObserver, public std::enable_shared_from_this<GameStatePlayingData>
	{
		friend class PlayingStateCaretaker;
	public:
		void Init() override;
		void HandleWindowEvent(const sf::Event& event) override;
		void Update(float timeDelta) override;
		void Draw(sf::RenderWindow& window) override;
		void LoadNextLevel();
		void Notify(std::shared_ptr<IObservable> observable) override;

		int GetScore() const { return scoreManager.GetScore(); }
		int GetLives() const { return lives; }

		PlayingStateMemento CreateMemento() const;
		void RestoreMemento(const PlayingStateMemento& memento);

	private:
		void createBlocks();
		void rebuildBlocksFromMemento(const std::vector<BlockMementoData>& blockData);
		void GetBallInverse(const sf::Vector2f& ballPos, const sf::FloatRect& blockRect, bool& needInverseDirX,
			bool& needInverseDirY);
		void UpdateScoreText();
		void UpdateLivesText();
		void SaveCheckpoint();
		void TrySpawnBonus(const sf::Vector2f& position);
		void UpdateBonuses(float timeDelta, const std::shared_ptr<Platform>& platform);
		std::shared_ptr<Platform> GetPlatform() const;
		std::shared_ptr<Ball> GetBall() const;

		// Resources
		sf::Font font;
		sf::SoundBuffer gameOverSoundBuffer;

		// Game data
		std::vector<std::shared_ptr<GameObject>> gameObjects;
		std::vector<std::shared_ptr<Block>> blocks;
		std::vector<std::shared_ptr<Bonus>> bonuses;

		// UI data
		sf::Text scoreText;
		sf::Text livesText;
		sf::Text inputHintText;
		sf::RectangleShape background;

		// Sounds
		sf::Sound gameOverSound;

		//Blocks creator
		std::unordered_map<BlockType, std::unique_ptr<BlockFactory>> factories;
		int breackableBlocksCount = 0;

		//Levels
		LevelLoader levelLoder;
		int currentLevel = 0;

		ScoreManager scoreManager;
		PlayingStateCaretaker saveCaretaker;
		ActiveBonusManager bonusManager;
		int lives = 3;
	};
}
