if [ ! -d "./build" ]; then
  mkdir "./build"
fi

gcc $(find ! -name "test.c" ! -name "munit.c" -name "*.c" | column) -o ./build/main && ./build/main