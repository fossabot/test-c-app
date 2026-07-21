# invreport
[![FOSSA Status](https://app.fossa.com/api/projects/git%2Bgithub.com%2Frobszumski%2Ftest-c-app.svg?type=shield)](https://app.fossa.com/projects/git%2Bgithub.com%2Frobszumski%2Ftest-c-app?ref=badge_shield)


A tiny C++17 CLI app that generates an inventory value report from a JSON
file. Exists mainly as a test fixture for scanning **vendored C++
dependencies**, some of which are intentionally out of date.

## Vendored dependencies

All third-party code lives under `vendor/`, copied verbatim from upstream
release tags (headers retain their original version macros and license text).
There is no package manager manifest — that's the point.

| Library | Vendored version | Released | Latest (Jul 2026) | Status |
|---|---|---|---|---|
| [nlohmann/json](https://github.com/nlohmann/json) | 3.7.3 | Nov 2019 | 3.12.x | **~6 years out of date** |
| [fmt](https://github.com/fmtlib/fmt) | 6.1.2 | Dec 2019 | 11.x | **~6 years out of date** |
| [cxxopts](https://github.com/jarro2783/cxxopts) | 3.3.1 | Jan 2025 | 3.3.x | current |

Each library is used for real work:

- **nlohmann/json** parses `data/inventory.json` and surfaces parse errors
- **fmt** (header-only mode) renders the aligned table and all output
- **cxxopts** parses the CLI flags below

## Build and run

Requires a C++17 compiler; no CMake, no network access.

```sh
make
./invreport                    # full report
./invreport --sort             # sort by total value, descending
./invreport --min-value 3000   # hide items worth less than $3000
./invreport -f other.json      # use a different inventory file
```

Expect a `char_traits<fmt::char8_t>` deprecation warning from modern
clang when compiling — a genuine side effect of the stale fmt 6.1.2.


## License
[![FOSSA Status](https://app.fossa.com/api/projects/git%2Bgithub.com%2Frobszumski%2Ftest-c-app.svg?type=large)](https://app.fossa.com/projects/git%2Bgithub.com%2Frobszumski%2Ftest-c-app?ref=badge_large)