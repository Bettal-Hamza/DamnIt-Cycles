# DamnIt-Cycles

A bullet-heaven roguelite shooter inspired by Vampire Survivors and Hades. Fight endless waves of enemies, collect upgrades, and survive as long as you can in a vast open world.

## Features

- **Roguelite Progression**: Permanent upgrades between runs using collected souls
- **Meta-Progression System**: 12 different permanent upgrades including damage, health, speed, luck, armor, and regeneration
- **Dynamic Combat**: Multiple weapon types with auto-aim and various firing patterns
- **Boss Fights**: Three epic multi-phase boss encounters at 5, 10, and 15-minute marks
- **God Abilities**: Special abilities inspired by Greek gods (Zeus, Ares, Artemis, Demeter)
- **Enemy Variety**: 7 different enemy types with unique behaviors including shooters, splitters, healers, and teleporters
- **Open World**: Explore an expansive 8000x6000 world with smooth camera following
- **Upgrade System**: Choose from 17 normal and 8 epic upgrade cards per level-up
- **Smart Spawning**: Dynamic enemy waves that scale with game time and difficulty

## Requirements

- Linux (tested on Ubuntu/Debian-based systems)
- raylib library
- C++11 compatible compiler
- OpenGL support

## Installation

### Install Dependencies

```bash
# Ubuntu/Debian
sudo apt-get install libc6-dev libgl1-mesa-dev libx11-dev

# Install raylib (if not already installed)
sudo apt-get install libraylib-dev
```

### Build

```bash
make
```

### Run

```bash
./game
```

## Controls

- **WASD** - Movement
- **Mouse** - Aim (weapons auto-fire)
- **Space** - Dash (provides brief invulnerability)
- **J** - Cast God Ability (unlocked at level 3)
- **K** - Call God Ability (unlocked at level 5)
- **ESC** - Pause/Menu
- **F** - Toggle fullscreen

### Debug/Cheat Keys (for testing)
- **L** - Level up
- **I** - Toggle invincibility
- **B** - Spawn boss
- **H** - Heal to full

## Gameplay

Survive for 15 minutes while fighting increasingly difficult waves of enemies. Collect experience orbs to level up and choose upgrade cards to enhance your abilities. Defeat three challenging bosses along the way. When you die, spend collected souls on permanent upgrades that carry over to your next run.

## Project Structure

```
DamnIt-Cycles/
├── include/           # Header files
├── src/              # Source files
├── sounds/           # Audio files
├── textures/         # Game textures
├── gameTextures/     # Additional textures
├── Makefile          # Build configuration
└── main.cpp          # Entry point
```

## Save System

The game automatically saves:
- **save.dat** - Meta-progression data (permanent upgrades)
- **highscores.dat** - Best survival time, kills, level, and total runs

## Building from Source

```bash
# Clone the repository
git clone https://github.com/Bettal-Hamza/DamnIt-Cycles.git
cd DamnIt-Cycles

# Build
make

# Run
./game
```

## Cleanup

```bash
make clean
```

## License

This project is open source. Feel free to use, modify, and distribute.

## Credits

Built with raylib - A simple and easy-to-use library to enjoy videogames programming.
