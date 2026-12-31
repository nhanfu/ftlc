# ccupgrade: `ftlc upgrade` as a standalone Rux program

`ccupgrade.rux` ports `src/driver/upgrade.cpp` of FTLC 0.5.5, with `src/driver/semver.h` (from `rux/ccsemver`) and
`src/support/sha256.h` (from `rux/cchash`). `ccupgrade ARGS` does what `ftlc upgrade ARGS` does on x86-64 Linux: it
reads the newest version from `latest.txt`, finds the SHA-256 of the program for this host in `checksums.txt`,
downloads the program next to itself with `curl` or `wget`, checks it and renames it over its own executable
(`/proc/self/exe`). Messages, colors, exit status, the command line and state of the tool, and the files left are the
same. Because the program replaces itself, run it only on a copy.

## Build and test

```sh
export RUL_LANG=/path/to/rul-lang
"$RUL_LANG"/rux/build/ruxc rux/ccupgrade/ccupgrade.rux /tmp/ccupgrade
FTLC=/path/to/ftlc-0.5.5 sh rux/ccupgrade/check.sh        # FUZZ=200 SEED=1 VERBOSE=1 SHOW=1 are optional
```

`ruxc` proves the program. `check.sh` runs each file of `tests/cases` for the reference and for the port at the same
path, with `tests/fake-tool.sh` as the only `curl` or `wget` on `PATH` (no network), and compares exit status, stdout,
stderr, the tool's arguments, signal state and file descriptors, and the names, modes and contents of the files left.
Then it does so for random versions and checksum lists (`tests/gen.py`), 10 to a case. It needs `python3`; the cases
that need a mount namespace (a read-only directory, a busy file) are skipped where `unshare -m` is refused, that is
without root.

## How it differs from the C++ inside

- Rux cannot give C a pointer to one of its functions, so there is no signal handler. SIGINT and SIGTERM are blocked
  and taken with `sigtimedwait` while the tool runs, while its output is read, during the hash and before the rename.
  Then the port does what `on_signal` does: it kills the tool, removes the temporary file and dies by the signal. The
  tool gets the caller's own signal mask, as in FTLC.
- The download is hashed in pieces of 64 KiB and is not kept in memory.
- A path of 4096 bytes or more is not given to the kernel; the port acts on the ENAMETOOLONG it would get.

## Not here

- Other hosts: the target is fixed to `x64-linux`, so the "experimental" lines of FTLC on other systems, and the
  messages of the WebAssembly and Windows builds, which have no upgrade, are left out.
- `@file` arguments: `ftlc` expands them for every command in `src/driver/main.cpp`, before `upgrade` sees them. Here
  `@file` is an ordinary (bad) argument.
- The version is the constant `NOW`, FTLC's `src/version.h`.

## FTLC behaviour found on the way

- `on_signal` waits for the child itself. FTLC runs the command in a second thread (`run_with_large_stack`), so that
  thread's `waitpid` can fail with ECHILD, which `run_child` takes for exit status 0. The second thread then goes on
  and sometimes writes a false message (`... is not a version`, `cannot write the download of ... (a full disk?)`)
  before the signal ends the program. The port writes nothing; `check.sh` does not compare what FTLC wrote in a run
  that ended by SIGINT or SIGTERM.
- For the same reason, when the caller ignores SIGCHLD every tool failure counts as success, and a missing release is
  reported as `... is not a version`. The port does the same (case `sigchld_ignored_failure`).
