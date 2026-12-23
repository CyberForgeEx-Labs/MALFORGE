<div align="center">

<p align="center">
    <img height="500" alt="MALFORGE" src="https://github.com/CyberForgeEx-Labs/MALFORGE/blob/main/logomf.png">
</p>

### Windows API Arsenal for Security Research & Malware Analysis

[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](https://opensource.org/licenses/MIT)
[![Platform](https://img.shields.io/badge/Platform-Windows-0078D4?logo=windows)](https://www.microsoft.com/windows)
[![Category](https://img.shields.io/badge/Category-Offensive%20%26%20Defensive-8B5CF6)](https://github.com/CyberForgeEx-Labs/MALFORGE)
[![Status](https://img.shields.io/badge/Status-Active%20Development-00C853)](https://github.com/CyberForgeEx-Labs/MALFORGE)
[![Language](https://img.shields.io/badge/Language-C-00599C?logo=c)](https://en.wikipedia.org/wiki/C_(programming_language))

*A comprehensive collection of Windows API implementations structured by malware analysis taxonomy for security professionals, researchers and curious learners.*

</div>

---

## 📋 Table of Contents

- [Overview](https://github.com/CyberForgeEx-Labs/MALFORGE/blob/main/README.md#-overview)
- [Project Architecture](https://github.com/CyberForgeEx-Labs/MALFORGE/blob/main/README.md#%EF%B8%8F-project-architecture)
- [Getting Started](https://github.com/CyberForgeEx-Labs/MALFORGE/blob/main/README.md#-getting-started)
- [How to Build & Run the 57 Samples](RUNNING.md)
- [Documentation](https://github.com/CyberForgeEx-Labs/MALFORGE/blob/main/README.md#-documentation)
- [Security Considerations](https://github.com/CyberForgeEx-Labs/MALFORGE/blob/main/README.md#-security-considerations)
- [Contributing](https://github.com/CyberForgeEx-Labs/MALFORGE/blob/main/README.md#-contributing)
- [Resources](https://github.com/CyberForgeEx-Labs/MALFORGE/blob/main/README.md#-resources)
- [Acknowledgments](https://github.com/CyberForgeEx-Labs/MALFORGE/blob/main/README.md#-acknowledgments)

---

## 🔍 Overview

**MALFORGE** is a meticulously structured repository of Windows API implementations, organized according to industry-standard malware analysis taxonomy. This project serves as a comprehensive reference implementation for security researchers, malware analysts, red team operators, and defensive security engineers.

### What is MALFORGE?

MALFORGE provides:
- **Compilable C implementations**: Standalone console samples that build with MSVC or MinGW-w64 (see `CMakeLists.txt`).
- **Taxonomic Organization**: Structured by MITRE ATT&CK and MALAPI.io categorizations.
- **Dual-Purpose Design**: Supports both offensive security research and defensive mechanism development.
- **Educational Foundation**: Deep-dive technical documentation for learning Windows internals and security concepts.

### Project Philosophy

This repository is built on three core principles:
1. **Transparency**: Open-source implementations that demystify complex security techniques.
2. **Education**: Comprehensive documentation to facilitate learning and understanding.
3. **Responsibility**: Clear ethical guidelines and responsible disclosure practices.

---

## 🏗️ Project Architecture

```mermaid
flowchart TB
    A["<b>MALFORGE</b><br/>Windows API Arsenal"] --> B["<b>Anti-Debugging</b><br/>Detection Evasion"]
    A --> C["<b>Enumeration</b><br/>System Reconnaissance"]
    A --> D["<b>Evasion</b><br/>Defense Bypass"]
    A --> E["<b>Injection</b><br/>Code Execution"]
    A --> F["<b>Ransomware</b><br/>Cryptographic Operations"]
    A --> G["<b>Spying</b><br/>Surveillance Techniques"]
    
    B --> B1["Direct Debugger Detection<br/>Behavioral Anti-Debug</br>Timing-Based Detection</br>More..."]
    C --> C1["File-System Enumeration<br/>Locale-Time Enumeration<br/>Module-Driver Enumeration</br>More..."]
    D --> D1["Time-Based Evasion<br/>Environment Manipulation<br/>UI-Based Evasion</br>More..."]
    E --> E1["APC Injection<br/>Memory Manipulation<br/>Specialized Techniques</br>More..."]
    F --> F1["Hashing Operations<br/>Key Generation<br/>DPAPI Operations</br>More..."]
    G --> G1["Clipboard Surveillance<br/>Keylogging<br/>Screen Capture</br>More..."]
    
    style A fill:#000000,color:#00ff00,stroke:#00ff00,stroke-width:3px
    style B fill:#1a0000,color:#ff5555,stroke:#ff5555,stroke-width:2px
    style C fill:#001a1a,color:#55ffff,stroke:#55ffff,stroke-width:2px
    style D fill:#1a1a00,color:#ffff55,stroke:#ffff55,stroke-width:2px
    style E fill:#1a001a,color:#ff55ff,stroke:#ff55ff,stroke-width:2px
    style F fill:#001a00,color:#55ff55,stroke:#55ff55,stroke-width:2px
    style G fill:#00001a,color:#5555ff,stroke:#5555ff,stroke-width:2px
    
    style B1 fill:#0d0000,color:#ff8888,stroke:#ff5555
    style C1 fill:#000d0d,color:#88ffff,stroke:#55ffff
    style D1 fill:#0d0d00,color:#ffff88,stroke:#ffff55
    style E1 fill:#0d000d,color:#ff88ff,stroke:#ff55ff
    style F1 fill:#000d00,color:#88ff88,stroke:#55ff55
    style G1 fill:#00000d,color:#8888ff,stroke:#5555ff
```

### Prerequisites

- **Operating System**: Windows 10 (1809+) or Windows 11
- **Development Tools**: Visual Studio 2019/2022 or MinGW-w64 GCC
- **Permissions**: Administrator privileges for certain demonstrations
- **Knowledge**: Basic understanding of C programming and Windows API concepts
- **Environment**: Isolated virtual machine or test environment recommended.

---

## 🚀 Getting Started

### Installation

```bash
# Clone the repository
git clone https://github.com/CyberForgeEx-Labs/MALFORGE.git
cd MALFORGE
```

### Quick Start

Each sample is a standalone console program with its own `main()`. You can build
the whole tree with CMake, or compile a single file by hand.

#### Option 1: CMake (recommended)

```bash
cmake -S . -B build -A x64          # Visual Studio generator
cmake --build build --config Release --parallel
# Binaries are written to build/bin
```

Or with MinGW-w64:

```bash
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build --parallel
```

#### Option 2: Single file (MinGW or MSVC)

```bash
# Example: build one sample
gcc "Enumeration/Process Enumeration/ProcessEnumeration.c" -o ProcessEnumeration.exe -lpsapi -lkernel32

# Run only in an isolated environment
.\ProcessEnumeration.exe
```

See the per-module README for the APIs each sample demonstrates and its system
libraries.

### Run and test all 57 samples

**[RUNNING.md](RUNNING.md) is the step-by-step guide**: what each `.exe` does,
what to press or pass, and which files it creates. It also covers the automatic
smoke test for the 31 non-interactive samples:

```powershell
powershell -ExecutionPolicy Bypass -File scripts\smoke-test.ps1
```

### Repository Structure

```
MALFORGE/
├── Anti-Debugging/          # Debugger detection implementations
├── Enumeration/             # System reconnaissance techniques
├── Evasion/                 # Defense bypass techniques
├── Injection/               # Code injection methods
├── Ransomware/              # Cryptographic operations
├── Spying/                  # Surveillance techniques
└── README.md               # This file
```

---

## 📚 Documentation

### Module Documentation

Each category contains comprehensive documentation:

- **README.md** - Category overview and technique taxonomy.

### Code Documentation

All implementations include:
- Inline comments explaining API usage.
- Function-level documentation blocks.
- Compilation instructions.
- Expected output examples.

### External Resources

- **[MALAPI.io](https://malapi.io/)** - Windows API reference for malware analysis.
- **[MITRE ATT&CK](https://attack.mitre.org/)** - Adversarial tactics and techniques.
- **[Microsoft Docs](https://docs.microsoft.com/en-us/windows/win32/api/)** - Official Windows API documentation.
- **[Windows Internals](https://www.microsoftpressstore.com/store/windows-internals-part-1-9780735684188)** - Deep dive into Windows architecture.

---

## 🔐 Security Considerations

### Testing Environment

**⚠️ Never execute these techniques on live production systems**

Recommended testing environments:
- **Virtual Machines**: VMware Workstation, VirtualBox, Hyper-V

## 🤝 Contributing

All contributions are welcome from the security research community!

### Contribution Guidelines

1. **Fork the repository** and create a feature branch.
2. **Follow coding standards**: Clean C code, consistent naming conventions.
3. **Document thoroughly**: Inline comments, README updates, API references.
4. **Test extensively**: Verify functionality on multiple Windows versions.
5. **Submit pull request** with detailed description of changes.

### What to Contribute

- New technique implementations
- Improved detection methods
- Documentation enhancements
- Bug fixes and code optimization
- Additional test cases

### Code of Conduct

- Ethical use of techniques.
- Respectful collaboration.
- Educational focus.

---

### Legal Compliance

Users must:
- Obtain explicit authorization before testing on systems.
- Comply with all local, state, and federal laws.
- Follow responsible disclosure practices.
- Implement proper security controls in test environments.
- Not use techniques against unauthorized targets.

### Disclaimer

**THE CODE SAMPLES ARE PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND.** The authors and contributors are not responsible for any misuse, damage, or legal consequences resulting from the use of these code samples. These code samples are intended solely for educational purposes and authorized security research.

---

## 📖 Resources

### Primary References

| Resource | Description | Link |
|----------|-------------|------|
| **MALAPI.io** | Comprehensive Windows API reference for malware analysis | [malapi.io](https://malapi.io/) |
| **MITRE ATT&CK** | Adversarial tactics and techniques knowledge base | [attack.mitre.org](https://attack.mitre.org/) |
| **Microsoft Docs** | Official Windows API documentation | [docs.microsoft.com](https://docs.microsoft.com/en-us/windows/win32/api/) |
| **Windows Internals** | Deep technical reference for Windows architecture | [Microsoft Press](https://www.microsoftpressstore.com/store/windows-internals-part-1-9780735684188) |

### Additional Learning

- **[LOLBins](https://lolbas-project.github.io/)** - Living Off The Land Binaries and Scripts
- **[Awesome Windows Exploitation](https://github.com/ByteHackr/WindowsExploitation)** - Curated list of Windows security resources
- **[Pentester Academy](https://www.pentesteracademy.com/)** - Offensive security training
- **[SANS Reading Room](https://www.sans.org/white-papers/)** - Security research papers

---

## 🙏 Acknowledgments

This project stands on the shoulders of giants. Special thanks to:

- **[MALAPI.io](https://malapi.io/)** - For comprehensive API categorization and malware analysis framework.
- **Microsoft Documentation** - For extensive Windows API documentation.
- **MITRE Corporation** - For the ATT&CK framework and threat intelligence taxonomy.

### Inspiration

This project was inspired by the need for a centralized, well-documented reference implementation of security-relevant Windows APIs for both offensive and defensive security research.

---

<div align="center">

## ⚡ Stay Ethical. Stay Legal. Stay Secure.

**For questions, discussions, or responsible disclosure:**  
Open an issue or contact [me](mailto:vasandilaksan@gmail.com) through mail.

[![GitHub Stars](https://img.shields.io/github/stars/CyberForgeEx-Labs/MALFORGE?style=social)](https://github.com/CyberForgeEx-Labs/MALFORGE/stargazers)
[![GitHub Forks](https://img.shields.io/github/forks/CyberForgeEx-Labs/MALFORGE?style=social)](https://github.com/CyberForgeEx-Labs/MALFORGE/network/members)
[![GitHub Watchers](https://img.shields.io/github/watchers/CyberForgeEx-Labs/MALFORGE?style=social)](https://github.com/CyberForgeEx-Labs/MALFORGE/watchers)

---

**© 2026 MALFORGE | Licensed under MIT**

*Built with ❤️ for the security research community*

</div>
