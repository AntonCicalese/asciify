# asciify
Image to ASCII art converter
### Compile with:
gcc -O2 -Wall -Wextra -I include/ -o asciify asciify.c -lm
### Run with:
./asciify {image-path} {width} {height}

(Remember to consider that characters are tall, so divide the height by about 2~ to keep proportions
