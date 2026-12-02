# imports ->
import argparse
import os
import shutil
import subprocess
from enum import Enum


# enums ->
class Action(Enum):
    CLEAN = "clean"
    BUILD = "build"
    FORMAT = "format"


# manual configuration ->
class Config:
    AUTOMATION_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    ROOT_DIR = os.path.dirname(AUTOMATION_DIR)
    BUILD_DIR = os.path.join(ROOT_DIR, "_build")
    CONAN_DIR = os.path.join(AUTOMATION_DIR, "Conan")
    PROFILES_DIR = os.path.join(CONAN_DIR, "Profiles")
    CMAKE_ROOT_DIR = ROOT_DIR
    GENERATOR = "Visual Studio 18 2026"
    PLATFORM = "x64"
    
    FORMAT_DIRS = [
        os.path.join(ROOT_DIR, "Engine"),
        os.path.join(ROOT_DIR, "Sandbox"),
    ]


# helpers ->
def run(cmd):
    print(f"> {cmd}", flush=True)
    result = subprocess.run(cmd, shell=True)
    if result.returncode:
        raise SystemExit(result.returncode)


def profile(config):
    return os.path.join(Config.PROFILES_DIR, f"win{config}")
    
    
def collect_sources():
    files = []

    for directory in Config.FORMAT_DIRS:
        for root, _, names in os.walk(directory):
            files += [
                os.path.join(root, name)
                for name in names
                if name.endswith((".cpp", ".h", ".hpp"))
            ]

    return files


# actions ->
def clean():
    if os.path.exists(Config.BUILD_DIR):
        shutil.rmtree(Config.BUILD_DIR)
        print(f"Removed {Config.BUILD_DIR}")
    else:
        print(f"{Config.BUILD_DIR} does not exist")


def generate(config):
    os.makedirs(Config.BUILD_DIR, exist_ok=True)

    run(
        f'conan install "{Config.CONAN_DIR}" '
        f'--output-folder="{Config.BUILD_DIR}/Conan" '
        f'--profile="{profile(config)}" '
        f'--build=missing'
    )

    run(
        f'cmake -S "{Config.CMAKE_ROOT_DIR}" '
        f'-B "{Config.BUILD_DIR}" '
        f'-G "{Config.GENERATOR}" '
        f'-A {Config.PLATFORM} '
        f'-DCMAKE_TOOLCHAIN_FILE="{Config.BUILD_DIR}/Conan/conan_toolchain.cmake" '
        f'--fresh'
    )


def build(config):
    generate(config)
    run(f'cmake --build "{Config.BUILD_DIR}" --config {config}')


def format_code():
    files = collect_sources()

    if files:
        run("clang-format -i " + " ".join(f'"{file}"' for file in files))


# entry point ->
if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument(
        "action",
        type=Action,
        choices=list(Action),
    )
    parser.add_argument(
        "--configuration",
        choices=["Debug", "Release"],
        default="Debug",
    )

    args = parser.parse_args()

    {
        Action.CLEAN: clean,
        Action.BUILD: lambda: build(args.configuration),
        Action.FORMAT: format_code,
    }[args.action]()
