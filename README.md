# Advent of Code

## Instructions

- Configure the repo:

```sh
cmake -S . -B _build-debug \
    -DCMAKE_BUILD_TYPE=Debug \
    -DAOC_YEAR=2026 \
    -DAOC_DAY=1 \
    -DAOC_PART=1
```

- To build:

```sh
cmake --build _build-default --parallel
```

- To run unit test:

```sh
ctest --test-dir _build-default --output-on-failure --parallel
```

## Format a CMakeLists.txt

```sh
cmakefmt -i ./<file>
```

## How to Download Inputs

- Login with your GitHub account on https://adventofcode.com
- Go to **Develop** mode and get the **session** token under **Storage**
- Export the session token:

```sh
export AOC_SESSION="<session_cookie>"
```

- Download the target input by using **curl**:

```sh
curl -sS --fail \
  -H "Cookie: session=${AOC_SESSION}" \
  "https://adventofcode.com/<year>/day/<day>/input" \
  -o <year>/<day>.txt
```
