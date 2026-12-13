"""Local integrity gate. Never send the reference or reconstructed image to CI."""
import argparse
from hashlib import sha1
from pathlib import Path
import sys

SIZE = 16 * 1024 * 1024
SHA1 = "f3ae088181bf583e55daf962a92bb46f4f1d07b7"


def validate(path):
    if path.stat().st_size != SIZE:
        raise ValueError("tamanho incompatível")
    data = path.read_bytes()
    if sha1(data).hexdigest() != SHA1:
        raise ValueError("SHA-1 incompatível")
    return data


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("reference", type=Path)
    parser.add_argument("--build", type=Path)
    args = parser.parse_args()
    try:
        reference = validate(args.reference)
        if args.build:
            if args.reference.samefile(args.build):
                raise ValueError("use uma compilação independente")
            if validate(args.build) != reference:
                raise ValueError("conteúdos diferentes")
            print("Comparação integral aprovada.")
        else:
            print("Referência aprovada. Compilação ainda não comparada.")
    except (OSError, ValueError) as error:
        print(str(error) if isinstance(error, ValueError) else "Erro de leitura.", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
