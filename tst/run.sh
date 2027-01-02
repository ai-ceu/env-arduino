#!/bin/sh
# Runs the examples in the simulator: tst/<name>.txt is the expected output.
# Requires libsimavr-dev and libelf-dev.
cd "$(dirname "$0")/.." || exit 1
mkdir -p build
${CC:-cc} tst/sim.c -o build/sim -lsimavr -lelf 2> build/sim.log || { cat build/sim.log; exit 1; }
bad=0
for t in tst/*.txt; do
    name=$(basename "$t" .txt)
    rm -f "build/$name" "build/$name.hex" "build/$name.out"
    make -s LANG_DIR="$LANG_DIR" SRC="$(ls exs/*/"$name".ceu)" > build/log 2>&1 || cat build/log
    ./build/sim "build/$name" 2100 2> /dev/null | grep '^[0-9c]' > "build/$name.out"
    if cmp -s "$t" "build/$name.out"; then
        echo "ok   $name : $(avr-size "build/$name" | awk 'NR==2 {print "ROM " $1+$2 ", RAM " $2+$3}')"
    else
        echo "FAIL $name"; diff "$t" "build/$name.out"; bad=1
    fi
done
exit $bad
