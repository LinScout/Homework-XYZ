#include "GameStatePlaying.h"
#include "Application.h"
#include "Block.h"
#include "Game.h"
#include "Text.h"
#include "ThreeHitBlock.h"
#include "randomizer.h"

#include <assert.h>
#include <sstream>
#include <algorithm>

namespace ArkanoidGame
{
	namespace
	{
		constexpr float BONUS_DROP_CHANCE = 0.1f;
	}

	void GameStatePlayingData::Init()
	{
		assert(font.loadFromFile(SETTINGS.FONTS_PATH + "Roboto-Regular.ttf"));
		assert(gameOverSoundBuffer.loadFromFile(SETTINGS.SOUNDS_PATH + "Death.wav"));

		factories.emplace(BlockType::Simple, std::make_unique<SimpleBlockFactory>());
		factories.emplace(BlockType::ThreeHit, std::make_unique<ThreeHitBlockFactory>());
		factories.emplace(BlockType::Unbreackable, std::make_unique<UnbreackableBlockFactory>());

		background.setSize(sf::Vector2f(SETTINGS.SCREEN_WIDTH, SETTINGS.SCREEN_HEIGHT));
		background.setPosition(0.f, 0.f);
		background.setFillColor(sf::Color(0, 0, 0));

		scoreText.setFont(font);
		scoreText.setCharacterSize(24);
		scoreText.setFillColor(sf::Color::Yellow);

		livesText.setFont(font);
		livesText.setCharacterSize(24);
		livesText.setFillColor(sf::Color::Cyan);

		inputHintText.setFont(font);
		inputHintText.setCharacterSize(24);
		inputHintText.setFillColor(sf::Color::White);
		inputHintText.setString("Arrows: move | ESC: pause | F5: save | F9: load");
		inputHintText.setOrigin(GetTextOrigin(inputHintText, { 1.f, 0.f }));

		gameObjects.clear();
		blocks.clear();
		bonuses.clear();
		currentLevel = 0;
		lives = SETTINGS.START_LIVES;
		scoreManager.Reset();
		bonusManager = ActiveBonusManager();

		gameObjects.emplace_back(std::make_shared<Platform>(sf::Vector2f({ SETTINGS.SCREEN_WIDTH / 2.f, SETTINGS.SCREEN_HEIGHT - SETTINGS.PLATFORM_HEIGHT / 2.f })));
		auto ball = std::make_shared<Ball>(sf::Vector2f({ SETTINGS.SCREEN_WIDTH / 2.f, SETTINGS.SCREEN_HEIGHT - SETTINGS.PLATFORM_HEIGHT - SETTINGS.BALL_SIZE / 2.f }));
		ball->AddObserver(weak_from_this());
		gameObjects.emplace_back(ball);

		createBlocks();

		gameOverSound.setBuffer(gameOverSoundBuffer);
		UpdateScoreText();
		UpdateLivesText();
		SaveCheckpoint();
	}

	void GameStatePlayingData::HandleWindowEvent(const sf::Event& event)
	{
		if (event.type == sf::Event::KeyPressed)
		{
			if (event.key.code == sf::Keyboard::Escape)
			{
				Application::Instance().GetGame().PauseGame();
			}
			else if (event.key.code == sf::Keyboard::F5)
			{
				SaveCheckpoint();
			}
			else if (event.key.code == sf::Keyboard::F9)
			{
				if (saveCaretaker.LoadFromFile(SETTINGS.RESOURCES_PATH + "last_save.dat"))
				{
					saveCaretaker.RestoreCheckpoint(*this);
				}
			}
		}
	}

	std::shared_ptr<Platform> GameStatePlayingData::GetPlatform() const
	{
		return std::dynamic_pointer_cast<Platform>(gameObjects[0]);
	}

	std::shared_ptr<Ball> GameStatePlayingData::GetBall() const
	{
		return std::dynamic_pointer_cast<Ball>(gameObjects[1]);
	}

	void GameStatePlayingData::Update(float timeDelta)
	{
		static auto updateFunctor = [timeDelta](auto obj) { obj->Update(timeDelta); };

		std::for_each(gameObjects.begin(), gameObjects.end(), updateFunctor);
		std::for_each(blocks.begin(), blocks.end(), updateFunctor);
		std::for_each(bonuses.begin(), bonuses.end(), updateFunctor);

		auto platform = GetPlatform();
		auto ball = GetBall();

		bonusManager.Update(timeDelta, ball, platform, &blocks);
		UpdateBonuses(timeDelta, platform);

		platform->CheckCollision(ball);

		bool needInverseDirX = false;
		bool needInverseDirY = false;
		const bool piercing = ball->IsPiercing();
		bool hasBrokeOneBlock = false;

		blocks.erase(
			std::remove_if(blocks.begin(), blocks.end(),
				[ball, piercing, &hasBrokeOneBlock, &needInverseDirX, &needInverseDirY, this](auto block) {
					if ((!hasBrokeOneBlock || piercing) && block->CheckCollision(ball))
					{
						if (!piercing)
						{
							hasBrokeOneBlock = true;
							const auto ballPos = ball->GetPosition();
							const auto blockRect = block->GetRect();
							GetBallInverse(ballPos, blockRect, needInverseDirX, needInverseDirY);
						}
					}
					return block->IsBroken();
				}),
			blocks.end());

		if (!piercing)
		{
			if (needInverseDirX)
			{
				ball->InvertDirectionX();
			}
			if (needInverseDirY)
			{
				ball->InvertDirectionY();
			}
		}
	}

	void GameStatePlayingData::UpdateBonuses(float timeDelta, const std::shared_ptr<Platform>& platform)
	{
		(void)timeDelta;

		bonuses.erase(
			std::remove_if(bonuses.begin(), bonuses.end(),
				[&](std::shared_ptr<Bonus>& bonus) {
					if (bonus->IsCollected())
					{
						return true;
					}

					if (bonus->GetPosition().y > SETTINGS.SCREEN_HEIGHT)
					{
						return true;
					}

					if (bonus->GetCollision(platform))
					{
						bonusManager.ApplyBonus(bonus->GetType(), GetBall(), platform, &blocks);
						bonus->MarkCollected();
						return true;
					}

					return false;
				}),
			bonuses.end());
	}

	void GameStatePlayingData::Draw(sf::RenderWindow& window)
	{
		window.draw(background);

		static auto drawFunc = [&window](auto object) { object->Draw(window); };
		std::for_each(gameObjects.begin(), gameObjects.end(), drawFunc);
		std::for_each(blocks.begin(), blocks.end(), drawFunc);
		std::for_each(bonuses.begin(), bonuses.end(), drawFunc);

		scoreText.setOrigin(GetTextOrigin(scoreText, { 0.f, 0.f }));
		scoreText.setPosition(10.f, 10.f);
		window.draw(scoreText);

		livesText.setOrigin(GetTextOrigin(livesText, { 0.f, 0.f }));
		livesText.setPosition(10.f, 40.f);
		window.draw(livesText);

		sf::Vector2f viewSize = window.getView().getSize();
		inputHintText.setPosition(viewSize.x - 10.f, 10.f);
		window.draw(inputHintText);
	}

	void GameStatePlayingData::LoadNextLevel()
	{
		if (currentLevel >= levelLoder.GetLevelCount() - 1)
		{
			Game& game = Application::Instance().GetGame();
			game.UpdateRecord(SETTINGS.PLAYER_NAME, scoreManager.GetScore());
			game.WinGame();
		}
		else
		{
			GetPlatform()->restart();
			GetBall()->restart();

			blocks.clear();
			bonuses.clear();
			++currentLevel;
			createBlocks();
			SaveCheckpoint();
		}
	}

	void GameStatePlayingData::createBlocks()
	{
		for (const auto& pair : factories)
		{
			pair.second->ClearCounter();
		}
		auto self = weak_from_this();

		auto level = levelLoder.GetLevel(currentLevel);

		for (auto pairPosBlockTYpe : level.m_blocks)
		{
			auto blockType = pairPosBlockTYpe.second;
			sf::Vector2i pos = pairPosBlockTYpe.first;

			sf::Vector2f position{
				(float)(SETTINGS.BLOCK_SHIFT + SETTINGS.BLOCK_WIDTH / 2.f + pos.x * (SETTINGS.BLOCK_WIDTH + SETTINGS.BLOCK_SHIFT))
				, (float)pos.y * SETTINGS.BLOCK_HEIGHT
			};

			blocks.emplace_back(factories.at(blockType)->CreateBlock(position));
			blocks.back()->AddObserver(self);
		}

		breackableBlocksCount = 0;
		for (const auto& pair : factories)
		{
			breackableBlocksCount += pair.second->GetcreatedBreackableBlocksCount();
		}
	}

	void GameStatePlayingData::rebuildBlocksFromMemento(const std::vector<BlockMementoData>& blockData)
	{
		blocks.clear();
		auto self = weak_from_this();

		for (const auto& data : blockData)
		{
			auto block = factories.at(data.type)->CreateBlock(data.position);
			block->ForceHitCount(data.hitCount);
			block->AddObserver(self);
			blocks.push_back(block);
		}

		breackableBlocksCount = 0;
		for (const auto& block : blocks)
		{
			if (block->GetBlockType() != BlockType::Unbreackable && !block->IsBroken())
			{
				++breackableBlocksCount;
			}
		}
	}

	void GameStatePlayingData::GetBallInverse(const sf::Vector2f& ballPos, const sf::FloatRect& blockRect, bool& needInverseDirX,
		bool& needInverseDirY)
	{
		if (ballPos.y > blockRect.top + blockRect.height)
		{
			needInverseDirY = true;
		}
		if (ballPos.x < blockRect.left)
		{
			needInverseDirX = true;
		}
		if (ballPos.x > blockRect.left + blockRect.width)
		{
			needInverseDirX = true;
		}
	}

	void GameStatePlayingData::UpdateScoreText()
	{
		std::stringstream stream;
		stream << "Score: " << scoreManager.GetScore();
		scoreText.setString(stream.str());
	}

	void GameStatePlayingData::UpdateLivesText()
	{
		std::stringstream stream;
		stream << "Lives: " << lives;
		livesText.setString(stream.str());
	}

	void GameStatePlayingData::SaveCheckpoint()
	{
		saveCaretaker.SaveCheckpoint(*this);
	}

	void GameStatePlayingData::TrySpawnBonus(const sf::Vector2f& position)
	{
		if (random<float>(0.f, 1.f) <= BONUS_DROP_CHANCE)
		{
			bonuses.push_back(BonusFactory::CreateRandomBonus(position));
		}
	}

	PlayingStateMemento GameStatePlayingData::CreateMemento() const
	{
		PlayingStateMemento memento;
		memento.platformPosition = GetPlatform()->GetPosition();
		memento.ballPosition = GetBall()->GetPosition();
		memento.ballDirection = GetBall()->GetDirection();
		memento.ballAngle = GetBall()->GetLastAngle();
		memento.currentLevel = currentLevel;
		memento.score = scoreManager.GetScore();
		memento.breakableBlocksCount = breackableBlocksCount;
		memento.lives = lives;

		for (const auto& block : blocks)
		{
			BlockMementoData data;
			data.position = block->GetPosition();
			data.type = block->GetBlockType();
			data.hitCount = block->GetHitCount();
			memento.blocks.push_back(data);
		}

		return memento;
	}

	void GameStatePlayingData::RestoreMemento(const PlayingStateMemento& memento)
	{
		currentLevel = memento.currentLevel;
		breackableBlocksCount = memento.breakableBlocksCount;
		lives = memento.lives;
		scoreManager.SetScore(memento.score);
		bonuses.clear();
		bonusManager = ActiveBonusManager();

		GetPlatform()->SetPosition(memento.platformPosition);
		GetBall()->SetPosition(memento.ballPosition);
		GetBall()->SetDirection(memento.ballDirection);
		GetBall()->SetLastAngle(memento.ballAngle);
		GetBall()->ChangeAngle(memento.ballAngle);

		rebuildBlocksFromMemento(memento.blocks);
		UpdateScoreText();
		UpdateLivesText();
	}

	void GameStatePlayingData::Notify(std::shared_ptr<IObservable> observable)
	{
		if (auto block = std::dynamic_pointer_cast<Block>(observable); block)
		{
			scoreManager.AddBlockScore(block->GetBlockType());
			UpdateScoreText();
			TrySpawnBonus(block->GetPosition());

			--breackableBlocksCount;
			Game& game = Application::Instance().GetGame();
			if (breackableBlocksCount == 0)
			{
				game.LoadNextLevel();
			}
		}
		else if (auto ball = std::dynamic_pointer_cast<Ball>(observable); ball)
		{
			if (ball->GetPosition().y > gameObjects.front()->GetRect().top)
			{
				--lives;
				UpdateLivesText();

				if (lives > 0 && saveCaretaker.HasCheckpoint())
				{
					const int remainingLives = lives;
					saveCaretaker.RestoreCheckpoint(*this);
					lives = remainingLives;
					UpdateLivesText();
					return;
				}

				gameOverSound.play();
				Game& game = Application::Instance().GetGame();
				game.UpdateRecord(SETTINGS.PLAYER_NAME, scoreManager.GetScore());
				game.LooseGame();
			}
		}
	}
}
