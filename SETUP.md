# Auditoria do motor de batalha para GBA

Leia [AGENTS.md](AGENTS.md), [STATUS.md](STATUS.md) e [DESIGN.md](DESIGN.md) ao retomar. O repositório independente contém documentação e um teste original. O compilador, o emulador e o jogo ficam fora do histórico de publicação.

## Reproduzir o teste em Debian 13 amd64

Execute no Bash, na raiz do projeto, com permissão para instalar pacotes. Use uma pasta temporária sem espaços para o compilador. As versões de referência estão no [registro da R0](docs/r0/README.md).

```bash
sudo apt-get update
sudo apt-get install build-essential git binutils-arm-none-eabi libpng-dev zlib1g-dev libmgba-dev pkg-config
set -e
build_dir=$(mktemp -d)
git clone https://github.com/pret/agbcc.git "$build_dir/agbcc"
git -C "$build_dir/agbcc" checkout --detach da598c1d918402c42c0c0d7128ba14567f3175e9
(cd "$build_dir/agbcc" && ./build.sh)
export AGBCC="$build_dir/agbcc/agbcc"
sh docs/r0/test/run.sh
```

O teste compila a sonda ARM/Thumb e o controlador de host. Espera 3ff, 3ef e 3ff em EWRAM, nessa ordem, e código de saída zero. A imagem temporária é removida ao sair. A variável AGBCC aceita caminho absoluto. Sem ela, usa o compilador instalado em tools/agbcc/bin/agbcc.

Para conferir as ferramentas auxiliares em um checkout completo da base auditada, execute `make -f make_tools.mk -j4 tools` na raiz desse checkout. A pasta include também é necessária. Consulte o [INSTALL.md fixado](https://github.com/pret/pokeemerald/blob/6794a61d4d2d1efdc5a8002bd0fd05ac2a06f516/INSTALL.md#build-pokeemerald) para o procedimento oficial de compilação e comparação da base. A referência de integridade está em rom.sha1.

## Continuidade

Guarde o bundle independente fora da sessão. Para restaurá-lo numa pasta nova, execute `git clone -b audit/r0.1 projeto-r0.1.bundle projeto`. Confira `git -C projeto tag` e `git -C projeto fsck --full`. Esse histórico começa com uma cópia dos oito arquivos da R0. Os identificadores originais ficam no registro de origem e no bundle incremental privado.

O bundle incremental exige a base exata indicada em STATUS.md. Em um checkout dessa base, sem branches ou tags de auditoria conflitantes, use `git bundle verify /caminho/origem-r0.1.bundle` e depois `git fetch /caminho/origem-r0.1.bundle 'refs/heads/audit/*:refs/heads/audit/*' 'refs/tags/r0*:refs/tags/r0*'`. Confira os commits com `git log --oneline audit/r0.1 -3`. Não publique esse checkout. Para publicação use somente o clone independente.

## Ilha Lume

Use o mesmo AGBCC absoluto e as dependências da sonda, além de Python 3 com Pillow e ImageMagick (convert). Na raiz da branch experiment/r2, execute em Bash:

```bash
src=$PWD/arena
out=$(mktemp -d)
(cd "$out" && sh "$src/build.sh" duelo.gba && sh "$src/check.sh" duelo.gba)
echo "$out"
```

A pasta contém duelo.gba e as capturas do menu, treino, diagonal, aviso, golpe, vitória e derrota. Abra a demonstração no mGBA com inicialização direta, sem BIOS externa. O cabeçalho omite o logotipo proprietário e não atende à verificação de um cartucho na BIOS original. A ou Start abre o duelo. L abre o treino. Use o direcional para mover, A para atacar ou repetir após o resultado, Select para reiniciar e B para sair.
