# $1 the lines a reader would write there, $2 the index
export PATH=/opt/heroes/bin:$PATH
if [ -n "$1" ]; then sh -c "$1" > /tmp/l.log 2>&1; echo "lines exit=$?"; else echo "no lines"; fi
for p in curl git; do command -v $p > /dev/null && echo "$p present" || echo "$p absent"; done
ls /etc/ssl/certs/ca-certificates.crt 2>&1
cp -r /app-src /app; cd /app
heroes add json --index "$2"; a=$?; echo "add exit=$a"
[ $a = 0 ] || exit $a
heroes build main.hero -o main; b=$?; echo "build exit=$b"
[ $b = 0 ] || exit $b
./main; echo "main exit=$?"
