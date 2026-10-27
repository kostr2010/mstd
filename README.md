# MSTD

My implementation of some of the common data structures / utils / algorithms.

## Build

### Prerequisites

TBD

### Build parameters

Described in the `build/build-params` folder. Each file describes separate parameter that current build will recognise. E.g. `build/build-params/PARAM.mk` describes parameter `PARAM` that can be passed to `make` and it's allowed values. Each param can be passed as follows:

```bash
\$ make my target -- PARAM=value
```

### Toolchain

Described in the `build/build-params` folder. Each file describes separate toolchain parameter. E.g. `build/toolchains/PARAM.mk` describes parameter `PARAM` that can be passed to `make` and it's allowed values. Each param can be passed as follows:

```bash
\$ make my target -- PARAM=value
```
