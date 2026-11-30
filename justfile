# build the project
build:
    g++ -std=c++20 -Wall -Wextra -Wpedantic main.cpp -o redis

# remove the old binary
clean:
    rm redis

# run the project
run:
    ./redis
