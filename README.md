<div align="center">
<h1>SpirvForge<br>A better solution for shader compilation</h1>
</div>

<div align="center">

[![License: MIT](https://img.shields.io/badge/License-MIT-green.svg?style=for-the-badge)](LICENSE)
[![Language: C++](https://img.shields.io/badge/Language-C++-blue.svg?style=for-the-badge)](https://en.wikipedia.org/wiki/C++_(programming_language))
[![Build: Manual](https://img.shields.io/badge/Build-Manual-lightgrey?style=for-the-badge)]()
[![Stage: Early Alpha](https://img.shields.io/badge/Stage-Early_Alpha-yellow?style=for-the-badge)]()

</div>

## Philosophy
SpirvForge aims to explore deterministic and reversible compilation,
where every stage of shader generation can be traced and reconstructed.

## About
SpirvForge is a modular library for generating and compiling shaders into SPIR-V.

The goal of the project is to provide a deterministic, debuggable and lightweight alternative to traditional shader compilation pipelines. SpirvForge focuses on giving developers full control over the compilation process, while still allowing fast and simple shader generation.

Instead of relying on large monolithic compilers, SpirvForge provides a clean architecture where every stage of shader generation can be inspected, controlled and debugged.

This makes it especially useful for:
- graphics engines
- shader experimentation
- educational purposes
- debugging and analysis tools

## Design Goals
SpirvForge is built around several core principles:

- <b>Deterministic output</b><br>
Same input always produces the same SPIR-V binary.

- <b>Full debugging visibility</b><br>
Every stage of compilation is designed to be observable and reversible.

- <b>Modular architecture</b><br>
Components like tokenization, IR generation, and SPIR-V emission are separate systems.

- <b>Low complexity</b><br>
The project aims to remain small and easy to understand.

- <b>High performance</b><br>
Linear-time algorithms wherever possible.

## Features
Current and planned features include:
- SPIR-V instruction assembler
- Section-aware SPIR-V binary generation
- Opcode validation and operand verification
- Deterministic ID generation
- Helper API for generating common SPIR-V constructs
- Modular compiler pipeline

Future goals:
- GLSL → SPIR-V compilation
- SPIR-V → GLSL decompilation
- advanced debugging tools
- shader analysis utilities

## Status
The project is currently work in progress.

Implemented components:
- GLSL lexer
- SPIR-V assembler
- opcode validation tables
- instruction sections

Planned components:
- full compilation pipeline
- GLSL frontend
- decompiler

## Documentation
Documentation is currently being written and will be available in future releases.

## License
MIT License

## Author
Made by Piotr "UjemnyGH" Plombon