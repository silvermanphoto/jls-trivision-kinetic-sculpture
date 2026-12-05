#!/usr/bin/env python3
"""Sends one bench command over and over through the bench bridge.

  bench_loop.py <dir> <pause seconds> <command>

Waits for the board to report each move finished before sending the next.
Stops after the current move once a file named loop.stop appears in <dir>,
or at once if the board reports a move stopped or goes quiet for 90 seconds.
"""
import os, sys, time
d, pause, cmd = sys.argv[1], float(sys.argv[2]), sys.argv[3]
logp = os.path.join(d, 'serial.log'); stop = os.path.join(d, 'loop.stop')
n = 0
while not os.path.exists(stop):
    start = os.path.getsize(logp)
    with open(os.path.join(d, 'cmd.fifo'), 'wb', buffering=0) as f:
        f.write(cmd.encode() + b'\n')
    t = time.time(); seen = b''
    while b'finished' not in seen:
        if b'STOPPED' in seen or b'Nothing moved' in seen or time.time() - t > 90:
            print('loop ended after', n, 'moves:', seen[-200:]); sys.exit(1)
        time.sleep(0.2)
        with open(logp, 'rb') as f:
            f.seek(start); seen = f.read()
    n += 1
    time.sleep(pause)
print('loop stopped on request after', n, 'moves')
