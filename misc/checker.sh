# stress test : gen.cpp, brute.cpp, sol.cpp
# run with "bash checker.sh"
set -e
g++ -std=c++17 -O2 gen.cpp -o gen
g++ -std=c++17 -O2 brute.cpp -o brute
g++ -std=c++17 -O2 sol.cpp -o sol
for((i = 1; ; ++i)); do
    ./gen > in
    ./sol < in > out
    ./brute < in > ans
    diff -Z out ans > /dev/null || break
    echo "passed: " $i
done
echo "WA on:"
cat in
echo "sol:"
cat out
echo "brute:"
cat ans
