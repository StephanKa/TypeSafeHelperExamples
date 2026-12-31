import os
import re
from dataclasses import dataclass

from conan import ConanFile
from conan.tools.cmake import CMakeToolchain, CMakeDeps, cmake_layout, CMake
from conan.tools.files import get, download, load

@dataclass
class Compiler:
    name: str
    version: str
    sha256: str
    extension: str

class CppExampleProjectConan(ConanFile):
    name = "typesafe-helper-examples"
    settings = "os", "compiler", "build_type", "arch"
    generators = []

    options = {
        "use_slint": [True, False], # fetched via FetchContent in CMake
    }

    # Defaults mirror ExampleOptions.cmake; Conan -o flags enable examples.
    default_options = {
        "use_slint": False,
        # library-level options
        "fmt/*:header_only": True,
        "spdlog/*:header_only": True,
    }

    def set_version(self):
        cmakelists = load(self, os.path.join(self.recipe_folder, "CMakeLists.txt"))
        self.version = re.search(r"project\([^)]*\bVERSION\s+([0-9][^\s)]*)", cmakelists).group(1)

    def _get_toolchain(self):
        if self.settings.os == "Windows":
            return Compiler(
                name="arm-none-linux-gnueabihf",
                version="14.3.rel1",
                sha256="fd0801c9fcb0327978e5f7594f38225b7dec0fd515006c1608f74c0460111312",
                extension=".zip",
            )
        return Compiler(
            name="arm-none-linux-gnueabihf",
            version="14.3.rel1",
            sha256="3ec0113af5154a2573b3851d74d9e9501a805abf9dfa0f82b04ef26fa0e6fc35",
            extension=".tar.xz",
        )

    def source(self):
        if self.settings.arch == "armv7":
            download(self, "https://developer.arm.com/GetEula?Id=37988a7c-c40e-4b78-9fd1-62c20b507aa8", "LICENSE", verify=False)

    # 3. call for conan install
    def requirements(self):
        # ARM cross-compilation: minimal dependency set
        if self.settings.arch == "armv7":
            self.requires("fmt/12.2.0")
            return

        # Standard desktop build
        # force: spdlog/1.17.0 pins fmt/12.1.0
        self.requires("fmt/12.2.0", force=True)
        self.requires("spdlog/1.17.0")
        self.requires("docopt.cpp/0.6.3")
    # 4. call for conan install
    def build_requirements(self):
        self.tool_requires("cmake/[>=4.3]")
        self.tool_requires("ninja/[>=1.11.0]")
        if self.settings.arch != "armv7":
            self.test_requires("catch2/3.10.0")

    # 5. call for conan install
    def layout(self):
        cmake_layout(self)

    # 6. call for conan install
    def generate(self):
        tc = CMakeToolchain(self)
        tc.user_presets_path = "ConanPresets.json"
        tc.cache_variables["CMAKE_POLICY_VERSION_MINIMUM"] = "3.5"

        # Forward feature options to CMake cache variables for desktop builds
        if self.settings.arch != "armv7":
            tc.cache_variables["CPP_STARTER_USE_SLINT"] = bool(self.options.use_slint)

        tc.generate()

        deps = CMakeDeps(self)
        deps.generate()

    # 1. call for conan build
    def build(self):
        if self.settings.arch == "armv7":
            compiler_definition = self._get_toolchain()
            get(
                self,
                f"https://developer.arm.com/-/media/Files/downloads/gnu/{compiler_definition.version}/binrel/"
                f"arm-gnu-toolchain-{compiler_definition.version}-x86_64-{compiler_definition.name}{compiler_definition.extension}",
                sha256=compiler_definition.sha256,
                strip_root=True,
            )

        cmake = CMake(self)
        cmake.configure()
        cmake.build()

