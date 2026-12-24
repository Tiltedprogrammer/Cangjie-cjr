# cjr-translator

Translates Cangjie programs to cjr, using CHIR, the Cangjie compiler's
intermediate representation. For now it only lists the functions in a `.chir`
file.

The translator uses the Cangjie compiler as a library. Everything is built and
run in a Linux container, with the sources mounted from the host.

## Setup

You need Docker with Compose (on a Mac, for example through Colima) on an arm64
machine: `compose.yaml` contains arm64 library paths.

1. Clone the Cangjie SDK next to this repository, at the commit we build against:

   ```sh
   cd ..
   git clone https://github.com/CJPLUK/cangjie_sdk.git
   cd cangjie_sdk
   git checkout 94014c083aa5b878d9374a75167a288245b5573f
   git submodule update --init --recursive
   cd ../cjr-translator
   ```

   The folders must be side by side:

   ```
   cangjie_sdk/
   cjr-translator/
   ```

2. Build the image and start the container. `FIXUID` makes the container user
   match yours, so that it can write to the mounted folders:

   ```sh
   export FIXUID=$(id -u)
   docker compose build
   docker compose up -d
   ```

3. Build the SDK. This is needed only once and takes about half an hour:

   ```sh
   docker compose exec dev bash /workspace/build_scripts/linux/all.sh \
       --skip-stdx --skip-cjpm --skip-cjfmt --skip-hyperlang --skip-lsp --skip-bundle
   ```

## Build

With the container running (`docker compose up -d`), configure once, then build
after each change:

```sh
docker compose exec dev cmake -S . -B build -G Ninja
docker compose exec dev cmake --build build
```

## Run

Compile a Cangjie program to CHIR, then pass the result to the translator:

```sh
docker compose exec dev cjc --emit-chir=raw tests/cases/factorial.cj -o build/factorial.chir
docker compose exec dev build/cjr-translator build/factorial.chir
```

To read the CHIR itself, convert it to text, which writes
`build/factorial.chirtxt`:

```sh
docker compose exec -w /translator/build dev chir-dis factorial.chir
```

`.chir` files have no version number, so always create them with the `cjc` in the
container. Files from another Cangjie version can crash the translator.

For a shell in the container, run `docker compose exec dev bash`. Paths there are
`/translator` for this repository and `/workspace` for the SDK.

## Tests

Build and run all tests in the dev container:

```sh
docker compose exec dev cmake --build build --target check
```

There are two kinds of tests:

- **Unit tests** in `tests/unit/`, written in C++ with
  [doctest](https://github.com/doctest/doctest). New `.cpp` files there are
  picked up automatically.
- **Expected-output tests** in `tests/cases/`, which run the whole translator.

Each `tests/cases/NAME.cj` is compiled to CHIR and translated, and the output is
compared with `tests/cases/NAME.expected`. To add one, write the `.cj` file,
then create its expected output and read it before committing:

```sh
docker compose exec dev cmake --build build
docker compose exec -e UPDATE_EXPECTED=1 dev ctest --test-dir build -R '^NAME$'
```
