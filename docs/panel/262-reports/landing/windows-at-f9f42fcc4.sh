# Lane land262 on the box, second run: the compiler built at f9f42fcc4 (main merged into the lane), then n4's and
# pt timer's Windows twins and the library-thread golden, three runs each, plain and --sanitize.
cd /c/w/lane-land262 || exit 1
L=/c/w/lane-land262-logs/win2
mkdir -p $L
{
  date
  clang -I runtime seed/heroes.c runtime/runtime.c -Wl,/STACK:67108864 -o heroes-from-seed.exe && echo seed-ok
  ./heroes-from-seed.exe build selfhost/main.hero -o heroes.exe && echo stage2-ok
  ./heroes.exe --version
  date
} > $L/build.log 2>&1
W=/c/w/lane-land262-win262
G=/c/w/lane-land262-g258/a-callback-a-librarys-own-worker-thread-calls-is-refused
for p in $W/n4 $W/pt $G; do
  n=$(basename $p)
  for m in plain sanitize; do
    f=; [ $m = sanitize ] && f=--sanitize
    if ! ./heroes.exe build $p.hero $f -o $L/bin-$n-$m.exe > $L/build-$n-$m.txt 2>&1; then echo "$n $m: BUILD FAILED $(head -2 $L/build-$n-$m.txt | tr '\n' '|')"; continue; fi
    for r in 1 2 3; do
      if [ $n = pt ]; then P262_PT=timer timeout 60 $L/bin-$n-$m.exe > $L/out-$n-$m-$r.txt 2>&1; else timeout 60 $L/bin-$n-$m.exe > $L/out-$n-$m-$r.txt 2>&1; fi
      echo "$n $m $r exit $?: $(grep -v '^ *$' $L/out-$n-$m-$r.txt | head -2 | cut -c1-170 | tr '\n' '|')"
    done
  done
done > $L/runs.txt 2>&1
echo WIN2-DONE >> $L/runs.txt
