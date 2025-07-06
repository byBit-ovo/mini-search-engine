test:test.cpp
	g++ $^ -o $@ -std=c++17 -lboost_system -lboost_filesystem \
	-I/opt/homebrew/include/ -L/opt/homebrew/opt/boost/lib

PHONY:clean
clean:
	rm test