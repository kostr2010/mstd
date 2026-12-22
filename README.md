# MSTD

My implementation of some of the common data structures / utils / algorithms.

## Build

### Setup

```bash
git submodule update --init --remote --recursive
```

### Prerequisites

- C compiler that supports `-std=c11`
- `make` version `4.3` or newer (older versions were not tested)

### Build parameters

Described in the `cbuild/build-params` folder. Each file describes separate parameter that current build will recognise. E.g. `cbuild/build-params/PARAM.mk` describes parameter `PARAM` that can be configured and it's allowed values. Values for each param can be specified in the `build.config` file in the root of the repo.

### Toolchain

Described in the `cbuild/build-tools` folder. Each file describes separate build tool. E.g. `cbuild/build-tools/TOOL.mk` describes tool `TOOL` that can be configured and it's allowed values. Values for each tool can be specified in the `build.config` file in the root of the repo.
