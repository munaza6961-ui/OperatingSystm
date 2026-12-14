# Disk Scheduling

The simulator accepts a head latency rate in milliseconds per cylinder. It estimates
total seek time as total head movement multiplied by this rate, and reports the
average seek time per request. This linear estimate models seek time only; it does
not include rotational latency or data transfer time.
