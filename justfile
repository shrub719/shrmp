build:
    gcc -Wall ./src/*.c ./src/include/*.c \
        -L./src/lib \
        -lminiaudio -ldl -lpthread -lm \
        -o shrmp

run:
    ./shrmp

[default]
test: build run

