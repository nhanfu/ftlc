for i in 1 2 3; do prog p$i.c n$i 0; done
t run p1.c
x=$(ls "$W/cache/run" | grep -v lock)
# a locked executable is not evicted
cat > hold.py <<'END'
import fcntl, sys, time
f = open(sys.argv[1], "r+")
fcntl.lockf(f, fcntl.LOCK_EX)
open(sys.argv[2], "w").close()
time.sleep(float(sys.argv[3]))
END
hold() { rm -f held; python3 -I hold.py "$1" held "$2" & while [ ! -e held ]; do sleep 0.05; done; }
hold "$W/cache/run/$x.lock" 1.5
FTLC_RUN_CACHE_MAX=1; export FTLC_RUN_CACHE_MAX
t run p2.c; runs
# a run waits for the lock of its own executable
s=$(date +%s%N); t run p1.c; e=$(date +%s%N); [ $((e - s)) -gt 300000000 ] && note waited
wait
t run p3.c; runs
rm -f held hold.py
# many at once
FTLC_RUN_CACHE_MAX=2
for i in 1 2 3 4 5 6 7 8 9 10 11 12; do
  "$F" run p$((i % 3 + 1)).c $((i % 3)) > c$i 2>&1 &
done
wait
note "$(cat c? c??)"; rm -f c? c??
# which executables stay depends on the order in which the runs end
rm -rf "$W/cache/run" "$W/cache/stats"
