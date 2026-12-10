CXX      = g++
CXXFLAGS = -std=c++11 -O2 -Wall -Wextra
TARGET   = rasterizer
SRCS     = main.cpp Math.cpp Parser.cpp Transforms.cpp Culling.cpp \
           FrameBuffer.cpp Clipping.cpp Raster.cpp PPM.cpp
OBJS     = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -MMD -MP -c $< -o $@

-include $(OBJS:.o=.d)

clean:
	rm -f $(OBJS) $(OBJS:.o=.d) $(TARGET) *.ppm

.PHONY: all clean
