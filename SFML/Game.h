#pragma once

//Header Files
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include <string>

using namespace std;

//Constants
const float WINDOW_WIDTH = 1920.f;
const float WINDOW_HEIGHT = 1080.f;
const float HEADER_HEIGHT = 150.f;
const float QUESTION_Y = 220.f;
const float BUTTON_WIDTH = 1500.f;
const float BUTTON_HEIGHT = 82.f;
const float BUTTON_START_Y = 470.f;
const float BUTTON_SPACING = 110.f;

class Game
{
private:

    //Game States
    enum GameState
    {
        MAIN_MENU,
        CATEGORY_MENU,
        DIFFICULTY_MENU,
        NAME_SCREEN,
        QUIZ,
        RESULT_SCREEN,
        SETTINGS,
        HIGHSCORES
    };
    GameState currentState;

    //Static const Variables
    static const int length = 60;
    static const int availableOption = 4;
    static const int MAX_HIGHSCORES = 10;

    //Int Variables
    int categoryChoice;
    int difficultyChoice;
    int timeLeft;
    int noofQuestions;
    int answers[length];
    int difficulties[length];
    int correctAnswers;
    int wrongAnswers;
    int remainingTime;
    int currentQuestion;
    int score;
    int streak;
    int questionsAnswered;
    int highscoreScores[MAX_HIGHSCORES];
    int selectedAnswer;

    //String Variables
    string playerNameInput;
    string questions[length];
    string option[length][availableOption];
    string playerName;
    string highscoreNames[MAX_HIGHSCORES];

    //Other Variables
    bool used[length];
    bool answerLocked;
    bool waitingNextQuestion;
    const float answerDelay = 1.5f;

    //Text Variables
    sf::Text title;
    sf::Text categoryTitle;
    sf::Text easyText;
    sf::Text mediumText;
    sf::Text hardText;
    sf::Text difficultyBackText;
    sf::Text nameTitle;
    sf::Text nameInstruction;
    sf::Text playerNameText;
    sf::Text scoreText;
    sf::Text scienceText;
    sf::Text computerText;
    sf::Text sportsText;
    sf::Text historyText;
    sf::Text iqText;
    sf::Text backText;
    sf::Text startText;
    sf::Text highscoreText;
    sf::Text settingsText;
    sf::Text exitText;
    sf::Text difficultyTitle;
    sf::Text questionText;
    sf::Text timerText;
    sf::Text resultTitle;
    sf::Text finalScoreText;
    sf::Text correctText;
    sf::Text wrongText;
    sf::Text accuracyText;
    sf::Text performanceText;
    sf::Text optionText[4];
    sf::Text playAgainText;
    sf::Text menuText;
    sf::Text startQuizText;
    sf::Text nameBackText;
    sf::Text playerText;
    sf::Text categoryText;
    sf::Text difficultyText;
    sf::Text questionCounterText;
    sf::Text streakText;
    sf::Text questionsMinusText;
    sf::Text questionsPlusText;
    sf::Text timerMinusText;
    sf::Text timerPlusText;
    sf::Text settingsSaveText;
    sf::Text settingsBackText;
    sf::Text highscoreBackText;
    sf::Text settingsTitle;
    sf::Text questionsLabel;
    sf::Text timerLabel;
    sf::Text questionsValue;
    sf::Text timerValue;
    sf::Text highscoreTitle;
    sf::Text developerText;
    sf::Text highscoreEntries[MAX_HIGHSCORES];

    //RectangleShape Variables
    sf::RectangleShape scienceButton;
    sf::RectangleShape computerButton;
    sf::RectangleShape sportsButton;
    sf::RectangleShape historyButton;
    sf::RectangleShape iqButton;
    sf::RectangleShape backButton;
    sf::RectangleShape startButton;
    sf::RectangleShape highscoreButton;
    sf::RectangleShape settingsButton;
    sf::RectangleShape exitButton;
    sf::RectangleShape easyButton;
    sf::RectangleShape mediumButton;
    sf::RectangleShape hardButton;
    sf::RectangleShape difficultyBackButton;
    sf::RectangleShape inputBox;
    sf::RectangleShape startQuizButton;
    sf::RectangleShape nameBackButton;
    sf::RectangleShape playAgainButton;
    sf::RectangleShape menuButton;
    sf::RectangleShape highscoreBackButton;
    sf::RectangleShape questionsMinusButton;
    sf::RectangleShape questionsPlusButton;
    sf::RectangleShape timerMinusButton;
    sf::RectangleShape timerPlusButton;
    sf::RectangleShape settingsSaveButton;
    sf::RectangleShape settingsBackButton;
    sf::RectangleShape optionButton[4];
    sf::RectangleShape headerBar;
    sf::RectangleShape questionPanel;
    sf::RectangleShape settingsPanel;

    //Other Variables
    sf::RenderWindow window;
    sf::Font font;
    sf::Texture backgroundTexture;
    sf::Texture logoTexture;
    sf::Sprite background;
    sf::Sprite logo;
    sf::Clock questionClock;
    sf::Clock answerClock;
    
public:
    Game();
    void run();

private:
    //Main Functions
    void processEvents();
    void render();
    void update();
    void loadAssets();

    //Menu Functions
    void setupMainMenu();
    void setupCategoryMenu();
    void setupDifficultyMenu();
    void setupNameScreen();
    void setupQuizScreen();
    void setupResultScreen();

    //Questions and Quiz related Functions
    void loadingQuestions(string category);
    int getRandomQuestion();
    void loadQuestion(int index);
    void checkAnswer(int answer);
    void updateScoreText();
    void updateTimer();

    //Settings
    void setupSettingsScreen();
    void loadSettings();
    void saveSettings();

    //High Score
    void setupHighScoreScreen();
    void updateHighScores();
    void loadHighScores();
    void saveHighScores();
};