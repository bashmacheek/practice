CXXFLAGS += -Wall -Wextra -Wpedantic -std=c++14
SRCS := $(wildcard *.cpp)
OBJS := $(SRCS:.cpp=.o)
DEPS := $(OBJS:.o=.d)

.PHONY: all run clean example
all: paint

paint: $(OBJS)
	$(CXX) $(LDFLAGS) $^ $(LDLIBS) -o $@

%.o: %.cpp
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) -MMD -MP -c $< -o $@

run: paint
	@./paint

example:
	@echo $(SRCS)
	@echo $(OBJS)

clean:
	$(RM) paint $(OBJS) $(DEPS)

-include $(DEPS)