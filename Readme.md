# Rock Paper Scissors Game (C++)

## Overview

This is a console-based **Rock Paper Scissors** game developed in C++ using Object-Oriented Programming principles. The player competes against a computer-controlled bot across multiple rounds, with score tracking, win streak notifications, and detailed match statistics.

---

## Features

### Multiple Round Matches

* User can choose any positive number of rounds.
* Supports full match gameplay instead of a single round.

### Intelligent Input Validation

* Validates user moves.
* Prevents invalid round counts.
* Handles incorrect menu inputs gracefully.

### Random Bot Moves

The bot randomly selects one of:

* Rock
* Paper
* Scissors

### Live Scoreboard

After every round, the game displays:

* Total rounds played
* Player wins
* Bot wins
* Ties

### Win Streak Tracking

Special messages are displayed when the player achieves:

* 3 consecutive wins
* 5 consecutive wins
* More than 5 consecutive wins

### Final Match Result

At the end of the match, the game announces:

* Player Victory
* Bot Victory
* Match Tie

### Replay Option

Players can start a new match without restarting the program.

---

## Object-Oriented Design

### BaseGame (Abstract Class)

Provides a common interface for games.

```cpp
virtual void run() = 0;
```

Features:

* Pure virtual function
* Virtual destructor
* Utility functions for formatting output

---

### GameStats Class

Responsible for maintaining match statistics.

Tracks:

* Wins
* Losses
* Ties
* Total rounds played

Functions:

* addWin()
* addLoss()
* addTie()
* displayScoreboard()
* displayFinalVerdict()

---

### RPSGame Class

Derived from BaseGame.

Handles:

* User input
* Bot move generation
* Round resolution
* Match management
* Win streak tracking

---

## Rules of the Game

| Player Move | Bot Move  | Result |
| ----------- | --------- | ------ |
| Rock        | Scissors  | Win    |
| Rock        | Paper     | Loss   |
| Paper       | Rock      | Win    |
| Paper       | Scissors  | Loss   |
| Scissors    | Paper     | Win    |
| Scissors    | Rock      | Loss   |
| Same Move   | Same Move | Tie    |

---

## Technologies Used

* C++
* Object-Oriented Programming (OOP)
* Random Number Generation (`rand()`)
* Input Validation
* Console UI Formatting (`iomanip`)

---

## Sample Gameplay

```text
============================================
         ROCK PAPER SCISSORS
============================================

Best of how many rounds? : 3

--- Round 1 of 3 ---
Your move [rock / paper / scissors] : rock

You    : rock
Bot    : scissors

>> Congratulations! You WIN this round!

============================================
              SCOREBOARD
============================================
Rounds Played : 1
Your Wins     : 1
Bot Wins      : 0
Ties          : 0
============================================
```

---

## Future Improvements

* Difficulty Levels
* Rock-Paper-Scissors-Lizard-Spock Mode
* Save Match History to File
* Player Profiles
* Leaderboard System
* Multiplayer Mode
