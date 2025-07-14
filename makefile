.PHONY:all clean
all:test server
SERVER = server
TEST = test

$(SERVER):server.cpp
	g++ $^ -o $@ -std=c++20 -I/opt/homebrew/include/ -I/opt/homebrew/opt/jsoncpp/include \
	-L/opt/homebrew/opt/boost/lib -L/opt/homebrew/opt/jsoncpp/lib \
	-lboost_system -lboost_filesystem -ljsoncpp 
$(TEST):test.cpp
	g++ $^ -o $@ -std=c++20 -lboost_system -lboost_filesystem -I/opt/homebrew/include/  -L/opt/homebrew/opt/boost/lib 
	
clean:
	rm $(SERVER) $(TEST)