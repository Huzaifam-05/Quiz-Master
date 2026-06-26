#include "Game.h"

Game::Game()
{
	window.create(sf::VideoMode(1920, 1080), "Quiz Game",
		sf::Style::Default);
	window.setPosition(sf::Vector2i(0, 0));

	window.setFramerateLimit(60);

	srand(static_cast<unsigned>(time(nullptr)));

	timeLeft = 10;
	noofQuestions = 10;


	loadAssets();

	loadSettings();

	currentState = MAIN_MENU;

	setupMainMenu();

	setupCategoryMenu();
	setupDifficultyMenu();

	setupNameScreen();
	playerNameInput = "";

	categoryChoice = 0;
	difficultyChoice = 1;

	setupQuizScreen();
	setupResultScreen();
	currentQuestion = 0;
	score = 0;
	streak = 0;

	setupHighScoreScreen();
	setupSettingsScreen();

	loadHighScores();

	questionsAnswered = 0;

	answerLocked = false;
	waitingNextQuestion = false;

	selectedAnswer = -1;
	correctAnswers = 0;
	wrongAnswers = 0;
}

void Game::processEvents()
{
	sf::Event event;

	while (window.pollEvent(event))
	{
		if (currentState == NAME_SCREEN)
		{
			if (event.type == sf::Event::TextEntered)
			{
				if (event.text.unicode == 8)
				{
					if (!playerNameInput.empty())
					{
						playerNameInput.pop_back();
					}
				}
				else if (event.text.unicode >= 32 && event.text.unicode <= 126)
				{
					if (playerNameInput.length() < 20)
					{
						playerNameInput += static_cast<char>(event.text.unicode);
					}
				}

				playerNameText.setString(playerNameInput);
			}
		}

		if (event.type == sf::Event::Closed)
		{
			window.close();
		}

		if (currentState == MAIN_MENU)
		{

			if (event.type == sf::Event::MouseButtonPressed)
			{
				sf::Vector2f mouse =
					window.mapPixelToCoords(
						sf::Mouse::getPosition(window));

				if (startButton.getGlobalBounds().contains(mouse))
				{
					currentState = CATEGORY_MENU;
				}

				else if (highscoreButton.getGlobalBounds().contains(mouse))
				{
					currentState = HIGHSCORES;
				}

				else if (settingsButton.getGlobalBounds().contains(mouse))
				{
					currentState = SETTINGS;
				}

				else if (exitButton.getGlobalBounds().contains(mouse))
				{
					window.close();
				}
			}
		}

		else if (currentState == CATEGORY_MENU)
		{
			if (event.type == sf::Event::MouseButtonPressed)
			{
				sf::Vector2f mouse =
					window.mapPixelToCoords(
						sf::Mouse::getPosition(window));

				if (scienceButton.getGlobalBounds().contains(mouse))
				{
					categoryChoice = 1;
					currentState = DIFFICULTY_MENU;
				}

				else if (computerButton.getGlobalBounds().contains(mouse))
				{
					categoryChoice = 2;
					currentState = DIFFICULTY_MENU;
				}

				else if (sportsButton.getGlobalBounds().contains(mouse))
				{
					categoryChoice = 3;
					currentState = DIFFICULTY_MENU;
				}

				else if (historyButton.getGlobalBounds().contains(mouse))
				{
					categoryChoice = 4;
					currentState = DIFFICULTY_MENU;
				}

				else if (iqButton.getGlobalBounds().contains(mouse))
				{
					categoryChoice = 5;
					currentState = DIFFICULTY_MENU;
				}

				else if (backButton.getGlobalBounds().contains(mouse))
				{
					currentState = MAIN_MENU;
				}
			}
		}

		else if (currentState == DIFFICULTY_MENU)
		{
			if (event.type == sf::Event::MouseButtonPressed)
			{
				sf::Vector2f mouse =
					window.mapPixelToCoords(
						sf::Mouse::getPosition(window));

				if (easyButton.getGlobalBounds().contains(mouse))
				{
					difficultyChoice = 1;
					currentState = NAME_SCREEN;
				}

				else if (mediumButton.getGlobalBounds().contains(mouse))
				{
					difficultyChoice = 2;
					currentState = NAME_SCREEN;
				}

				else if (hardButton.getGlobalBounds().contains(mouse))
				{
					difficultyChoice = 3;
					currentState = NAME_SCREEN;
				}

				else if (difficultyBackButton.getGlobalBounds().contains(mouse))
				{
					currentState = CATEGORY_MENU;
				}
			}
		}

		else if (currentState == NAME_SCREEN)
		{
			if (event.type == sf::Event::MouseButtonPressed)
			{
				sf::Vector2f mouse =
					window.mapPixelToCoords(
						sf::Mouse::getPosition(window));

				if (startQuizButton.getGlobalBounds().contains(mouse))
				{
					if (!playerNameInput.empty())
					{
						playerName = playerNameInput;

						switch (categoryChoice)
						{
						case 1:
							loadingQuestions("data/science.txt");
							break;

						case 2:
							loadingQuestions("data/computer.txt");
							break;

						case 3:
							loadingQuestions("data/sports.txt");
							break;

						case 4:
							loadingQuestions("data/history.txt");
							break;

						case 5:
							loadingQuestions("data/iq.txt");
							break;
						}

						score = 0;
						streak = 0;

						correctAnswers = 0;
						wrongAnswers = 0;

						questionsAnswered = 0;

						updateScoreText();

						for (int i = 0; i < length; i++)
						{
							used[i] = false;
						}

						currentQuestion = getRandomQuestion();

						loadQuestion(currentQuestion);

						currentState = QUIZ;
					}
				}

				else if (nameBackButton.getGlobalBounds().contains(mouse))
				{
					currentState = DIFFICULTY_MENU;
				}
			}
		}

		else if (currentState == QUIZ)
		{
			sf::Vector2f mouse =
				window.mapPixelToCoords(
					sf::Mouse::getPosition(window));

			if (!answerLocked)
			{
				for (int i = 0; i < 4; i++)
				{
					if (optionButton[i].getGlobalBounds().contains(mouse))
					{
						optionButton[i].setFillColor(
							sf::Color(80, 150, 255));

						optionButton[i].setScale(1.02f, 1.02f);
					}
					else
					{
						optionButton[i].setFillColor(
							sf::Color(52, 73, 94));

						optionButton[i].setScale(1.f, 1.f);
					}
				}
			}

			if (event.type == sf::Event::MouseButtonPressed &&
				event.mouseButton.button == sf::Mouse::Left)
			{
				if (answerLocked)
				{
					continue;
				}

				for (int i = 0; i < 4; i++)
				{
					if (optionButton[i].getGlobalBounds().contains(mouse))
					{
						selectedAnswer = i + 1;

						checkAnswer(selectedAnswer);

						break;
					}
				}
			}
		}

		else if (currentState == RESULT_SCREEN)
		{
			if (event.type == sf::Event::MouseButtonPressed)
			{
				sf::Vector2f mouse =
					window.mapPixelToCoords(
						sf::Mouse::getPosition(window));

				if (playAgainButton.getGlobalBounds().contains(mouse))
				{
					currentState = CATEGORY_MENU;
				}
				else if (menuButton.getGlobalBounds().contains(mouse))
				{
					currentState = MAIN_MENU;
				}
			}
		}

		else if (currentState == HIGHSCORES)
		{
			if (event.type == sf::Event::MouseButtonPressed)
			{
				sf::Vector2f mouse =
					window.mapPixelToCoords(
						sf::Mouse::getPosition(window));


				if (highscoreBackButton.getGlobalBounds().contains(mouse))
				{
					currentState = MAIN_MENU;
				}
			}
		}

		else if (currentState == SETTINGS)
		{
			if (event.type == sf::Event::MouseButtonPressed)
			{
				sf::Vector2f mouse =
					window.mapPixelToCoords(
						sf::Mouse::getPosition(window));

				if (questionsMinusButton.getGlobalBounds().contains(mouse))
				{
					if (noofQuestions > 5)
					{
						noofQuestions--;
					}
				}

				else if (questionsPlusButton.getGlobalBounds().contains(mouse))
				{
					if (noofQuestions < 20)
					{
						noofQuestions++;
					}
				}

				else if (timerMinusButton.getGlobalBounds().contains(mouse))
				{
					if (timeLeft > 5)
					{
						timeLeft--;
					}
				}

				else if (timerPlusButton.getGlobalBounds().contains(mouse))
				{
					if (timeLeft < 30)
					{
						timeLeft++;
					}
				}

				else if (settingsSaveButton.getGlobalBounds().contains(mouse))
				{
					saveSettings();

					currentState = MAIN_MENU;
				}

				else if (settingsBackButton.getGlobalBounds().contains(mouse))
				{
					loadSettings();

					currentState = MAIN_MENU;
				}
			}
		}
	}
}

void Game::render()
{
	window.clear();

	window.draw(background);

	if (currentState == MAIN_MENU)
	{
		window.draw(title);
		window.draw(developerText);

		window.draw(startButton);
		window.draw(highscoreButton);
		window.draw(settingsButton);
		window.draw(exitButton);

		window.draw(startText);
		window.draw(highscoreText);
		window.draw(settingsText);
		window.draw(exitText);
	}

	else if (currentState == CATEGORY_MENU)
	{
		window.draw(categoryTitle);

		sf::RectangleShape* buttons[] =
		{
			&scienceButton,
			&computerButton,
			&sportsButton,
			&historyButton,
			&iqButton,
			&backButton
		};

		sf::Text* texts[] =
		{
			&scienceText,
			&computerText,
			&sportsText,
			&historyText,
			&iqText,
			&backText
		};

		for (int i = 0;i < 6;i++)
		{
			window.draw(*buttons[i]);
			window.draw(*texts[i]);
		}
	}

	else if (currentState == DIFFICULTY_MENU)
	{
		window.draw(difficultyTitle);

		window.draw(easyButton);
		window.draw(mediumButton);
		window.draw(hardButton);
		window.draw(difficultyBackButton);

		window.draw(easyText);
		window.draw(mediumText);
		window.draw(hardText);
		window.draw(difficultyBackText);
	}

	else if (currentState == NAME_SCREEN)
	{
		window.draw(nameTitle);
		window.draw(nameInstruction);

		window.draw(inputBox);

		window.draw(playerNameText);

		window.draw(startQuizButton);
		window.draw(nameBackButton);

		window.draw(startQuizText);
		window.draw(nameBackText);
	}

	else if (currentState == QUIZ)
	{
		window.draw(headerBar);

		window.draw(questionPanel);

		window.draw(playerText);

		window.draw(categoryText);

		window.draw(difficultyText);

		window.draw(questionCounterText);

		window.draw(scoreText);

		window.draw(timerText);

		window.draw(streakText);

		window.draw(questionText);

		for (int i = 0;i < 4;i++)
		{
			window.draw(optionButton[i]);

			window.draw(optionText[i]);
		}
	}

	else if (currentState == RESULT_SCREEN)
	{
		window.draw(resultTitle);

		window.draw(finalScoreText);
		window.draw(correctText);
		window.draw(wrongText);
		window.draw(accuracyText);
		window.draw(performanceText);

		window.draw(playAgainButton);
		window.draw(menuButton);

		window.draw(playAgainText);
		window.draw(menuText);
	}

	else if (currentState == HIGHSCORES)
	{
		window.draw(highscoreTitle);

		for (int i = 0; i < MAX_HIGHSCORES; i++)
		{
			if (highscoreNames[i] == "Empty")
			{
				highscoreEntries[i].setString(
					to_string(i + 1) + ". -------------");
			}
			else
			{
				string line =
					to_string(i + 1) + ". ";

				line += highscoreNames[i];

				while (line.length() < 25)
				{
					line += " ";
				}

				line += to_string(highscoreScores[i]);

				highscoreEntries[i].setString(line);
			}
			window.draw(highscoreEntries[i]);
		}

		window.draw(highscoreBackButton);
		window.draw(highscoreBackText);
	}

	else if (currentState == SETTINGS)
	{
		questionsValue.setString(to_string(noofQuestions));

		sf::FloatRect qBounds = questionsValue.getLocalBounds();

		questionsValue.setOrigin(
			qBounds.left + qBounds.width / 2.f,
			qBounds.top + qBounds.height / 2.f);

		questionsValue.setPosition(WINDOW_WIDTH / 2.f, 335.f);


		timerValue.setString(to_string(timeLeft) + " sec");

		sf::FloatRect tBounds = timerValue.getLocalBounds();

		timerValue.setOrigin(
			tBounds.left + tBounds.width / 2.f,
			tBounds.top + tBounds.height / 2.f);

		timerValue.setPosition(WINDOW_WIDTH / 2.f, 510.f);

		window.draw(settingsTitle);

		window.draw(questionsLabel);
		window.draw(timerLabel);

		window.draw(questionsMinusButton);
		window.draw(questionsPlusButton);

		window.draw(timerMinusButton);
		window.draw(timerPlusButton);

		window.draw(settingsSaveButton);
		window.draw(settingsBackButton);

		window.draw(questionsMinusText);
		window.draw(questionsPlusText);

		window.draw(timerMinusText);
		window.draw(timerPlusText);

		window.draw(settingsSaveText);
		window.draw(settingsBackText);

		window.draw(questionsValue);
		window.draw(timerValue);
	}

	window.display();
}

void Game::run()
{
	while (window.isOpen())
	{
		processEvents();

		update();

		render();
	}
}

void Game::update()
{
	if (currentState != QUIZ)
	{
		return;
	}

	updateTimer();

	if (!answerLocked)
	{
		if (remainingTime <= 0)
		{
			checkAnswer(-1);
		}
	}

	if (waitingNextQuestion)
	{
		if (answerClock.getElapsedTime().asSeconds() >= answerDelay)
		{
			waitingNextQuestion = false;

			questionsAnswered++;

			if (questionsAnswered >= noofQuestions)
			{
				updateHighScores();
				float accuracy =
					(correctAnswers * 100.f) /
					noofQuestions;

				finalScoreText.setString(
					"Final Score : " +
					to_string(score));

				correctText.setString(
					"Correct : " +
					to_string(correctAnswers));

				wrongText.setString(
					"Wrong : " +
					to_string(wrongAnswers));

				accuracyText.setString(
					"Accuracy : " +
					to_string((int)accuracy) + "%");

				if (accuracy >= 90)
				{
					performanceText.setString(
						"Outstanding!");
					performanceText.setFillColor(
						sf::Color::Green);
				}
				else if (accuracy >= 75)
				{
					performanceText.setString(
						"Excellent!");
					performanceText.setFillColor(
						sf::Color(50, 220, 50));
				}
				else if (accuracy >= 60)
				{
					performanceText.setString(
						"Good Job!");
					performanceText.setFillColor(
						sf::Color::Yellow);
				}
				else if (accuracy >= 40)
				{
					performanceText.setString(
						"Keep Practicing!");
					performanceText.setFillColor(
						sf::Color(255, 165, 0));
				}
				else
				{
					performanceText.setString(
						"Better Luck Next Time!");
					performanceText.setFillColor(
						sf::Color::Red);
				}

				currentState = RESULT_SCREEN;

				return;
			}

			currentQuestion = getRandomQuestion();

			loadQuestion(currentQuestion);
		}
	}
}

void Game::loadAssets()
{
	font.loadFromFile("assets/fonts/arial.ttf");

	backgroundTexture.loadFromFile("assets/images/background.jpg");
	background.setTexture(backgroundTexture);

	logo.setPosition(650.f, 80.f);
}

void Game::saveSettings()
{
	ofstream out("data/settings.txt");

	if (out)
	{
		out << noofQuestions << " "
			<< timeLeft;
	}

	out.close();
}

void Game::loadSettings()
{
	ifstream in("data/settings.txt");

	if (in)
	{
		in >> noofQuestions
			>> timeLeft;
	}

	in.close();
}

void Game::setupMainMenu()
{
	float buttonWidth = 640.f;
	float buttonHeight = 85.f;

	float buttonX = (WINDOW_WIDTH - buttonWidth) / 2.f;

	float firstButtonY = 330.f;

	float spacing = 115.f;

	title.setFont(font);
	title.setString("QUIZ MASTER");
	title.setCharacterSize(72);
	title.setStyle(sf::Text::Bold);
	title.setFillColor(sf::Color(248, 248, 248));

	sf::FloatRect bounds = title.getLocalBounds();

	title.setOrigin(
		bounds.left + bounds.width / 2.f,
		bounds.top + bounds.height / 2.f
	);

	title.setPosition(WINDOW_WIDTH / 2.f, 150.f);

	developerText.setFont(font);
	developerText.setString("by Muhammad Huzaifa");
	developerText.setCharacterSize(26);
	developerText.setFillColor(sf::Color(180, 180, 180));

	sf::FloatRect devBounds = developerText.getLocalBounds();

	developerText.setOrigin(
		devBounds.left + devBounds.width / 2.f,
		devBounds.top + devBounds.height / 2.f);

	developerText.setPosition(
		WINDOW_WIDTH / 2.f,
		210.f);
	startButton.setSize(sf::Vector2f(buttonWidth, buttonHeight));
	highscoreButton.setSize(sf::Vector2f(buttonWidth, buttonHeight));
	settingsButton.setSize(sf::Vector2f(buttonWidth, buttonHeight));
	exitButton.setSize(sf::Vector2f(buttonWidth, buttonHeight));

	startButton.setPosition(buttonX, firstButtonY);
	highscoreButton.setPosition(buttonX, firstButtonY + spacing);
	settingsButton.setPosition(buttonX, firstButtonY + spacing * 2);
	exitButton.setPosition(buttonX, firstButtonY + spacing * 3);





	startButton.setFillColor(sf::Color(52, 73, 94));
	highscoreButton.setFillColor(sf::Color(52, 73, 94));
	settingsButton.setFillColor(sf::Color(52, 73, 94));
	exitButton.setFillColor(sf::Color(128, 45, 45));





	startButton.setOutlineThickness(2.f);
	highscoreButton.setOutlineThickness(2.f);
	settingsButton.setOutlineThickness(2.f);
	exitButton.setOutlineThickness(2.f);

	startButton.setOutlineColor(sf::Color(95, 111, 123));
	highscoreButton.setOutlineColor(sf::Color(95, 111, 123));
	settingsButton.setOutlineColor(sf::Color(95, 111, 123));
	exitButton.setOutlineColor(sf::Color(165, 110, 110));





	startText.setFont(font);
	startText.setString("START QUIZ");
	startText.setCharacterSize(34);
	startText.setStyle(sf::Text::Bold);
	startText.setFillColor(sf::Color::White);

	highscoreText.setFont(font);
	highscoreText.setString("HIGH SCORES");
	highscoreText.setCharacterSize(34);
	highscoreText.setStyle(sf::Text::Bold);
	highscoreText.setFillColor(sf::Color::White);

	settingsText.setFont(font);
	settingsText.setString("SETTINGS");
	settingsText.setCharacterSize(34);
	settingsText.setStyle(sf::Text::Bold);
	settingsText.setFillColor(sf::Color::White);

	exitText.setFont(font);
	exitText.setString("EXIT");
	exitText.setCharacterSize(34);
	exitText.setStyle(sf::Text::Bold);
	exitText.setFillColor(sf::Color::White);





	sf::Text* texts[] =
	{
		&startText,
		&highscoreText,
		&settingsText,
		&exitText
	};

	sf::RectangleShape* buttons[] =
	{
		&startButton,
		&highscoreButton,
		&settingsButton,
		&exitButton
	};

	for (int i = 0; i < 4; i++)
	{
		sf::FloatRect textBounds = texts[i]->getLocalBounds();

		texts[i]->setOrigin(
			textBounds.left + textBounds.width / 2.f,
			textBounds.top + textBounds.height / 2.f
		);

		texts[i]->setPosition(
			buttons[i]->getPosition().x + buttonWidth / 2.f,
			buttons[i]->getPosition().y + buttonHeight / 2.f
		);
	}
}

void Game::setupCategoryMenu()
{
	float buttonWidth = 640.f;
	float buttonHeight = 85.f;

	float buttonX = (WINDOW_WIDTH - buttonWidth) / 2.f;

	float firstButtonY = 240.f;

	float spacing = 105.f;

	categoryTitle.setFont(font);
	categoryTitle.setString("SELECT CATEGORY");
	categoryTitle.setCharacterSize(72);
	categoryTitle.setStyle(sf::Text::Bold);
	categoryTitle.setFillColor(sf::Color(248, 248, 248));

	sf::FloatRect titleBounds = categoryTitle.getLocalBounds();

	categoryTitle.setOrigin(
		titleBounds.left + titleBounds.width / 2.f,
		titleBounds.top + titleBounds.height / 2.f
	);

	categoryTitle.setPosition(WINDOW_WIDTH / 2.f, 150.f);

	sf::RectangleShape* buttons[] =
	{
		&scienceButton,
		&computerButton,
		&sportsButton,
		&historyButton,
		&iqButton,
		&backButton
	};

	sf::Text* texts[] =
	{
		&scienceText,
		&computerText,
		&sportsText,
		&historyText,
		&iqText,
		&backText
	};

	string names[] =
	{
		"SCIENCE",
		"COMPUTER",
		"SPORTS",
		"HISTORY",
		"IQ TEST",
		"BACK"
	};

	float y = firstButtonY;

	for (int i = 0; i < 6; i++)
	{
		buttons[i]->setSize(sf::Vector2f(buttonWidth, buttonHeight));
		buttons[i]->setPosition(buttonX, y);

		if (i == 5)
		{
			buttons[i]->setFillColor(sf::Color(128, 45, 45));
			buttons[i]->setOutlineColor(sf::Color(165, 110, 110));
		}
		else
		{
			buttons[i]->setFillColor(sf::Color(52, 73, 94));
			buttons[i]->setOutlineColor(sf::Color(95, 111, 123));
		}

		buttons[i]->setOutlineThickness(2.f);

		texts[i]->setFont(font);
		texts[i]->setCharacterSize(34);
		texts[i]->setStyle(sf::Text::Bold);
		texts[i]->setFillColor(sf::Color::White);
		texts[i]->setString(names[i]);

		sf::FloatRect textBounds = texts[i]->getLocalBounds();

		texts[i]->setOrigin(
			textBounds.left + textBounds.width / 2.f,
			textBounds.top + textBounds.height / 2.f
		);

		texts[i]->setPosition(
			buttonX + buttonWidth / 2.f,
			y + buttonHeight / 2.f
		);

		y += spacing;
	}
}

void Game::setupDifficultyMenu()
{
	float buttonWidth = 640.f;
	float buttonHeight = 85.f;

	float buttonX = (WINDOW_WIDTH - buttonWidth) / 2.f;

	float firstButtonY = 300.f;

	float spacing = 115.f;

	difficultyTitle.setFont(font);
	difficultyTitle.setString("SELECT DIFFICULTY");
	difficultyTitle.setCharacterSize(72);
	difficultyTitle.setStyle(sf::Text::Bold);
	difficultyTitle.setFillColor(sf::Color(248, 248, 248));

	sf::FloatRect titleBounds = difficultyTitle.getLocalBounds();

	difficultyTitle.setOrigin(
		titleBounds.left + titleBounds.width / 2.f,
		titleBounds.top + titleBounds.height / 2.f
	);

	difficultyTitle.setPosition(WINDOW_WIDTH / 2.f, 150.f);

	sf::RectangleShape* buttons[] =
	{
		&easyButton,
		&mediumButton,
		&hardButton,
		&difficultyBackButton
	};

	sf::Text* texts[] =
	{
		&easyText,
		&mediumText,
		&hardText,
		&difficultyBackText
	};

	string names[] =
	{
		"EASY",
		"MEDIUM",
		"HARD",
		"BACK"
	};

	sf::Color buttonColors[] =
	{
		sf::Color(46,125,50),
		sf::Color(181,137,0),
		sf::Color(156,39,39),
		sf::Color(52,73,94)
	};

	sf::Color outlineColors[] =
	{
		sf::Color(98,170,105),
		sf::Color(220,185,70),
		sf::Color(205,100,100),
		sf::Color(95,111,123)
	};

	float y = firstButtonY;

	for (int i = 0; i < 4; i++)
	{
		buttons[i]->setSize(sf::Vector2f(buttonWidth, buttonHeight));
		buttons[i]->setPosition(buttonX, y);

		buttons[i]->setFillColor(buttonColors[i]);
		buttons[i]->setOutlineThickness(2.f);
		buttons[i]->setOutlineColor(outlineColors[i]);

		texts[i]->setFont(font);
		texts[i]->setCharacterSize(34);
		texts[i]->setStyle(sf::Text::Bold);
		texts[i]->setFillColor(sf::Color::White);
		texts[i]->setString(names[i]);

		sf::FloatRect textBounds = texts[i]->getLocalBounds();

		texts[i]->setOrigin(
			textBounds.left + textBounds.width / 2.f,
			textBounds.top + textBounds.height / 2.f
		);

		texts[i]->setPosition(
			buttonX + buttonWidth / 2.f,
			y + buttonHeight / 2.f
		);

		y += spacing;
	}
}

void Game::setupNameScreen()
{
	float inputWidth = 650.f;
	float inputHeight = 80.f;

	float buttonWidth = 300.f;
	float buttonHeight = 85.f;

	float gap = 40.f;

	nameTitle.setFont(font);
	nameTitle.setString("ENTER YOUR NAME");
	nameTitle.setCharacterSize(72);
	nameTitle.setStyle(sf::Text::Bold);
	nameTitle.setFillColor(sf::Color(248, 248, 248));

	sf::FloatRect titleBounds = nameTitle.getLocalBounds();

	nameTitle.setOrigin(
		titleBounds.left + titleBounds.width / 2.f,
		titleBounds.top + titleBounds.height / 2.f
	);

	nameTitle.setPosition(WINDOW_WIDTH / 2.f, 150.f);

	nameInstruction.setFont(font);
	nameInstruction.setString("Please enter your name:");
	nameInstruction.setCharacterSize(28);
	nameInstruction.setFillColor(sf::Color(210, 210, 210));

	sf::FloatRect instructionBounds = nameInstruction.getLocalBounds();

	nameInstruction.setOrigin(
		instructionBounds.left + instructionBounds.width / 2.f,
		instructionBounds.top + instructionBounds.height / 2.f
	);

	nameInstruction.setPosition(WINDOW_WIDTH / 2.f, 245.f);

	inputBox.setSize(sf::Vector2f(inputWidth, inputHeight));
	inputBox.setPosition((WINDOW_WIDTH - inputWidth) / 2.f, 320.f);
	inputBox.setFillColor(sf::Color(240, 240, 240));
	inputBox.setOutlineThickness(2.f);
	inputBox.setOutlineColor(sf::Color(95, 111, 123));

	playerNameText.setFont(font);
	playerNameText.setCharacterSize(34);
	playerNameText.setStyle(sf::Text::Bold);
	playerNameText.setFillColor(sf::Color(40, 40, 40));
	playerNameText.setPosition(
		inputBox.getPosition().x + 20.f,
		inputBox.getPosition().y + 20.f
	);

	startQuizButton.setSize(sf::Vector2f(buttonWidth, buttonHeight));
	startQuizButton.setPosition(
		WINDOW_WIDTH / 2.f - buttonWidth - gap / 2.f,
		470.f
	);
	startQuizButton.setFillColor(sf::Color(46, 125, 50));
	startQuizButton.setOutlineThickness(2.f);
	startQuizButton.setOutlineColor(sf::Color(98, 170, 105));

	nameBackButton.setSize(sf::Vector2f(buttonWidth, buttonHeight));
	nameBackButton.setPosition(
		WINDOW_WIDTH / 2.f + gap / 2.f,
		470.f
	);
	nameBackButton.setFillColor(sf::Color(128, 45, 45));
	nameBackButton.setOutlineThickness(2.f);
	nameBackButton.setOutlineColor(sf::Color(165, 110, 110));

	startQuizText.setFont(font);
	startQuizText.setString("START QUIZ");
	startQuizText.setCharacterSize(34);
	startQuizText.setStyle(sf::Text::Bold);
	startQuizText.setFillColor(sf::Color::White);

	nameBackText.setFont(font);
	nameBackText.setString("BACK");
	nameBackText.setCharacterSize(34);
	nameBackText.setStyle(sf::Text::Bold);
	nameBackText.setFillColor(sf::Color::White);

	sf::Text* texts[] =
	{
		&startQuizText,
		&nameBackText
	};

	sf::RectangleShape* buttons[] =
	{
		&startQuizButton,
		&nameBackButton
	};

	for (int i = 0; i < 2; i++)
	{
		sf::FloatRect textBounds = texts[i]->getLocalBounds();

		texts[i]->setOrigin(
			textBounds.left + textBounds.width / 2.f,
			textBounds.top + textBounds.height / 2.f
		);

		texts[i]->setPosition(
			buttons[i]->getPosition().x + buttonWidth / 2.f,
			buttons[i]->getPosition().y + buttonHeight / 2.f
		);
	}
}

void Game::loadingQuestions(string category)
{
	ifstream input(category);

	if (!input.is_open())
	{
		cout << "Cannot open " << category << endl;
		return;
	}

	for (int i = 0;i < length;i++)
	{
		used[i] = false;

		getline(input, questions[i]);

		for (int j = 0;j < availableOption;j++)
		{
			getline(input, option[i][j]);
		}

		input >> answers[i];
		input >> difficulties[i];

		input.ignore();
	}

	input.close();
}

void Game::setupQuizScreen()
{
	headerBar.setSize(sf::Vector2f(WINDOW_WIDTH, 140.f));
	headerBar.setPosition(0.f, 0.f);
	headerBar.setFillColor(sf::Color(34, 45, 58));

	questionPanel.setSize(sf::Vector2f(1720.f, 180.f));
	questionPanel.setPosition(100.f, 165.f);
	questionPanel.setFillColor(sf::Color(44, 62, 80));
	questionPanel.setOutlineThickness(2.f);
	questionPanel.setOutlineColor(sf::Color(95, 111, 123));

	playerText.setFont(font);
	playerText.setCharacterSize(24);
	playerText.setStyle(sf::Text::Bold);
	playerText.setFillColor(sf::Color::White);
	playerText.setPosition(35.f, 18.f);

	categoryText.setFont(font);
	categoryText.setCharacterSize(24);
	categoryText.setStyle(sf::Text::Bold);
	categoryText.setFillColor(sf::Color::White);
	categoryText.setPosition(35.f, 60.f);

	difficultyText.setFont(font);
	difficultyText.setCharacterSize(24);
	difficultyText.setStyle(sf::Text::Bold);
	difficultyText.setFillColor(sf::Color(181, 137, 0));
	difficultyText.setPosition(430.f, 18.f);

	questionCounterText.setFont(font);
	questionCounterText.setCharacterSize(24);
	questionCounterText.setStyle(sf::Text::Bold);
	questionCounterText.setFillColor(sf::Color::White);
	questionCounterText.setPosition(430.f, 60.f);

	scoreText.setFont(font);
	scoreText.setCharacterSize(28);
	scoreText.setStyle(sf::Text::Bold);
	scoreText.setFillColor(sf::Color(46, 204, 113));
	scoreText.setPosition(1390.f, 18.f);

	timerText.setFont(font);
	timerText.setCharacterSize(28);
	timerText.setStyle(sf::Text::Bold);
	timerText.setPosition(1390.f, 60.f);

	streakText.setFont(font);
	streakText.setCharacterSize(24);
	streakText.setStyle(sf::Text::Bold);
	streakText.setFillColor(sf::Color(255, 193, 7));
	streakText.setPosition(1660.f, 18.f);

	questionText.setFont(font);
	questionText.setCharacterSize(36);
	questionText.setStyle(sf::Text::Bold);
	questionText.setFillColor(sf::Color(245, 245, 245));
	questionText.setPosition(140.f, 220.f);

	float y = 395.f;

	for (int i = 0; i < 4; i++)
	{
		optionButton[i].setSize(sf::Vector2f(1500.f, 82.f));
		optionButton[i].setPosition(210.f, y);

		optionButton[i].setFillColor(sf::Color(52, 73, 94));
		optionButton[i].setOutlineThickness(2.f);
		optionButton[i].setOutlineColor(sf::Color(95, 111, 123));

		optionText[i].setFont(font);
		optionText[i].setCharacterSize(30);
		optionText[i].setStyle(sf::Text::Bold);
		optionText[i].setFillColor(sf::Color::White);
		optionText[i].setPosition(250.f, y + 22.f);

		y += 110.f;
	}

	updateScoreText();
}

void Game::updateScoreText()
{
	scoreText.setString("Score : " + to_string(score));


	streakText.setString("Streak : " + to_string(streak));
	streakText.setFillColor(sf::Color(255, 193, 7));

	scoreText.setFillColor(sf::Color(46, 204, 113));
}

void Game::loadQuestion(int index)
{
	questionClock.restart();

	remainingTime = timeLeft;

	answerLocked = false;
	waitingNextQuestion = false;
	selectedAnswer = -1;

	for (int i = 0; i < 4; i++)
	{
		optionButton[i].setFillColor(sf::Color(52, 73, 94));
		optionButton[i].setOutlineColor(sf::Color(95, 111, 123));
		optionButton[i].setOutlineThickness(2.f);
	}

	questionText.setString(questions[index]);

	if (questionText.getLocalBounds().width > 1500.f)
	{
		questionText.setCharacterSize(30);
	}
	else
	{
		questionText.setCharacterSize(36);
	}

	optionText[0].setString("A.  " + option[index][0]);
	optionText[1].setString("B.  " + option[index][1]);
	optionText[2].setString("C.  " + option[index][2]);
	optionText[3].setString("D.  " + option[index][3]);

	playerText.setString("Player : " + playerName);

	switch (categoryChoice)
	{
	case 1:
		categoryText.setString("Category : Science");
		break;

	case 2:
		categoryText.setString("Category : Computer");
		break;

	case 3:
		categoryText.setString("Category : Sports");
		break;

	case 4:
		categoryText.setString("Category : History");
		break;

	case 5:
		categoryText.setString("Category : IQ Test");
		break;
	}

	switch (difficultyChoice)
	{
	case 1:
		difficultyText.setString("Difficulty : Easy");
		break;

	case 2:
		difficultyText.setString("Difficulty : Medium");
		break;

	case 3:
		difficultyText.setString("Difficulty : Hard");
		break;
	}

	questionCounterText.setString(
		"Question : " +
		to_string(questionsAnswered + 1) +
		" / " +
		to_string(noofQuestions));

	updateScoreText();
	updateTimer();
}

void Game::checkAnswer(int answer)
{
	if (answerLocked)
	{
		return;
	}

	answerLocked = true;

	selectedAnswer = answer;

	sf::Color correctColor(46, 125, 50);
	sf::Color correctOutline(98, 170, 105);

	sf::Color wrongColor(156, 39, 39);
	sf::Color wrongOutline(205, 100, 100);

	if (answer == -1)
	{
		streak = 0;
		wrongAnswers++;

		optionButton[answers[currentQuestion] - 1]
			.setFillColor(correctColor);

		optionButton[answers[currentQuestion] - 1]
			.setOutlineColor(correctOutline);
	}
	else if (answer == answers[currentQuestion])
	{
		score+=10;

		correctAnswers++;

		streak++;

		optionButton[answer - 1]
			.setFillColor(correctColor);

		optionButton[answer - 1]
			.setOutlineColor(correctOutline);

		if (streak == 3)
		{
			score += 3;
		}
		else if (streak == 5)
		{
			score += 5;
		}
		else if (streak == 10)
		{
			score += 10;
		}
	}
	else
	{
		streak = 0;

		wrongAnswers++;

		optionButton[answer - 1]
			.setFillColor(wrongColor);

		optionButton[answer - 1]
			.setOutlineColor(wrongOutline);

		optionButton[answers[currentQuestion] - 1]
			.setFillColor(correctColor);

		optionButton[answers[currentQuestion] - 1]
			.setOutlineColor(correctOutline);

		if (difficultyChoice == 1)
		{
			score -= 2;
		}
		else if (difficultyChoice == 2)
		{
			score -= 3;
		}
		else
		{
			score -= 5;
		}
	}

	updateScoreText();

	waitingNextQuestion = true;

	answerClock.restart();
}

int Game::getRandomQuestion()
{
	while (true)
	{
		int random = rand() % length;

		if (difficulties[random] == difficultyChoice &&
			used[random] == false)
		{
			used[random] = true;
			return random;
		}
	}
}

void Game::updateTimer()
{
	int elapsed =
		(int)questionClock
		.getElapsedTime()
		.asSeconds();

	remainingTime = timeLeft - elapsed;

	if (remainingTime < 0)
	{
		remainingTime = 0;
	}

	timerText.setString(
		"Time : " +
		to_string(remainingTime));

	if (remainingTime > 6)
	{
		timerText.setFillColor(
			sf::Color(46, 204, 113));
	}
	else if (remainingTime > 3)
	{
		timerText.setFillColor(
			sf::Color(241, 196, 15));
	}
	else
	{
		if (((int)(questionClock.getElapsedTime().asMilliseconds() / 300)) % 2 == 0)
		{
			timerText.setFillColor(
				sf::Color(192, 57, 43));
		}
		else
		{
			timerText.setFillColor(
				sf::Color::White);
		}
	}
}

void Game::setupResultScreen()
{
	float centerX = WINDOW_WIDTH / 2.f;

	resultTitle.setFont(font);
	resultTitle.setString("QUIZ COMPLETE");
	resultTitle.setCharacterSize(72);
	resultTitle.setStyle(sf::Text::Bold);
	resultTitle.setFillColor(sf::Color(248, 248, 248));

	sf::FloatRect bounds = resultTitle.getLocalBounds();

	resultTitle.setOrigin(
		bounds.left + bounds.width / 2.f,
		bounds.top + bounds.height / 2.f);

	resultTitle.setPosition(centerX, 130.f);

	finalScoreText.setFont(font);
	finalScoreText.setCharacterSize(48);
	finalScoreText.setStyle(sf::Text::Bold);
	finalScoreText.setFillColor(sf::Color(46, 204, 113));
	finalScoreText.setPosition(720.f, 240.f);

	correctText.setFont(font);
	correctText.setCharacterSize(34);
	correctText.setStyle(sf::Text::Bold);
	correctText.setFillColor(sf::Color(46, 204, 113));
	correctText.setPosition(720.f, 330.f);

	wrongText.setFont(font);
	wrongText.setCharacterSize(34);
	wrongText.setStyle(sf::Text::Bold);
	wrongText.setFillColor(sf::Color(192, 57, 43));
	wrongText.setPosition(720.f, 390.f);

	accuracyText.setFont(font);
	accuracyText.setCharacterSize(34);
	accuracyText.setStyle(sf::Text::Bold);
	accuracyText.setFillColor(sf::Color(241, 196, 15));
	accuracyText.setPosition(720.f, 450.f);

	performanceText.setFont(font);
	performanceText.setCharacterSize(44);
	performanceText.setStyle(sf::Text::Bold);
	performanceText.setPosition(720.f, 545.f);

	playAgainButton.setSize(sf::Vector2f(300.f, 85.f));
	playAgainButton.setPosition(650.f, 720.f);
	playAgainButton.setFillColor(sf::Color(46, 125, 50));
	playAgainButton.setOutlineThickness(2.f);
	playAgainButton.setOutlineColor(sf::Color(98, 170, 105));

	menuButton.setSize(sf::Vector2f(300.f, 85.f));
	menuButton.setPosition(970.f, 720.f);
	menuButton.setFillColor(sf::Color(128, 45, 45));
	menuButton.setOutlineThickness(2.f);
	menuButton.setOutlineColor(sf::Color(165, 110, 110));

	playAgainText.setFont(font);
	playAgainText.setString("PLAY AGAIN");
	playAgainText.setCharacterSize(34);
	playAgainText.setStyle(sf::Text::Bold);
	playAgainText.setFillColor(sf::Color::White);

	menuText.setFont(font);
	menuText.setString("MAIN MENU");
	menuText.setCharacterSize(34);
	menuText.setStyle(sf::Text::Bold);
	menuText.setFillColor(sf::Color::White);

	sf::FloatRect playBounds = playAgainText.getLocalBounds();

	playAgainText.setOrigin(
		playBounds.left + playBounds.width / 2.f,
		playBounds.top + playBounds.height / 2.f);

	playAgainText.setPosition(
		playAgainButton.getPosition().x + 150.f,
		playAgainButton.getPosition().y + 42.5f);

	sf::FloatRect menuBounds = menuText.getLocalBounds();

	menuText.setOrigin(
		menuBounds.left + menuBounds.width / 2.f,
		menuBounds.top + menuBounds.height / 2.f);

	menuText.setPosition(
		menuButton.getPosition().x + 150.f,
		menuButton.getPosition().y + 42.5f);
}

void Game::loadHighScores()
{
	ifstream input("data/highscores.txt");

	if (!input)
	{
		return;
	}

	for (int i = 0;i < MAX_HIGHSCORES;i++)
	{
		input >> highscoreNames[i]
			>> highscoreScores[i];
	}

	input.close();
}

void Game::updateHighScores()
{
	int insertIndex = -1;

	for (int i = 0; i < MAX_HIGHSCORES; i++)
	{
		if (score > highscoreScores[i])
		{
			insertIndex = i;
			break;
		}
	}

	if (insertIndex == -1)
	{
		return;
	}

	for (int i = MAX_HIGHSCORES - 1; i > insertIndex; i--)
	{
		highscoreScores[i] = highscoreScores[i - 1];
		highscoreNames[i] = highscoreNames[i - 1];
	}

	highscoreScores[insertIndex] = score;
	highscoreNames[insertIndex] = playerName;

	saveHighScores();
}

void Game::saveHighScores()
{
	ofstream output("data/highscores.txt");

	for (int i = 0;i < MAX_HIGHSCORES;i++)
	{
		output
			<< highscoreNames[i]
			<< " "
			<< highscoreScores[i]
			<< endl;
	}

	output.close();
}

void Game::setupHighScoreScreen()
{
	float centerX = WINDOW_WIDTH / 2.f;

	highscoreTitle.setFont(font);
	highscoreTitle.setString("HIGH SCORES");
	highscoreTitle.setCharacterSize(72);
	highscoreTitle.setStyle(sf::Text::Bold);
	highscoreTitle.setFillColor(sf::Color(248, 248, 248));

	sf::FloatRect titleBounds = highscoreTitle.getLocalBounds();

	highscoreTitle.setOrigin(
		titleBounds.left + titleBounds.width / 2.f,
		titleBounds.top + titleBounds.height / 2.f);

	highscoreTitle.setPosition(centerX, 120.f);

	float startY = 220.f;

	for (int i = 0; i < MAX_HIGHSCORES; i++)
	{
		highscoreEntries[i].setFont(font);
		highscoreEntries[i].setCharacterSize(32);
		highscoreEntries[i].setStyle(sf::Text::Bold);
		highscoreEntries[i].setFillColor(sf::Color::White);

		highscoreEntries[i].setPosition(560.f, startY);

		startY += 60.f;
	}

	highscoreBackButton.setSize(sf::Vector2f(320.f, 85.f));
	highscoreBackButton.setPosition(800.f, 860.f);

	highscoreBackButton.setFillColor(sf::Color(128, 45, 45));
	highscoreBackButton.setOutlineThickness(2.f);
	highscoreBackButton.setOutlineColor(sf::Color(165, 110, 110));

	highscoreBackText.setFont(font);
	highscoreBackText.setString("BACK");
	highscoreBackText.setCharacterSize(34);
	highscoreBackText.setStyle(sf::Text::Bold);
	highscoreBackText.setFillColor(sf::Color::White);

	sf::FloatRect textBounds =
		highscoreBackText.getLocalBounds();

	highscoreBackText.setOrigin(
		textBounds.left + textBounds.width / 2.f,
		textBounds.top + textBounds.height / 2.f);

	highscoreBackText.setPosition(
		highscoreBackButton.getPosition().x +
		highscoreBackButton.getSize().x / 2.f,

		highscoreBackButton.getPosition().y +
		highscoreBackButton.getSize().y / 2.f);
}

void Game::setupSettingsScreen()
{
	float centerX = WINDOW_WIDTH / 2.f;

	settingsTitle.setFont(font);
	settingsTitle.setString("SETTINGS");
	settingsTitle.setCharacterSize(72);
	settingsTitle.setStyle(sf::Text::Bold);
	settingsTitle.setFillColor(sf::Color(248, 248, 248));

	sf::FloatRect titleBounds = settingsTitle.getLocalBounds();

	settingsTitle.setOrigin(
		titleBounds.left + titleBounds.width / 2.f,
		titleBounds.top + titleBounds.height / 2.f);

	settingsTitle.setPosition(centerX, 100.f);

	settingsPanel.setSize(sf::Vector2f(900.f, 470.f));
	settingsPanel.setPosition(510.f, 170.f);
	settingsPanel.setFillColor(sf::Color(44, 62, 80));
	settingsPanel.setOutlineThickness(2.f);
	settingsPanel.setOutlineColor(sf::Color(95, 111, 123));

	questionsLabel.setFont(font);
	questionsLabel.setCharacterSize(34);
	questionsLabel.setStyle(sf::Text::Bold);
	questionsLabel.setFillColor(sf::Color::White);
	questionsLabel.setString("NUMBER OF QUESTIONS");

	sf::FloatRect qLabelBounds = questionsLabel.getLocalBounds();

	questionsLabel.setOrigin(
		qLabelBounds.left + qLabelBounds.width / 2.f,
		qLabelBounds.top + qLabelBounds.height / 2.f);

	questionsLabel.setPosition(centerX, 255.f);

	timerLabel.setFont(font);
	timerLabel.setCharacterSize(34);
	timerLabel.setStyle(sf::Text::Bold);
	timerLabel.setFillColor(sf::Color::White);
	timerLabel.setString("TIME PER QUESTION");

	sf::FloatRect tLabelBounds = timerLabel.getLocalBounds();

	timerLabel.setOrigin(
		tLabelBounds.left + tLabelBounds.width / 2.f,
		tLabelBounds.top + tLabelBounds.height / 2.f);

	timerLabel.setPosition(centerX, 430.f);

	questionsMinusButton.setSize(sf::Vector2f(70.f, 70.f));
	questionsMinusButton.setPosition(760.f, 300.f);

	questionsPlusButton.setSize(sf::Vector2f(70.f, 70.f));
	questionsPlusButton.setPosition(1090.f, 300.f);

	timerMinusButton.setSize(sf::Vector2f(70.f, 70.f));
	timerMinusButton.setPosition(760.f, 475.f);

	timerPlusButton.setSize(sf::Vector2f(70.f, 70.f));
	timerPlusButton.setPosition(1090.f, 475.f);

	sf::RectangleShape* buttons[] =
	{
		&questionsMinusButton,
		&questionsPlusButton,
		&timerMinusButton,
		&timerPlusButton
	};

	for (int i = 0; i < 4; i++)
	{
		buttons[i]->setFillColor(sf::Color(52, 73, 94));
		buttons[i]->setOutlineThickness(2.f);
		buttons[i]->setOutlineColor(sf::Color(95, 111, 123));
	}

	questionsMinusText.setFont(font);
	questionsMinusText.setString("-");
	questionsMinusText.setCharacterSize(42);
	questionsMinusText.setStyle(sf::Text::Bold);
	questionsMinusText.setFillColor(sf::Color::White);
	questionsMinusText.setPosition(786.f, 305.f);

	questionsPlusText.setFont(font);
	questionsPlusText.setString("+");
	questionsPlusText.setCharacterSize(42);
	questionsPlusText.setStyle(sf::Text::Bold);
	questionsPlusText.setFillColor(sf::Color::White);
	questionsPlusText.setPosition(1112.f, 305.f);

	timerMinusText.setFont(font);
	timerMinusText.setString("-");
	timerMinusText.setCharacterSize(42);
	timerMinusText.setStyle(sf::Text::Bold);
	timerMinusText.setFillColor(sf::Color::White);
	timerMinusText.setPosition(786.f, 480.f);

	timerPlusText.setFont(font);
	timerPlusText.setString("+");
	timerPlusText.setCharacterSize(42);
	timerPlusText.setStyle(sf::Text::Bold);
	timerPlusText.setFillColor(sf::Color::White);
	timerPlusText.setPosition(1112.f, 480.f);

	questionsValue.setFont(font);
	questionsValue.setCharacterSize(40);
	questionsValue.setStyle(sf::Text::Bold);
	questionsValue.setFillColor(sf::Color(241, 196, 15));
	questionsValue.setString(to_string(noofQuestions));

	sf::FloatRect qValueBounds = questionsValue.getLocalBounds();

	questionsValue.setOrigin(
		qValueBounds.left + qValueBounds.width / 2.f,
		qValueBounds.top + qValueBounds.height / 2.f);

	questionsValue.setPosition(centerX, 335.f);

	timerValue.setFont(font);
	timerValue.setCharacterSize(40);
	timerValue.setStyle(sf::Text::Bold);
	timerValue.setFillColor(sf::Color(241, 196, 15));
	timerValue.setString(to_string(timeLeft) + " sec");

	sf::FloatRect tValueBounds = timerValue.getLocalBounds();

	timerValue.setOrigin(
		tValueBounds.left + tValueBounds.width / 2.f,
		tValueBounds.top + tValueBounds.height / 2.f);

	timerValue.setPosition(centerX, 510.f);

	settingsSaveButton.setSize(sf::Vector2f(300.f, 85.f));
	settingsSaveButton.setPosition(650.f, 720.f);
	settingsSaveButton.setFillColor(sf::Color(46, 125, 50));
	settingsSaveButton.setOutlineThickness(2.f);
	settingsSaveButton.setOutlineColor(sf::Color(98, 170, 105));

	settingsBackButton.setSize(sf::Vector2f(300.f, 85.f));
	settingsBackButton.setPosition(970.f, 720.f);
	settingsBackButton.setFillColor(sf::Color(128, 45, 45));
	settingsBackButton.setOutlineThickness(2.f);
	settingsBackButton.setOutlineColor(sf::Color(165, 110, 110));

	settingsSaveText.setFont(font);
	settingsSaveText.setString("SAVE");
	settingsSaveText.setCharacterSize(34);
	settingsSaveText.setStyle(sf::Text::Bold);
	settingsSaveText.setFillColor(sf::Color::White);

	sf::FloatRect saveBounds = settingsSaveText.getLocalBounds();

	settingsSaveText.setOrigin(
		saveBounds.left + saveBounds.width / 2.f,
		saveBounds.top + saveBounds.height / 2.f);

	settingsSaveText.setPosition(
		settingsSaveButton.getPosition().x + 150.f,
		settingsSaveButton.getPosition().y + 42.5f);

	settingsBackText.setFont(font);
	settingsBackText.setString("BACK");
	settingsBackText.setCharacterSize(34);
	settingsBackText.setStyle(sf::Text::Bold);
	settingsBackText.setFillColor(sf::Color::White);

	sf::FloatRect backBounds = settingsBackText.getLocalBounds();

	settingsBackText.setOrigin(
		backBounds.left + backBounds.width / 2.f,
		backBounds.top + backBounds.height / 2.f);

	settingsBackText.setPosition(
		settingsBackButton.getPosition().x + 150.f,
		settingsBackButton.getPosition().y + 42.5f);
}