#!/bin/bash
# lx-w5.sh <level> <CO_N> <K...>: inside c5, who first writes each 8-byte word below C's 256 KiB stack one past the
# lane's deepest (the fourth reading's lx-49.sh method): a break at co_entry, a write watchpoint at
# co_block + 262144 - K, the first frames after the fill's own write.
set -u
export TMPDIR=/s/tmp-lx; mkdir -p /s/ox/w5; cd /s/ox/w5
lv=$1; n=$2; shift 2
b=/s/ox/alt/alt-lane-$lv
for K in "$@"; do
  echo "=== $lv K $K"
  CO_N=$n timeout -k 5 120 lldb --batch -o "settings set target.disable-aslr false" \
    -o "process handle SIGURG SIGUSR1 SIGUSR2 SIGALRM SIGSEGV SIGBUS -s false -p true -n false" \
    -o "br set -n co_entry" -o run -o "watchpoint set expression -w write -s 8 -- (char *)co_block + 262144 - $K" \
    -o "br delete 1" -o continue -o "bt 4" -o continue -o "bt 4" $b 2>&1 | grep -E "Watchpoint [0-9]+ hit|old value|new value|frame #[0-3]|exited with status|panic:" | cut -c1-200 | head -14
done
echo W5-DONE
