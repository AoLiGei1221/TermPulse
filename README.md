# TermPulse

TermPulse is a Linux terminal monitor written in C. It samples CPU and memory
usage, lists active user sessions, and draws text-based graphs with `--graphics`.

## Build and run

Run these commands from the project root on Linux with GCC and GNU Make installed.

```sh
make
./build/termpulse --graphics --samples=10 --tdelay=1
```

This collects 10 samples, one second apart. Run `make clean` to remove the
entire `build/` directory.

## Project layout

| Path | Contents |
| --- | --- |
| `src/` | C sources for sampling, terminal output, and signal handling |
| `include/` | Shared types and function declarations |
| `docs/` | [Original CSCB09 A3 documentation](docs/README.pdf) |
| `tests/fixtures/` | [Sample output from a sequential run](tests/fixtures/test_case_200_3_seq.txt) |
| `build/` | Generated executable, object files, and dependency files (ignored by Git) |
