# runs a command with a terminal as stderr (and stdout), so that isatty(2) is true; its output goes to stdout
import os, pty, sys
pid, fd = pty.fork()
if pid == 0:
    os.execv(sys.argv[1], sys.argv[1:])
while True:
    try:
        b = os.read(fd, 4096)
    except OSError:
        break
    if not b:
        break
    os.write(1, b)
sys.exit(os.waitstatus_to_exitcode(os.waitpid(pid, 0)[1]))
