#!/usr/bin/python3
"""Record how the Sunshine log wrapper ends, even when it dies by signal.

The wrapper (log-sunshine.zsh) can only describe its own exit when its traps
run.  A SIGKILL, or a kill aimed at the whole process group, leaves no trace.
This process is the wrapper's parent: it lives in its own session, spawns the
wrapper in a *separate* session, and waits for it.  Whoever ends the wrapper --
exit code, TERM, or SIGKILL -- the wait status is written to the shared log
before this process exits.

Usage: supervise-sunshine.py LOG -- COMMAND [ARG ...]
"""

import os
import signal
import subprocess
import sys
import time


def log_line(path, message):
    stamp = time.strftime('%Y-%m-%dT%H:%M:%S%z')
    try:
        with open(path, 'a', encoding='utf-8', errors='replace') as handle:
            handle.write(f'[{stamp}] Sunshine supervisor: {message}\n')
    except OSError:
        pass


def listeners():
    try:
        out = subprocess.run(
            ['/usr/sbin/lsof', '-nP', '-iTCP:47989', '-sTCP:LISTEN', '-t'],
            capture_output=True, text=True, timeout=5).stdout
    except (OSError, subprocess.SubprocessError):
        return []
    return [pid for pid in out.split() if pid.isdigit()]


def main():
    if len(sys.argv) < 3 or sys.argv[2] != '--':
        print('usage: supervise-sunshine.py LOG -- COMMAND [ARG ...]', file=sys.stderr)
        return 64
    log = sys.argv[1]
    command = sys.argv[3:]
    if not command:
        print('usage: supervise-sunshine.py LOG -- COMMAND [ARG ...]', file=sys.stderr)
        return 64

    child = subprocess.Popen(
        command,
        start_new_session=True,
        stdin=subprocess.DEVNULL,
        stdout=subprocess.DEVNULL,
        stderr=subprocess.DEVNULL,
    )

    pidfile = log + '.supervisor.pid'
    try:
        with open(pidfile, 'w', encoding='utf-8') as handle:
            handle.write(f'{os.getpid()}\n')
    except OSError:
        pass
    log_line(log, f'supervisor started pid={os.getpid()} child={child.pid}')

    def forward(signum, _frame):
        name = signal.Signals(signum).name
        if child.poll() is not None:
            log_line(log, f'supervisor received {name} after child ended (pid {os.getpid()})')
            return
        log_line(log, f'supervisor received {name} (pid {os.getpid()})')
        try:
            os.killpg(child.pid, signum)
        except OSError:
            pass

    for signum in (signal.SIGTERM, signal.SIGINT, signal.SIGHUP):
        signal.signal(signum, forward)

    code = child.wait()
    if code < 0:
        log_line(log, f'child {child.pid} exited signal={-code} status={code}')
    else:
        log_line(log, f'child {child.pid} exited code={code} status={code}')

    remaining = listeners()
    if remaining:
        log_line(log, f'child ended but Sunshine still listening: pid={",".join(remaining)}')

    try:
        os.unlink(pidfile)
    except OSError:
        pass
    return 0


if __name__ == '__main__':
    sys.exit(main())
