#!/bin/bash
# lx-49.sh: inside c4, who writes each 8-byte word of the 120 bytes below C's stack the lane's told stop leaves at
# --sanitize -O0 (alt, CO_N=1000): one lldb session a word, a break at the header's co_entry (the canary's fill done),
# a write watchpoint at co_block + 262144 - K, its first hit's frames (the critic's method of the 368 bytes).
set -u
export TMPDIR=/s/tmp-lx; mkdir -p /s/ox/w49; cd /s/ox/w49
b=/s/ox/alt/alt-lane-sO0
for K in 8 16 24 32 40 48 56 64 72 80 88 96 104 112 120; do
  echo "=== K $K"
  CO_N=1000 timeout -k 5 120 lldb --batch -o "settings set target.disable-aslr false" \
    -o "process handle SIGURG SIGUSR1 SIGUSR2 SIGALRM SIGSEGV SIGBUS -s false -p true -n false" \
    -o "br set -n co_entry" -o run -o "watchpoint set expression -w write -s 8 -- (char *)co_block + 262144 - $K" \
    -o "br delete 1" -o continue -o "bt 6" $b 2>&1 | grep -E "Watchpoint [0-9]+ hit|old value|new value|frame #[0-5]|exited with status|panic:" | cut -c1-220 | head -12
done
echo W49-DONE
