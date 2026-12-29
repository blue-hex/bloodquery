# macOS window startup and idle memory

[BloodQuery v0.1.1](https://github.com/blue-hex/bloodquery/releases/tag/v0.1.1) on an Apple M5 with 24 GiB of memory, macOS 27.2.1 (26B131), arm64. The signed app opened its built-in SQLite demo. We discarded one warm-up and recorded 11 consecutive runs.

| Measurement | Median | Minimum | Maximum |
| --- | ---: | ---: | ---: |
| Time to visible window | 210.47 ms | 165.52 ms | 231.32 ms |
| Resident set size after two seconds | 107.17 MiB | 88.25 MiB | 108.31 MiB |

[Raw samples](macos-m5.csv) · [Swift harness](../../scripts/benchmark-macos.swift)

The clock starts immediately before launching the executable directly. It stops when the macOS window list first reports an on-screen, layer-zero window over 400 points wide for that process. The harness polls with a 2 ms sleep. The interval includes process creation and polling overhead. It excludes Finder launch and first-download security checks. A visible window can precede painted content or input readiness.

Two seconds later, the harness samples the main process's resident bytes using `proc_pidinfo`, divides by 1,048,576 and terminates that instance. RSS includes shared pages. It does not measure peak usage, GPU allocations separately or remote driver processes. Results depend on system load and caching. Other platforms and databases need their own measurements.

## Reproduce

On a logged-in Apple Silicon Mac with Xcode Command Line Tools, run from the repository root in a visible desktop session. Leave the windows untouched. The harness opens and closes 12 instances sequentially.

```sh
(
  set -eu
  work=$(mktemp -d)
  curl -fL https://github.com/blue-hex/bloodquery/releases/download/v0.1.1/BloodQuery-0.1.1-macOS-arm64-notarized.zip -o "$work/app.zip"
  echo "2409d684be383f94ca2a2ccfe12cdd51a8a0b1517964ce8850680a80bda829a9  $work/app.zip" | shasum -a 256 -c -
  ditto -xk "$work/app.zip" "$work"
  swift scripts/benchmark-macos.swift "$work/BloodQuery.app" > "$work/runs.csv"
  cat "$work/runs.csv"
  for column in 2 3; do
    tail -n +2 "$work/runs.csv" | cut -d, -f"$column" | sort -n | sed -n '6p'
  done
)
```

The last two lines give the median window time in milliseconds and median RSS in MiB.
