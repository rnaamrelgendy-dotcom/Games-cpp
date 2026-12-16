🎮 Tic-Tac-Toe Collection – OOP Project
📌 About the Project
This project is developed as part of CS213 – Object Oriented Programming (Assignment 3).

It is a collection of different Tic-Tac-Toe variations, each with its own rules, board design, and winning conditions.

The project is developed using C++ and Qt for the graphical user interface (GUI).

Players can choose from different games and play against another player or the computer (where supported).
🎯 Available Games
The project includes the following 11 games:
#GameDescription1SUSPlayers place S or U to form the sequence SUS and score points.2Four-in-a-RowPlayers try to connect four marks horizontally, vertically, or diagonally on a 6×7 board.35×5 Tic-Tac-ToePlayers compete to create the highest number of three-in-a-row sequences.4Word Tic-Tac-ToePlayers place letters to form valid three-letter English words using a dictionary file.5Misère Tic-Tac-ToePlayers try to avoid forming three marks in a row.6Diamond Tic-Tac-ToePlayers complete a line of three and a line of four marks in different directions to win.74×4 Tic-Tac-ToePlayers move their four tokens to create a three-in-a-row alignment.8Pyramid Tic-Tac-ToeA Tic-Tac-Toe variation played on a pyramid-shaped board.9Numerical Tic-Tac-ToePlayers use odd and even numbers to create a line that adds up to 15.10Obstacles Tic-Tac-ToeA 6×6 game where random obstacles are added to the board during gameplay.11Ultimate Tic-Tac-ToeA game containing nine smaller Tic-Tac-Toe boards inside one large board.
🖥️ Technologies Used
- C++ – Game logic and implementation.
- Qt – Graphical User Interface.
- CMake – Project build configuration.
- OOP – Organizing and managing the different games.
  🧩 Object-Oriented Programming Concepts
  The project applies the main OOP concepts to make the code organized, reusable, and easier to maintain.
1. Encapsulation
- Each game has its own board and game logic.
- Data members are protected or private where appropriate.
- Functions control how the board is updated and how the game rules are applied.
2. Inheritance
- Different game boards inherit from the common Board class.
- Game players inherit from the common Player class.
- This allows different games to share basic functionality without rewriting everything.
3. Polymorphism
- Virtual functions such as update_board(), is_win(), and is_draw() are implemented differently for each game.
- Each game provides its own behavior while following the same common interface.
- This makes it possible to handle different games through common base-class pointers.
4. Abstraction
- The project uses common abstract classes such as Board, Player, and GameEngine.
- The framework hides implementation details and provides a common structure for all games.
- Each game focuses on its own rules without needing to manage the entire game system.
  🏗️ Project Structure
  The project is organized into separate files for each game.
- BoardGame_Framework – Contains the common game framework and base classes.
- Game Classes – Implement the rules and logic of each game.
- Player Classes – Handle human, random, and AI players.
- GUI Files – Handle the graphical interface using Qt.
- dic.txt – Contains valid three-letter words used in Word Tic-Tac-Toe.
  ▶️ How to Run
1. Clone the repository:
   git clone <repository-url>
2. Open the project using Qt Creator or CLion.
3. Make sure Qt and the required C++ compiler are installed.
4. Configure the project using CMake.
5. Build and run the application.
6. Choose a game from the main menu and start playing!
   👥 Team Members
   Developed by:
- Esraa Ali
- Rana Amr
- Menna talla Khaled
- Menna Hossam
  📚 Course Information
  Course: CS213 – Object Oriented Programming
  Assignment: Assignment 3
  Language: C++
  GUI Framework: Qt
  ⭐ Thank you for checking out our project!