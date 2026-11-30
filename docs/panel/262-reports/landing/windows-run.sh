# Lane land262 on the Windows box: n4 and pt timer, the registered programs first (built to see whether they build),
# then the Windows twins (the same .hero, a header with Windows' own thread and timer), three runs, plain and --sanitize.
cd /c/w/lane-land262 || exit 1
H=./heroes.exe
W=/c/w/lane-land262-win262
O=/c/w/lane-land262-logs/win262
mkdir -p $O
$H --version
for d in orig twin; do
  if [ $d = orig ]; then src=$W/orig; else src=$W; fi
  for p in n4 pt; do
    for m in plain sanitize; do
      f=; [ $m = sanitize ] && f=--sanitize
      b=$O/bin-$d-$p-$m.exe
      if ! $H build $src/$p.hero $f -o $b > $O/build-$d-$p-$m.txt 2>&1; then
        echo "$d $p $m: BUILD FAILED: $(grep -m2 -E 'error|fatal' $O/build-$d-$p-$m.txt | cut -c1-200 | tr '\n' '|')"
        continue
      fi
      for r in 1 2 3; do
        o=$O/out-$d-$p-$m-$r.txt
        if [ $p = pt ]; then P262_PT=timer timeout 60 $b > $o 2>&1; else timeout 60 $b > $o 2>&1; fi
        e=$?
        echo "$d $p $m $r exit $e: $(grep -v '^ *$' $o | head -3 | cut -c1-200 | tr '\n' '|')"
      done
    done
  done
done
# the control: pt inline on the twin
P262_PT=inline timeout 60 $O/bin-twin-pt-plain.exe > $O/out-twin-pt-inline.txt 2>&1; echo "twin pt plain inline exit $?: $(head -2 $O/out-twin-pt-inline.txt | tr '\n' '|')"
echo WIN262-DONE
