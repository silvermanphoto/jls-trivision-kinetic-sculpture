#!/usr/bin/env python3
"""Keeps the Mega's serial port open so commands can be sent without restarting the board.

  bench_bridge.py serve <port> <dir>     hold the port; log output to <dir>/serial.log
  bench_bridge.py send <dir> <seconds> <command>   send one line, print what came back

Opening the port restarts the Mega, so "serve" opens it once and stays up.
"""
import os, select, sys, termios, time

def serve(port, d):
    fifo = os.path.join(d, 'cmd.fifo')
    if not os.path.exists(fifo):
        os.mkfifo(fifo)
    fd = os.open(port, os.O_RDWR | os.O_NOCTTY | os.O_NONBLOCK)
    a = termios.tcgetattr(fd)
    a[0] = 0; a[1] = 0; a[3] = 0
    a[2] = termios.CS8 | termios.CREAD | termios.CLOCAL | termios.HUPCL
    a[4] = a[5] = termios.B115200
    termios.tcsetattr(fd, termios.TCSANOW, a)
    ff = os.open(fifo, os.O_RDWR | os.O_NONBLOCK)
    log = open(os.path.join(d, 'serial.log'), 'ab', buffering=0)
    while True:
        r, _, _ = select.select([fd, ff], [], [], 1.0)
        if fd in r:
            log.write(os.read(fd, 4096))
        if ff in r:
            os.write(fd, os.read(ff, 4096))

def send(d, seconds, command):
    logp = os.path.join(d, 'serial.log')
    start = os.path.getsize(logp)
    with open(os.path.join(d, 'cmd.fifo'), 'wb', buffering=0) as f:
        f.write(command.encode() + b'\n')
    time.sleep(float(seconds))
    with open(logp, 'rb') as f:
        f.seek(start)
        sys.stdout.write(f.read().decode('utf-8', 'replace'))

if __name__ == '__main__':
    if sys.argv[1] == 'serve':
        serve(sys.argv[2], sys.argv[3])
    else:
        send(sys.argv[2], sys.argv[3], sys.argv[4])
