# Build and Usage

## Requirements

- GCC (GNU Compiler Collection)
- GNU Make
- A Linux or other Unix-like environment with the `time` command

## Build

Compile the project using the default settings:

```bash
make -f Makefile_radix_sort_idx_test
```

This builds the project and creates the executable. Object files are placed in the `build/` directory, if configured that way in the Makefile.

## Run Tests

Run the test program with the default parameters (`SIZE=10` and `RUNS=10`):

```bash
make -f Makefile_radix_sort_idx_test run
```

The test program is executed with time measurement.

### Custom Parameters

You can override the default parameters by passing `SIZE` and `RUNS` to `make`.

**1. Array with 100 elements, 50 runs:**

```bash
make -f Makefile_radix_sort_idx_test run SIZE=100 RUNS=50
```

**2. Array with 1,000 elements, 5 runs:**

```bash
make -f Makefile_radix_sort_idx_test run SIZE=1000 RUNS=5
```

- `SIZE` — number of elements in the test array.
- `RUNS` — number of test runs.

## Clean Build

To remove previously generated build files and rebuild the project from scratch:

```bash
make -f Makefile_radix_sort_idx_test clean
make -f Makefile_radix_sort_idx_test
```

## Clean

Remove generated build files without rebuilding:

```bash
make -f Makefile_radix_sort_idx_test clean
```

This removes generated object files and the executable. Source files are not deleted.
