#!/usr/bin/env python3
"""Empacota o build Release da plataforma atual junto dos recursos do jogo."""
from pathlib import Path
import platform
import shutil
import tarfile
import tempfile
import zipfile


def main():
    root = Path(__file__).resolve().parent.parent
    system = platform.system()
    if system not in ("Linux", "Windows"):
        raise SystemExit("Plataforma suportada: Windows ou Linux x64.")
    name = f"rogue-like-{system.lower()}-x64"
    executable = "rogue-like.exe" if system == "Windows" else "rogue-like"
    binary = root / "bin" / "Release" / executable
    if not binary.is_file():
        raise SystemExit(f"Compile Release x64 antes de empacotar: {binary}")
    output = root / "entrega"
    output.mkdir(exist_ok=True)
    with tempfile.TemporaryDirectory(prefix="rogue-release-") as temporary:
        package = Path(temporary) / name
        package.mkdir()
        shutil.copy2(binary, package / executable)
        shutil.copytree(root / "resources", package / "resources")
        shutil.copy2(root / "README.md", package / "README.md")
        shutil.copy2(root / "build/external/raylib-master/LICENSE", package / "LICENSE-raylib.txt")
        if system == "Windows":
            # Inclui DLLs locais caso uma futura configuracao deixe de usar runtime estatico.
            for dll in binary.parent.glob("*.dll"):
                shutil.copy2(dll, package / dll.name)
            archive = output / f"{name}.zip"
            with zipfile.ZipFile(archive, "w", zipfile.ZIP_DEFLATED) as target:
                for file in sorted(package.rglob("*")):
                    if file.is_file():
                        target.write(file, file.relative_to(temporary))
        else:
            archive = output / f"{name}.tar.gz"
            with tarfile.open(archive, "w:gz") as target:
                target.add(package, arcname=name)
    print(f"Pacote criado: {archive}")


if __name__ == "__main__":
    main()
