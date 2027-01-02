# instrument_profile

FTLC's `instrument_profile` (`src/ir/profile.cpp`), for `-fprofile-generate[=PATH]`.

The driver runs it on the lowered IR, ahead of the optimizer: every block of every function gets a 64-bit counter, and
every function entry calls `__rux_prof_enter` with the unit's counters. The runtime (`rux/ccdriver/rt/profile.c`,
linked when an object calls it) writes the counts at exit, added to what the file already holds, to `FTLC_PROFILE`, the
`=PATH` given, or `EXECUTABLE.ftlprof`.

Differences from FTLC: the file is one `FTLPROF1 rux HASH FUNCTIONS COUNTERS` block per translation unit, without the
function names; counts of threads that run at once may be lost (FTLC counts per thread). `-fprofile-use` is accepted
and changes nothing: no pass of the port reads counts yet.

`check.sh` builds two units with the option and reads the profile back.
