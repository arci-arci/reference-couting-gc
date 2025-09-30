if [ ! -d "./build" ]; then
  mkdir "./build"
fi

gcc $(find ! -name "main.c" -name "*.c" | column) -o ./build/test && ./build/test