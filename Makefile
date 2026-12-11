CXX = g++ 

CXXFLAGS := $(shell sdl2-config --cflags) $(shell pkg-config --cflags SDL2_image SDL2_mixer) -Iinclude -Wall -Wextra -ggdb3 --std=c++17
LDFLAGS := $(shell sdl2-config --libs) $(shell pkg-config --libs SDL2_image SDL2_mixer) -lSDL2_gfx -lSDL2 -lGL -lGLU -ldl -lm

SRCS := window.cpp

OBJS := $(SRCS:.cpp=.o)
EXEC := window

all: $(EXEC)

$(EXEC): $(OBJS)
	$(CXX) -o $@ $(OBJS) $(LDFLAGS)

%.o: %.cpp
	$(CXX) -c $< -o $@ $(CXXFLAGS)

src/gl.o: src/gl.c
	$(CXX) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(EXEC) $(OBJS)

.PHONY: all clean
