# stress test : gen.cpp (takes the seed as argv[1]), brute.cpp, sol.cpp, then "bash checker.sh"
set -e
g++ -std=c++17 -O2 gen.cpp -o gen
g++ -std=c++17 -O2 brute.cpp -o brute
g++ -std=c++17 -O2 sol.cpp -o sol
for((i = 1; ; ++i)); do
    ./gen $i > in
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
