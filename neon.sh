echo "Compiling NEON test"
clang++ -O2 -arch arm64 -std=c++23 -o neon-test neon-test.cpp
echo "Compilation finished"
echo "Executing NEON test"
./neon-test
echo "NEON test finished"