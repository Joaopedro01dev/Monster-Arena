# Monster Arena

A turn-based battle game for the terminal, written in C++ with object-oriented programming. Create your hero and defeat three monsters in a row.

The in-game text is in Portuguese.

## Features

- Create a hero by choosing a name, health and attack power
- Attack or defend on each turn; defending halves the damage of the next hit
- Two types of monsters, each with its own stats and behavior
- Random critical hits, so no two battles are the same

## Getting started

You need **G++** with C++11 support or later.

```bash
git clone https://github.com/Joaopedro01dev/Monster-Arena.git
cd Monster-Arena
g++ -std=c++11 main.cpp Hero.cpp Goblin.cpp Ogre.cpp -o jogo
./jogo
```

If you have Make installed, you can build with `make` instead (`mingw32-make` on MinGW).

On Windows (PowerShell or CMD), run the game with:

```powershell
.\jogo.exe
```

## How to play

1. Enter the hero's name (`NOME`), health (`VIDA`) and attack (`ATAQUE`). For a balanced game, try 130 health and 20 attack.
2. On each turn, type `1` to attack or `2` to defend.
3. Defeat a Goblin, an Ogre and another Goblin to win. Your health is not restored between battles.

| Monster | Health | Attack | Special |
|---|---|---|---|
| Goblin | 40 | 8 | None |
| Ogre | 100 | 20 | 20% chance of dealing 1.5x damage |

Every monster also has a 50% chance of dealing 1.5x damage on each attack. For the Ogre, both bonuses can add up.

## Project structure

```text
Monster-Arena/
├── Creature.h
├── Hero.h / Hero.cpp
├── Goblin.h / Goblin.cpp
├── Ogre.h / Ogre.cpp
├── main.cpp
├── makefile
├── LICENSE
└── README.md
```

`Creature` is an abstract class with the attributes shared by every fighter. `Hero`, `Goblin` and `Ogre` inherit from it and define how each one attacks and takes damage. `main.cpp` runs the battles.

## License

Released under the MIT License. See [LICENSE](LICENSE) for details.
