build:
    gcc -Wall ./src/*.c ./src/include/*.c \
        -L./src/lib \
        -lminiaudio -ldl -lpthread -lm \
        -lncurses \
        -o ./out/shrmp

run:
    ./out/shrmp

[default]
test: build run

