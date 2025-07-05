test:test.cpp
	g++ $^ -o $@ -std=c++17 -lboost_system -lboost_filesystem
PHONY:clean
clean:
	rm test