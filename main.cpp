// Group Members:
//                  1. Safwan Hafeez     22I-0588
//                  2. Muhammad Zohaib   22I-0538
//                  3. Soban Athar       22I-0535
//                  4. Usaid Azeem       22I-0515


#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <Windows.h>
#include <time.h>

using namespace sf;

struct sprite                                                   // A structure is a collection of different datatypes of variables
{                                                               // in one place at the same time
    int xaxis, yaxis;
    int x1, y1;
    int nature, check1;                                         // Making a structure sprite having following variables
    int check2;

    sprite()
    {
        check1 = 0 ;
        check2 = 255 ;
    }
}   board[10][10];

int swapSprites( sprite a, sprite b);                           // Swap function prototype

bool hasPossibleMoves();
void shuffleBoard();

void mainMenu(RenderWindow &app);                                 // Main Menu function prototype

void game(RenderWindow &app);                                     // Game function prototype

void game2(RenderWindow &app);                                    // Level 2 Game Function Prototype

void modeSelect(RenderWindow &app);                               // Mode Selector function prototype

void pauseMenu(RenderWindow &app);                                // Pause Menu Function Prototype

bool hasPossibleMoves();
void shuffleBoard();

// Global scaling variables
float scaleX = 1.0f;
float scaleY = 1.0f;
const float BASE_WIDTH = 740.0f;
const float BASE_HEIGHT = 480.0f;

void updateScale(RenderWindow &app) {
    Vector2u windowSize = app.getSize();
    scaleX = windowSize.x / BASE_WIDTH;
    scaleY = windowSize.y / BASE_HEIGHT;
}

Vector2i getScaledMousePos(RenderWindow &app, Vector2i offset = Vector2i(0, 0)) {
    Vector2i rawPos = Mouse::getPosition(app);
    return Vector2i(rawPos.x / scaleX, rawPos.y / scaleY) - offset;
}

int main()                                                      // Main Function
{
    RenderWindow app(VideoMode(740, 480), "Menegerie", Style::Default);
    app.setFramerateLimit(60);
    
    updateScale(app);

    while(app.isOpen()) {
        mainMenu(app);                                                 // Main Menu function called
    }
    return 0;
}

void game(RenderWindow &app)
{
    int ts = 54;                                                // Tile Size
    int movesLeft = 30;                                         // Moves limit for normal mode

    Vector2i offset(48,24);                                     // Vector Offset

    srand(time(0));

    // RenderWindow app ( VideoMode ( 740, 480 ) , "Menegerie");   // Screen Resolution and Title
    // app.setFramerateLimit(60);                                  // Screen FPS

    Texture t1,t2,t3;                                           // Declaring Textures

    t1.loadFromFile("images/back2.jpg");                        
    t2.loadFromFile("images/newanimals.png");                   // Loading Textures
    t3.loadFromFile("images/cursor.png");

    SoundBuffer swap;
    swap.loadFromFile("sound/swap.ogg");

    Sound sScore;
    sScore.setBuffer(swap);

    SoundBuffer combo;
    combo.loadFromFile("sound/combo.ogg");

    Sound divine;
    divine.setBuffer(combo);

    Sprite background(t1), gems(t2), Cursor(t3);                // Settings Sprites as Background, gems, and cursor

    for (int i = 1 ; i <= 8 ; i++)
    {
        for (int j = 1 ; j <= 8 ; j++)                          // Making a Board
        {
            board[i][j].nature = rand()%7;
            // Prevent initial matches
            while ((i > 1 && board[i][j].nature == board[i-1][j].nature) ||
                   (j > 1 && board[i][j].nature == board[i][j-1].nature)) {
                board[i][j].nature = rand()%7;
            }
            board[i][j].x1 = j*ts;
            board[i][j].y1 = i*ts;
            board[i][j].yaxis = j;
            board[i][j].xaxis = i;
        }
    }
    
    int checkInput = 0;
    int xPos, yPos;
    int x,y;
    
    Vector2i pos;

    bool swapable = 0;
    bool moveable = 0;

    int score = 0;

    while (app.isOpen())                                        // When app is open
    {
        Event e;

        while (app.pollEvent(e))
        {
            if (e.type == Event::Closed)                        // If Close / Cross is Pressed
            {
                app.close();                                    // Close App
            }

            if (e.type == Event::KeyPressed)
            { 
		        if (e.key.code == Keyboard::H)                  // When H is Pressed
                {
		            pauseMenu(app);                                // Pause Menu
                }
            }

            if (e.type == Event::MouseButtonPressed)            
            {
                if (e.mouseButton.button == Mouse::Left)        // When Left Mouse Button Pressed
                {
                   if (!swapable && !moveable) checkInput++;    // Check condition for swap
                   pos = getScaledMousePos(app, offset);        // Getting Position of Mouse with scaling
                }
            }
            if (e.type == Event::Resized) {
                updateScale(app);
                View view(FloatRect(0, 0, BASE_WIDTH, BASE_HEIGHT));
                app.setView(view);
            }
            
            if (e.type == Event::KeyPressed && e.key.code == Keyboard::Escape) {
                return;
            }
        }

        if (checkInput == 1)                                    // When Click is pressed once
        {
            xPos = pos.x / ts + 1;
            yPos = pos.y / ts + 1;
        }

        if (checkInput == 2)                                    // When Click is pressed twice
        {
            x = pos.x / ts + 1;
            y = pos.y / ts + 1;

            if ( abs(x - xPos) + abs( y - yPos ) == 1 )         // Check Condition for swap
            {
                swapSprites( board[yPos][xPos], board[y][x]);   // Swapping Positions of sprites, Calling swapSprites Function
            
                swapable = 1;                                   // Swap True
                checkInput = 0;
                movesLeft--;                                    // Decrement moves counter
            }

            else
            {
                checkInput = 1;
            }
        }

        for (int i = 1; i <= 8; i++)                            // Nested Loops for Finding a Match On the Board                         
        {
        	for (int j = 1; j <= 8; j++)
        	{
        		if (board[i][j].nature == board[i + 1][j].nature)
        		{
        			if (board[i][j].nature == board[i - 1][j].nature)
        			{
        				for (int n = -1; n <= 1; n++)
        				{
        					board[i + n][j].check1++;           // For Rows
        				}
        			}
        		}

        		if (board[i][j].nature == board[i][j + 1].nature)
        		{
        			if (board[i][j].nature == board[i][j - 1].nature)
        			{
        				for (int n = -1 ; n <= 1; n++)
        				{
        					board[i][j + n].check1++;           // For Columns
        				}
        			}
        		}
        	}
        }

        moveable = false;

        int cnt = 1;

        while (cnt <= 8)                                        // Moving Animation of Swapped Sprites
        {
            int j = 1;

            while (j <= 8)
            {
                sprite &p = board[cnt][j];

                int changeX, changeY;                           // Change in Position

                int n = 0;
                while (n < 4)
                {
                    changeX = p.x1 - p.yaxis * ts;
                    changeY = p.y1 - p.xaxis * ts;

                    if (changeX)
                    {
                        p.x1 = p.x1 - changeX / abs(changeX);
                    }

                    if (changeY)
                    {
                        p.y1 = p.y1 - changeY / abs(changeY);
                    }

                    if (changeX || changeY)
                    {
                        moveable = 1;
                    }

                    n++;
                }

                j++;
            }

            cnt++;
        }


        if (!moveable)                                          // Amination loop for deletion of Swapped Sprites
        {
        	for (int i = 1; i <= 8; i++)
        	{
        		for (int j = 1; j <= 8; j++)
        		{
        			if (board[i][j].check1)
        			{
        				if (board[i][j].check2 > 10)
        				{
        					board[i][j].check2 -= 10;       
        					moveable = true;                    // Checked that sprite is Swapable
        				}
        			}
        		}
        	}
        }

        int swapCheck = 0;

        int i = 1;

        while (i <= 8)
        {
            int j = 1;

            while (j <= 8)
            {
                swapCheck += board[i][j].check1;                // Swap Check, If there is no Swap
                j++;                                            
            }
            i++;
        }

        int count = 0;

        for (int i = 1; i <= 8; i++)                            // Updation of the Board
        {
        	for (int j = 1; j <= 8; j++)                        // After the Swapped Sprites Get Deleted 
        	{
        		if (board[i][j].check1 == 2)
                {
                    sScore.play();
                    score = score + 5;

                    count++;
                }

                else if (board[i][j].check1 == 1)
                {
                    sScore.play();
                    score = score + 3;
                }

                if (count == 4)
                {
                    count = 0;
                    divine.play();
                }
        	}
        }

        Font font;                                              // Declaring Font
        font.loadFromFile("font/font.ttf");                     // Loading Font

        Text text;                                              // Declaring Text
        Text help;

        text.setFont(font);                                     // Setting font of text to be Loaded Font
        help.setFont(font);

        text.setString("Score:   " + std::to_string(score));    // Displaying Score on the Screen

        help.setString("Press H for Help\nESC: Mode Select");   // Displaying Help on the Screen

        text.setCharacterSize(35);                              // Character Size in Pixels
        help.setCharacterSize(20);

        text.setFillColor(sf::Color::Green);                    // Setting Text Color
        text.setStyle(sf::Text::Style::Bold);                   // Setting Bold Style
        text.setOutlineColor(sf::Color::Black);                 // Setting Outline

        help.setFillColor(sf::Color::Green);                    // Setting Text Color
        help.setStyle(sf::Text::Style::Bold);                   // Setting Bold Style
        help.setOutlineColor(sf::Color::Black);                 // Setting Outline

        text.setOutlineThickness(3.5);                          // Outline Thickness

        text.setPosition(510,50);                               // Setting Position on the Screen
        
        Text targetText;
        targetText.setFont(font);
        targetText.setString("Target: 300");
        targetText.setCharacterSize(25);
        targetText.setFillColor(Color::Yellow);
        targetText.setStyle(Text::Bold);
        targetText.setOutlineColor(Color::Black);
        targetText.setOutlineThickness(2);
        targetText.setPosition(510, 100);

        Text movesText;
        movesText.setFont(font);
        movesText.setString("Moves Left: " + std::to_string(movesLeft));
        movesText.setCharacterSize(25);
        movesText.setFillColor(Color::Red);
        movesText.setStyle(Text::Bold);
        movesText.setOutlineColor(Color::Black);
        movesText.setOutlineThickness(2);
        movesText.setPosition(510, 130);

        help.setOutlineThickness(3.5);                          // Outline Thickness

        help.setPosition(510,380);

        if (swapable && !moveable)
        {
        	if (!swapCheck)                                     // If there is no Match, swap again
        	{
        		swapSprites(board[yPos][xPos], board[y][x]);
        	}

        	swapable = 0;
        }

        if (!moveable && !swapable && !swapCheck) {
            if (!hasPossibleMoves()) {
                // Visual Feedback for Shuffle
                Text shuffleText;
                shuffleText.setFont(font);
                shuffleText.setString("No Moves! Shuffling...");
                shuffleText.setCharacterSize(40);
                shuffleText.setFillColor(Color::Yellow);
                shuffleText.setStyle(Text::Bold);
                shuffleText.setOutlineColor(Color::Black);
                shuffleText.setOutlineThickness(3);
                FloatRect textRect = shuffleText.getLocalBounds();
                shuffleText.setOrigin(textRect.left + textRect.width/2.0f, textRect.top + textRect.height/2.0f);
                shuffleText.setPosition(BASE_WIDTH/2.0f, BASE_HEIGHT/2.0f);
                app.draw(shuffleText);
                app.display();
                sf::sleep(sf::seconds(1.5f));

                shuffleBoard();
            }
        }

        // Game Over Condition - No moves left
        if (movesLeft <= 0 && score < 300) {
             Text gameOverText;
             gameOverText.setFont(font);
             gameOverText.setString("GAME OVER - No Moves Left!");
             gameOverText.setCharacterSize(50);
             gameOverText.setFillColor(Color::Red);
             gameOverText.setStyle(Text::Bold);
             gameOverText.setOutlineColor(Color::Black);
             gameOverText.setOutlineThickness(4);
             
             FloatRect textRect = gameOverText.getLocalBounds();
             gameOverText.setOrigin(textRect.left + textRect.width/2.0f, textRect.top + textRect.height/2.0f);
             gameOverText.setPosition(BASE_WIDTH/2.0f, BASE_HEIGHT/2.0f);
             
             app.draw(gameOverText);
             app.display();
             
             // Wait for input
             while(app.isOpen()) {
                 Event e;
                 while(app.pollEvent(e)) {
                     if (e.type == Event::Closed) {
                         app.close();
                         return;
                     }
                     if (e.type == Event::KeyPressed || e.type == Event::MouseButtonPressed) {
                         return;
                     }
                 }
             }
             return;
        }

        // Win Condition
        if (score >= 300) {
             Text winText;
             winText.setFont(font);
             winText.setString("YOU WIN!");
             winText.setCharacterSize(60);
             winText.setFillColor(Color::Green);
             winText.setStyle(Text::Bold);
             winText.setOutlineColor(Color::Black);
             winText.setOutlineThickness(4);
             
             FloatRect textRect = winText.getLocalBounds();
             winText.setOrigin(textRect.left + textRect.width/2.0f, textRect.top + textRect.height/2.0f);
             winText.setPosition(BASE_WIDTH/2.0f, BASE_HEIGHT/2.0f);
             
             app.draw(winText);
             app.display();
             
             // Wait for input
             while(app.isOpen()) {
                 Event e;
                 while(app.pollEvent(e)) {
                     if (e.type == Event::Closed) {
                         app.close();
                         return;
                     }
                     if (e.type == Event::KeyPressed || e.type == Event::MouseButtonPressed) {
                         return;
                     }
                 }
             }
             return;
        }

        if (!moveable)
        {
        	for (int i = 8; i > 0; i--)
        	{
        		for (int j = 1; j <= 8; j++)
        		{
        			if (board[i][j].check1)
        			{
        				for (int n = i; n > 0; n--)
        				{
        					if (!board[n][j].check1)            // Displaying Board without matched sprites
        					{
        						swapSprites(board[n][j], board[i][j]);
        						break;
        					}
        				}
        			}
        		}
        	}

        	int j = 1;

            while (j <= 8)
            {
                int i = 8, n = 0;

                while (i > 0)
                {
                    if (board[i][j].check1)
                    {
                        board[i][j].nature = rand() % 7;        // Displaying New Sprites after the Swapped ones are matched 
                        board[i][j].y1 = -ts * n++;
                        board[i][j].check1 = 0;
                        board[i][j].check2 = 255;
                    }
                    i--;
                }
                j++;
            }
        }

        app.draw(background);                                   // Drawing Background on the Display Screen

        for (int i = 1; i <= 8; i++)
        {
        	for (int j = 1; j <= 8; j++)                        // Loop for Drawing Gems on the Display Screen
        	{
        		sprite p = board[i][j];
        		gems.setTextureRect(IntRect(p.nature *49, 0, 49, 49));
        		gems.setColor(Color(255, 255, 255, p.check2));
        		gems.setPosition(p.x1, p.y1);
        		gems.move(offset.x - ts, offset.y - ts);
        		app.draw(gems);                                 // Drawing Gems
        	}
        }

        app.draw(text);
        app.draw(targetText);
        app.draw(movesText);
        app.draw(help);
        app.display();
    }
}

int swapSprites( sprite a, sprite b)
{
    int temp1, temp2;

    temp1 = a.xaxis;
    a.xaxis = b.xaxis;                                          // Swapping X-Axis of 1st Sprite with 2nd
    b.xaxis = temp1;

    temp2 = a.yaxis;
    a.yaxis = b.yaxis;                                          // Swapping Y-Axis of 1st Sprite with 2nd
    b.yaxis = temp2;

    board[a.xaxis][a.yaxis] = a;                                // Sorting Position on Board of Sprite A 
    board[b.xaxis][b.yaxis] = b;                                // Sorting Position on Board of Sprite B
   
    return 0;
}

void mainMenu(RenderWindow &app)
{
    // RenderWindow app(VideoMode(740, 480), "Main Menu");         // Screen resolution and Screen Title
    // app.setFramerateLimit(60);                                  // Setting FPS

    Texture menu;                                               // Declaring a Texture named Menu
    menu.loadFromFile("images/mainMenu.jpg");                   // Loading texture
    Sprite background (menu);                                   // Setting Background to be Menu

    Font font;                                                  // Declaring Font
    font.loadFromFile("font/font.ttf");                         // Loading Font

    Text text;                                                  // Declaring Text
    text.setFont(font);                                         // Setting font of text to be Loaded Font



    text.setString("\t\t\t\t\t\t\t\t--Welcome to Menegerie-- \n\n The Goal of the game is to make sequence of any animal \n \t\t\t\tSequences have to be more than of 3 tiles \n\n \t\t\t\t\t\t\t\t\t\t\t\t  START \n\n \t\t\t\t\t\t\t\t\t\t\t\t   EXIT");
    
    text.setCharacterSize(35);                                  // Character Size in Pixels

    text.setFillColor(sf::Color::Green);                        // Setting Text Color
    text.setStyle(sf::Text::Style::Bold);                       // Setting Bold Style
    text.setOutlineColor(sf::Color::Black);                     // Setting Outline

    text.setOutlineThickness(3.5);                              // Outline Thickness

    sf::FloatRect textRect = text.getLocalBounds();             // Getting Text Position

    text.setOrigin(textRect.left + textRect.width/2.0f, textRect.top  + textRect.height/2.0f);

    text.setPosition(sf::Vector2f(BASE_WIDTH/2.0f, BASE_HEIGHT/2.0f));          // Centering Text on the Main Screen

    RectangleShape startButton;                                 // Making Shape Start Button
    startButton.setSize(Vector2f(85, 50));                      // Sizing Start
    startButton.setPosition(410-75, 300-25);                    // Positioning Start
    startButton.setFillColor(Color::Green);                     // Color Green

    startButton.setOutlineColor(Color::Black);                  // Outlining Start
    startButton.setOutlineThickness(3.5);                       // Outline Thickness of Start

    RectangleShape endButton;                                   // Making Shape End Button
    endButton.setSize(Vector2f(85, 50));                        // Sizing End
    endButton.setPosition(410-75, 300+50);                      // Positioning End
    endButton.setFillColor(Color::Red);                         // Color Red

    endButton.setOutlineColor(Color::Black);                    // Outlining End
    endButton.setOutlineThickness(3.5);                         // Outline Thickness of End

    SoundBuffer play, start, end;
    play.loadFromFile("sound/play.ogg");
    start.loadFromFile("sound/start.ogg");
    end.loadFromFile("sound/end.ogg");

    Sound main, sbtn, ebtn, sScore;
    main.setBuffer(play);
    sbtn.setBuffer(start);
    ebtn.setBuffer(end);

    while (app.isOpen())                                        // While App is Open
    {
        app.clear();
        app.draw(background);
        app.draw(endButton);
        app.draw(startButton);
        app.draw(text);                                             // Drawing Text
        app.display();

        Event event;

        while (app.pollEvent(event))
        {
            if (event.type == Event::Closed)                    // If Cross / Close is pressed
            {
                app.close();
            }
            if (event.type == Event::Resized) {
                updateScale(app);
                View view(FloatRect(0, 0, BASE_WIDTH, BASE_HEIGHT));
                app.setView(view);
            }
        }

        Vector2i mousePos = Mouse::getPosition(app);            // Getting Position of Mouse
        Vector2f scaledMousePos(mousePos.x / scaleX, mousePos.y / scaleY);  // Scale mouse position

        if (startButton.getGlobalBounds().contains(scaledMousePos.x, scaledMousePos.y))
        {
            if (Mouse::isButtonPressed(Mouse::Left))            // If Start is pressed
            {
                sbtn.play();
                sbtn.play();
                // app.close();                                    // Close App
                modeSelect(app);                                   // Mode Slector Called
                if (!app.isOpen()) return;
            }
        }

        if (endButton.getGlobalBounds().contains(scaledMousePos.x, scaledMousePos.y))
        {
            if (Mouse::isButtonPressed(Mouse::Left))            // If End is pressed
            {
                ebtn.play();
                sf::sleep(sf::seconds(1));
                ebtn.play();
                sf::sleep(sf::seconds(1));
                app.close();                                    // Close App
                return;
            }  
        }
    }
}

void modeSelect(RenderWindow &app)
{
    // RenderWindow window(VideoMode(740, 480), "Mode Selector");  // Screen Resolution
    // window.setFramerateLimit(60);

    Texture levelBackground;
    levelBackground.loadFromFile("images/back1.jpg");           // Loading Background
    Sprite background(levelBackground);

    Font font;
    font.loadFromFile("font/font.ttf");                         // Loading Font

    Text text;
    text.setFont(font);                                         // Setting Font

    text.setString("\t\t\t  Mode Selector \n\n 1. Press Q for Normal Mode \n\n   2. Press W for Trial Mode \n\n   \t\t3. Press E to Exit");
    
    text.setCharacterSize(35);

    text.setFillColor(sf::Color::Green);                        // Color Set to Green
    text.setStyle(sf::Text::Style::Bold);                       // Style Set to Bold
    text.setOutlineColor(sf::Color::Black);                     // Outline Black

    text.setOutlineThickness(3.5);                              // OutlineThickness Setting

    sf::FloatRect textRect = text.getLocalBounds();

    text.setOrigin(textRect.left + textRect.width/2.0f, textRect.top  + textRect.height/2.0f);

    text.setPosition(sf::Vector2f(BASE_WIDTH/2.0f, BASE_HEIGHT/2.0f));          // Centering the Text

    SoundBuffer start;
    start.loadFromFile("sound/start.ogg");

    Sound sbtn;
    sbtn.setBuffer(start);

    while (app.isOpen()) 
    {
        app.clear();
        app.draw(background);                                    // Drawing Background
        app.draw(text);                                          // Drawing Text
        app.display();                                           // Displaying Window

        Event e;

        while (app.pollEvent(e)) 
        {
            if (e.type == Event::KeyPressed) 
            {
                if (e.key.code == Keyboard::Q)                  // Q pressed
                {
                    sbtn.play();
                    sbtn.play();
                    // app.close();                             // Window Closed
                    game(app);                                     // Normal Game Called
                    if (!app.isOpen()) return;
                }

                if (e.key.code == Keyboard::W)                  // W pressed
                {
                    sbtn.play();
                    // window.close();                             // Window Closed
                    game2(app);                                    // Time Trial Game Called
                    if (!app.isOpen()) return;
                }

                if (e.key.code == Keyboard::E)                  // E Pressed
                {
                    app.close();                             // Window Closed
                    return;
                }

                // app.close();
                // return;
            }

            if (e.type == Event::Closed)
            {
                app.close();
                return;
            }
            if (e.type == Event::Resized) {
                updateScale(app);
                View view(FloatRect(0, 0, BASE_WIDTH, BASE_HEIGHT));
                app.setView(view);
            }
        }
    }
}

void game2(RenderWindow &app)
{
    int ts = 54;                                                // Tile Size

    Vector2i offset(48,24);                                     // Vector Offset

    srand(time(0));

    // RenderWindow app ( VideoMode ( 740, 480 ) , "Menegerie");   // Screen Resolution and Title
    // app.setFramerateLimit(60);                                  // Screen FPS

    Texture t1,t2,t3;                                           // Declaring Textures

    t1.loadFromFile("images/back2.jpg");                        
    t2.loadFromFile("images/newanimals.png");                   // Loading Textures
    t3.loadFromFile("images/cursor.png");

    Font font;
    font.loadFromFile("font/font.ttf");

    Sprite background(t1), gems(t2), Cursor(t3);                // Settings Sprites as Background, gems, and cursor

    Text infoText;
    infoText.setFont(font);
    infoText.setString("Survive!\nWin at 300 Score");
    infoText.setCharacterSize(20);
    infoText.setFillColor(Color::Red);
    infoText.setStyle(Text::Bold);
    infoText.setOutlineColor(Color::Black);
    infoText.setOutlineThickness(2);
    infoText.setPosition(510, 100);

    RectangleShape progressBar;
    progressBar.setPosition(510,150);                           // Position of Progress Bar
    progressBar.setSize(Vector2f(100,20));                      // Setting Size of Progress Bar
    progressBar.setFillColor(sf::Color::Green);                 // Setting Color of Progress Bar

    progressBar.setOutlineColor(sf::Color::Black);              // Setting outline of Bar
    progressBar.setOutlineThickness(2.5);                       // Setting Thickness of Outline

    SoundBuffer swap;
    swap.loadFromFile("sound/swap.ogg");

    Sound sScore;
    sScore.setBuffer(swap);

    SoundBuffer combo;
    combo.loadFromFile("sound/combo.ogg");

    Sound divine;
    divine.setBuffer(combo);

    const float decayRate = 3.3f;                               // Decay Rate of the Progress Bar (per second)
    const float growthRate = 3.0f;                              // Growth Rate of the Progress Bar (per match)
    
    Clock clock;

    for (int i = 1 ; i <= 8 ; i++)
    {
        for (int j = 1 ; j <= 8 ; j++)                          // Making a Board
        {
            board[i][j].nature = rand()%7;
            // Prevent initial matches
            while ((i > 1 && board[i][j].nature == board[i-1][j].nature) ||
                   (j > 1 && board[i][j].nature == board[i][j-1].nature)) {
                board[i][j].nature = rand()%7;
            }
            board[i][j].x1 = j*ts;
            board[i][j].y1 = i*ts;
            board[i][j].yaxis = j;
            board[i][j].xaxis = i;
        }
    }
    
    int checkInput = 0;
    int xPos, yPos;
    int x,y;
    
    Vector2i pos;

    bool swapable = 0;
    bool moveable = 0;

    int score = 0;

    while (app.isOpen())                                        // When app is open
    {
        Event e;

        while (app.pollEvent(e))
        {
            if (e.type == Event::Closed)                        // If Close / Cross is Pressed
            {
                app.close();                                    // Close App
            }

            if (e.type == Event::KeyPressed)
            { 
		        if (e.key.code == Keyboard::H)                  // When H is Pressed
                {
		            pauseMenu(app);                                // Pause Menu
                }
            }

            if (e.type == Event::MouseButtonPressed)            
            {
                if (e.mouseButton.button == Mouse::Left)        // When Left Mouse Button Pressed
                {
                   if (!swapable && !moveable) checkInput++;    // Check condition for swap
                   pos = getScaledMousePos(app, offset);        // Getting Position of Mouse with scaling
                }
            }
            if (e.type == Event::Resized) {
                updateScale(app);
                View view(FloatRect(0, 0, BASE_WIDTH, BASE_HEIGHT));
                app.setView(view);
            }

            if (e.type == Event::KeyPressed && e.key.code == Keyboard::Escape) {
                return;
            }
        }

        float dt = clock.restart().asSeconds();
        // Ensure dt is reasonable (prevent huge jumps if window was dragged)
        if (dt > 0.1f) dt = 0.1f;
        
        progressBar.setSize(Vector2f(progressBar.getSize().x - decayRate * dt, progressBar.getSize().y));

        if (progressBar.getSize().x <= 0) {
             // Game Over Logic
             // Simple "Game Over" text display then return
             Text gameOverText;
             gameOverText.setFont(font); // Need to move font loading up or reload
             gameOverText.setString("GAME OVER");
             gameOverText.setCharacterSize(60);
             gameOverText.setFillColor(Color::Red);
             gameOverText.setStyle(Text::Bold);
             gameOverText.setOutlineColor(Color::Black);
             gameOverText.setOutlineThickness(4);
             
             FloatRect textRect = gameOverText.getLocalBounds();
             gameOverText.setOrigin(textRect.left + textRect.width/2.0f, textRect.top + textRect.height/2.0f);
             gameOverText.setPosition(BASE_WIDTH/2.0f, BASE_HEIGHT/2.0f);
             
             app.draw(gameOverText);
             app.display();
             
             // Wait for input
             while(app.isOpen()) {
                 Event e;
                 while(app.pollEvent(e)) {
                     if (e.type == Event::Closed) {
                         app.close();
                         return;
                     }
                     if (e.type == Event::KeyPressed || e.type == Event::MouseButtonPressed) {
                         return;
                     }
                 }
             }
             return;
        }

        if (checkInput == 1)                                    // When Click is pressed once
        {
            xPos = pos.x / ts + 1;
            yPos = pos.y / ts + 1;
        }

        if (checkInput == 2)                                    // When Click is pressed twice
        {
            x = pos.x / ts + 1;
            y = pos.y / ts + 1;

            if ( abs(x - xPos) + abs( y - yPos ) == 1 )         // Check Condition for swap
            {
                swapSprites( board[yPos][xPos], board[y][x]);   // Swapping Positions of sprites, Calling swapSprites Function
            
                swapable = 1;                                   // Swap True
                checkInput = 0;
            }

            else
            {
                checkInput = 1;
            }
        }
        
        for (int i = 1; i <= 8; i++)                            // Nested Loops for Finding a Match on the Board              
        {
        	for (int j = 1; j <= 8; j++)
        	{
        		if (board[i][j].nature == board[i + 1][j].nature)
        		{
        			if (board[i][j].nature == board[i - 1][j].nature)
        			{
        				for (int n = -1; n <= 1; n++)
        				{
        					board[i + n][j].check1++;           // For rows
        				}
        			}
        		}

        		if (board[i][j].nature == board[i][j + 1].nature)
        		{
        			if (board[i][j].nature == board[i][j - 1].nature)
        			{
        				for (int n = -1 ; n <= 1; n++)          // For Columns
        				{
        					board[i][j + n].check1++;
        				}
        			}
        		}
        	}
        }

        moveable = false;

        int cnt = 1;

        while (cnt <= 8)                                        // Moving Animation of Swapped Sprites
        {
            int j = 1;

            while (j <= 8)
            {
                sprite &p = board[cnt][j];

                int changeX, changeY;                           // Change in Position x-axis and y-axis

                int n = 0;
                while (n < 4)
                {
                    changeX = p.x1 - p.yaxis * ts;
                    changeY = p.y1 - p.xaxis * ts;

                    if (changeX)
                    {
                        p.x1 = p.x1 - changeX / abs(changeX);
                    }

                    if (changeY)
                    {
                        p.y1 = p.y1 - changeY / abs(changeY);
                    }

                    if (changeX || changeY)
                    {
                        moveable = 1;
                    }

                    n++;
                }

                j++;
            }

            cnt++;
        }


        if (!moveable)
        {
        	for (int i = 1; i <= 8; i++)
        	{
        		for (int j = 1; j <= 8; j++)
        		{
        			if (board[i][j].check1)
        			{
        				if (board[i][j].check2 > 10)
        				{
        					board[i][j].check2 -= 10;       // Amination loop for deletion of swapped Sprites
        					moveable = true;
        				}
        			}
        		}
        	}
        }

        int swapCheck = 0;

        int i = 1;

        while (i <= 8)
        {
            int j = 1;

            while (j <= 8)
            {
                swapCheck += board[i][j].check1;            // Swap Check, If there is No swap
                j++;
            }
            i++;
        }

        int temp_score = 0;
        int count = 0;

        for (int i = 1; i <= 8; i++)                            // Updation of the Board
        {
        	for (int j = 1; j <= 8; j++)                        // After the Swapped Sprites Get Deleted 
        	{
        		if (board[i][j].check1 == 2)
                {
                    sScore.play();
                    score = score + 5;
                    progressBar.setSize(Vector2f(progressBar.getSize().x + growthRate, progressBar.getSize().y));

                    count++;
                }

                else if (board[i][j].check1 == 1)
                {
                    sScore.play();
                    score = score + 3;
                    progressBar.setSize(Vector2f(progressBar.getSize().x + growthRate, progressBar.getSize().y));
                }

                if (count == 4)
                {
                    count = 0;
                    divine.play();
                }
        	}
        }

        // progressBar.setSize(Vector2f(progressBar.getSize().x + growthRate, progressBar.getSize().y));

        // Font already loaded at start of function
        // font.loadFromFile("font/font.ttf");                     // Loading Font

        Text text;                                              // Declaring Text
        Text help;

        text.setFont(font);                                     // Setting font of text to be Loaded Font
        help.setFont(font);

        text.setString("Score:   " + std::to_string(score));    // Displaying Score on the Screen

        help.setString("Press H for Help\nESC: Mode Select");   // Displaying Help on the Screen

        text.setCharacterSize(35);                              // Character Size in Pixels
        help.setCharacterSize(20);

        text.setFillColor(sf::Color::Green);                    // Setting Text Color
        text.setStyle(sf::Text::Style::Bold);                   // Setting Bold Style
        text.setOutlineColor(sf::Color::Black);                 // Setting Outline

        help.setFillColor(sf::Color::Green);                    // Setting Text Color
        help.setStyle(sf::Text::Style::Bold);                   // Setting Bold Style
        help.setOutlineColor(sf::Color::Black);                 // Setting Outline

        text.setOutlineThickness(3.5);                          // Outline Thickness

        text.setPosition(510,50);                               // Setting Position on the Screen

        help.setOutlineThickness(3.5);                          // Outline Thickness

        help.setPosition(510,380);

        if (swapable && !moveable)
        {
        	if (!swapCheck)                                     // If there is no Match, swap again
        	{
        		swapSprites(board[yPos][xPos], board[y][x]);
        	}

        	swapable = 0;
        }

        if (!moveable && !swapable && !swapCheck) {
            if (!hasPossibleMoves()) {
                shuffleBoard();
            }
        }

        if (!moveable && !swapable && !swapCheck) {
            if (!hasPossibleMoves()) {
                shuffleBoard();
            }
        }

        // Win Condition for Time Trial
        if (score >= 300) {
             Text winText;
             winText.setFont(font);
             winText.setString("YOU WIN!");
             winText.setCharacterSize(60);
             winText.setFillColor(Color::Green);
             winText.setStyle(Text::Bold);
             winText.setOutlineColor(Color::Black);
             winText.setOutlineThickness(4);
             
             FloatRect textRect = winText.getLocalBounds();
             winText.setOrigin(textRect.left + textRect.width/2.0f, textRect.top + textRect.height/2.0f);
             winText.setPosition(BASE_WIDTH/2.0f, BASE_HEIGHT/2.0f);
             
             app.draw(winText);
             app.display();
             
             // Wait for input
             while(app.isOpen()) {
                 Event e;
                 while(app.pollEvent(e)) {
                     if (e.type == Event::Closed) {
                         app.close();
                         return;
                     }
                     if (e.type == Event::KeyPressed || e.type == Event::MouseButtonPressed) {
                         return;
                     }
                 }
             }
             return;
        }

        if (!moveable)
        {
        	for (int i = 8; i > 0; i--)
        	{
        		for (int j = 1; j <= 8; j++)
        		{
        			if (board[i][j].check1)
        			{
        				for (int n = i; n > 0; n--)
        				{
        					if (!board[n][j].check1)        // Displaying Board without matched sprites
        					{
        						swapSprites(board[n][j], board[i][j]);
        						break;
        					}
        				}
        			}
        		}
        	}

        	int j = 1;

            while (j <= 8)
            {
                int i = 8, n = 0;

                while (i > 0)
                {
                    if (board[i][j].check1)
                    {
                        board[i][j].nature = rand() % 7;    // Displaying New Sprites after the Swapped ones are matched 
                        board[i][j].y1 = -ts * n++;
                        board[i][j].check1 = 0;
                        board[i][j].check2 = 255;
                    }
                    i--;
                }
                j++;
            }
        }

        app.draw(background);                               // Drawing Background on the Display Screen

        for (int i = 1; i <= 8; i++)
        {
        	for (int j = 1; j <= 8; j++)                    // Loop for Drawing Gems on the Display Screen
        	{
        		sprite p = board[i][j];
        		gems.setTextureRect(IntRect(p.nature *49, 0, 49, 49));
        		gems.setColor(Color(255, 255, 255, p.check2));
        		gems.setPosition(p.x1, p.y1);
        		gems.move(offset.x - ts, offset.y - ts);
        		app.draw(gems);                             // Drawing Gems
        	}
        }

        app.draw(progressBar);
        app.draw(infoText);
        app.draw(text);
        app.draw(help);
        app.display();
    }
}

void pauseMenu(RenderWindow &window)
{
    // RenderWindow window(VideoMode(740, 480), "Pause Menu");

	Texture pauseMenu;

	pauseMenu.loadFromFile("images/back1.jpg");

	Sprite background(pauseMenu);

	Font font;
	font.loadFromFile("font/font.ttf");

	Text text;
    Text credits;

	text.setFont(font);
    credits.setFont(font);
	 
	text.setString("The Goal of the game is to make sequence of any animal \n \t\t\t\tSequences have to be more than of 3 tiles \n\n \t\t\t\t\t\t\t\t\t\t Press B for Back");
	credits.setString("Game Made By: \n \t\t\t\t\t 1. Safwan Hafeez \n \t\t\t\t\t 2. Muhammad Zohaib \n \t\t\t\t\t 3. Soban Athar \n \t\t\t\t\t 4. Usaid Azeem");

    text.setCharacterSize(35);                              // Character Size in Pixels

    text.setFillColor(sf::Color::Green);                    // Setting Text Color
    text.setStyle(sf::Text::Style::Bold);                   // Setting Bold Style
    text.setOutlineColor(sf::Color::Black);                 // Setting Outline

    text.setOutlineThickness(3.5);                          // Outline Thickness

    credits.setCharacterSize(20);                           // Character Size in Pixels

    credits.setFillColor(sf::Color::Green);                 // Setting Text Color
    credits.setStyle(sf::Text::Style::Bold);                // Setting Bold Style
    credits.setOutlineColor(sf::Color::Black);              // Setting Outline

    credits.setOutlineThickness(2.25);                       // Outline Thickness

    credits.setPosition(10,350);

    sf::FloatRect textRect = text.getLocalBounds();         // Getting Text Position

    text.setOrigin(textRect.left + textRect.width/2.0f, textRect.top  + textRect.height/2.0f);

    text.setPosition(sf::Vector2f(BASE_WIDTH/2.0f, BASE_HEIGHT/2.0f));      // Centering Text on the Main Screen
	
	while (window.isOpen())
    {
        window.clear();
        window.draw(background);
        window.draw(text);
        window.draw(credits);
        window.display();

	    Event e;

	    while (window.pollEvent(e))
        {
	        if (e.type == Event::KeyPressed)
            {
	            if (e.key.code == Keyboard::B)
                {
	                return;
                }   
	        }

            if (e.type == Event::Closed)
            {                   
                window.close();
            }
            if (e.type == Event::Resized) {
                updateScale(window);
                View view(FloatRect(0, 0, BASE_WIDTH, BASE_HEIGHT));
                window.setView(view);
            }
	    }
    }
}

bool hasPossibleMoves() {
    sprite tempBoard[10][10];
    // Copy board
    for(int i=1;i<=8;i++) for(int j=1;j<=8;j++) tempBoard[i][j] = board[i][j];

    // Helper lambda to check matches on tempBoard
    auto check = [&](int r, int c) {
        if (r > 1 && r < 8 && tempBoard[r][c].nature == tempBoard[r-1][c].nature && tempBoard[r][c].nature == tempBoard[r+1][c].nature) return true;
        if (c > 1 && c < 8 && tempBoard[r][c].nature == tempBoard[r][c-1].nature && tempBoard[r][c].nature == tempBoard[r][c+1].nature) return true;
        return false;
    };

    // Horizontal swaps
    for(int i=1;i<=8;i++) {
        for(int j=1;j<8;j++) {
            std::swap(tempBoard[i][j].nature, tempBoard[i][j+1].nature);
            // Check matches around the swapped pair
            // We need to check if ANY match is formed.
            // The simple check logic:
            bool match = false;
            for(int r=1;r<=8;r++) {
                for(int c=1;c<=8;c++) {
                     if (r<=6 && tempBoard[r][c].nature == tempBoard[r+1][c].nature && tempBoard[r][c].nature == tempBoard[r+2][c].nature) match = true;
                     if (c<=6 && tempBoard[r][c].nature == tempBoard[r][c+1].nature && tempBoard[r][c].nature == tempBoard[r][c+2].nature) match = true;
                }
            }
            std::swap(tempBoard[i][j].nature, tempBoard[i][j+1].nature);
            if (match) return true;
        }
    }
    // Vertical swaps
    for(int i=1;i<8;i++) {
        for(int j=1;j<=8;j++) {
            std::swap(tempBoard[i][j].nature, tempBoard[i+1][j].nature);
            bool match = false;
            for(int r=1;r<=8;r++) {
                for(int c=1;c<=8;c++) {
                     if (r<=6 && tempBoard[r][c].nature == tempBoard[r+1][c].nature && tempBoard[r][c].nature == tempBoard[r+2][c].nature) match = true;
                     if (c<=6 && tempBoard[r][c].nature == tempBoard[r][c+1].nature && tempBoard[r][c].nature == tempBoard[r][c+2].nature) match = true;
                }
            }
            std::swap(tempBoard[i][j].nature, tempBoard[i+1][j].nature);
            if (match) return true;
        }
    }
    return false;
}

void shuffleBoard() {
    for (int i = 1 ; i <= 8 ; i++) {
        for (int j = 1 ; j <= 8 ; j++) {
            board[i][j].nature = rand()%7;
            while ((i > 1 && board[i][j].nature == board[i-1][j].nature) ||
                   (j > 1 && board[i][j].nature == board[i][j-1].nature)) {
                board[i][j].nature = rand()%7;
            }
            board[i][j].x1 = j*54;
            board[i][j].y1 = i*54;
            board[i][j].check1 = 0;
            board[i][j].check2 = 255;
        }
    }
}