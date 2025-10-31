# Survival Shooter - Modular Build System
CXX = c++
CXXFLAGS = -Wall -Wextra -std=c++11 -Iinclude
LIBS = -lraylib -lGL -lm -lpthread -ldl -lrt -lX11

# Source files
SRCS = main.cpp \
       src/Constants.cpp \
       src/Weapon.cpp \
       src/Player.cpp \
       src/Bullet.cpp \
       src/Enemy.cpp \
       src/Boss.cpp \
       src/UpgradeCard.cpp \
       src/MetaProgression.cpp \
       src/TextureManager.cpp \
       src/Tornado.cpp \
       src/Game.cpp \
       src/GameUpdate.cpp \
       src/GameDraw.cpp

# Output executable
TARGET = game

# Default target
all: $(TARGET)

# Build the game
$(TARGET): $(SRCS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $(TARGET) $(LIBS)

# Clean build artifacts
clean:
	rm -f $(TARGET)

# Run the game
run: $(TARGET)
	./$(TARGET)

.PHONY: all clean run
