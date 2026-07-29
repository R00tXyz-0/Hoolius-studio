# Hoolius Studio

A CLI tool for initializing and diagnosing development environments.

## Install

```bash
npm install -g hoolius
```

## Usage

```bash
hoolius help
hoolius version
hoolius doctor
hoolius init
```

## Commands

| Command   | Description                              |
|-----------|------------------------------------------|
| `help`    | Show available commands                  |
| `version` | Show Hoolius version                     |
| `doctor`  | Detect project languages & check environment |
| `init`    | Initialize a Hoolius project             |

## Doctor

The `doctor` command detects all languages present in the current project and validates the development environment for each one.

### Language Detection

Supported languages:

C, C++, Python, Java, Go, Rust, C#, Dart, Swift, Ruby, PHP

### Environment Checks

For each detected language, Hoolius checks the required toolchain and project files:

| Language   | Tools Checked                                                   |
|------------|-----------------------------------------------------------------|
| C          | gcc/clang, make, cmake, pkg-config, Makefile/CMakeLists.txt     |
| C++        | g++/clang++, make, cmake, pkg-config, Makefile/CMakeLists.txt   |
| Python     | python3, pip, requirements.txt/pyproject.toml/setup.py          |
| Java       | java, javac, maven/gradle, pom.xml/build.gradle                 |
| Go         | go, go.mod                                                      |
| Rust       | rustc, cargo, Cargo.toml                                        |
| C#         | dotnet, .csproj, .sln                                           |
| Dart       | dart, pubspec.yaml                                              |
| Swift      | swift, Package.swift                                            |
| Ruby       | ruby, gem, bundler, Gemfile                                     |
| PHP        | php, composer, composer.json                                    |

### Example Output

```
----------------------------------------
Detected Languages
----------------------------------------

[OK] C
[OK] Python

----------------------------------------
C Environment
----------------------------------------
[OK]  gcc          14.2.0
[OK]  make
[!]   cmake (Optional)
[OK]  Makefile

----------------------------------------
Python Environment
----------------------------------------
[OK]  python3       3.12.4
[OK]  pip           24.0
[!]   Project config (Optional)

----------------------------------------
Summary
----------------------------------------

Languages : 2
Status    : Not Ready

Missing:

 - cmake
 - Project config
```

## Build from Source

```bash
make
```

## License

MIT
