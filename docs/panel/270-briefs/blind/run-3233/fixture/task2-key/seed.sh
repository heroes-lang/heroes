set -eu
grep PRETTY_NAME /etc/os-release
apt-get update -qq
DEBIAN_FRONTEND=noninteractive apt-get install -y -qq --no-install-recommends clang > /tmp/i.log 2>&1
clang --version | head -1
mkdir -p /opt/heroes/bin /opt/heroes/share/heroes
cp -r /src/runtime /opt/heroes/share/heroes/runtime
cd /src
clang -c -I runtime today.c -o /tmp/today.o &
clang -c -I runtime runtime/runtime.c -o /tmp/runtime.o
for m in tls stream stream_net sys net time; do [ -f runtime/platform/hero_$m.c ] && clang -c -I runtime -I runtime/platform runtime/platform/hero_$m.c -o /tmp/hero_$m.o; done
wait
clang /tmp/*.o -lm -lpthread -ldl -o /opt/heroes/bin/heroes 2>&1 | grep -o 'undefined.*' | sort -u | head -20
/opt/heroes/bin/heroes --version
