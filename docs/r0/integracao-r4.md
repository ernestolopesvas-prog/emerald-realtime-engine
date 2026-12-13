# R4 • Reprodução privada

Use a revisão `projeto-r4` e as ferramentas de [SETUP.md](../../SETUP.md). A partir da raiz, defina caminhos absolutos para REF (cópia autorizada EUA/Europa), BASE (repositório local de pokeemerald), CC_DIR (agbcc da R3 já compilado, da598c1) e RUNNER (driver do [Lab e mGBA da R3](../r3/README.md#reprodução)). Use Bash com binutils ARM, libpng de desenvolvimento, Pillow e as dependências de compilação da base.

```bash
set -euo pipefail
umask 077
work=$(mktemp -d)
mkdir "$work/game"
git -C "$BASE" archive 6794a61d4d2d1efdc5a8002bd0fd05ac2a06f516 | tar -x -C "$work/game"
(cd "$CC_DIR" && ./install.sh "$work/game")
make -C "$work/game" -j5
for ext in gba elf; do
    cp "$work/game/pokeemerald.$ext" "$work/original.$ext"
done
python3 integration/r4/overlay.py "$REF" "$work/game"
make -C "$work/game" -j5
python3 integration/r4/playthrough.py "$REF" "$work/original.gba" \
    "$work/game/pokeemerald.gba" "$RUNNER" --captures "$work/capturas"
```

O instalador compara a compilação limpa com a referência e verifica o arquivo do menu antes de escrever. Para desligar a arena, use a compilação original preservada. Mantenha todo o diretório temporário privado. O roteiro usa tempos fixos de controle, símbolos dos dois ELF e saves descartáveis criados pelo jogo. Mudanças no emulador ou no tempo de inicialização podem exigir recalibração.

## Resultados no Debian 13

- Base original de 16 MiB idêntica à referência, SHA-1 `f3ae088181bf583e55daf962a92bb46f4f1d07b7`. Compilação integrada com SHA-256 `ca2e66df1bcc2986fec719e2e4c99ceb9ca56903cf1e6a5958d12458aded6423`.
- O mapa de memória mostrou acréscimo de 49.340 bytes ocupados na ROM e 208 na EWRAM. IWRAM permaneceu em 30.892 bytes. A cena transfere 120 bytes para 15 entradas de OAM por VBlank. As 29 atualizações diagonais por passagem avançaram 181 unidades de ponto fixo por eixo e por quadro.
- A base limpa iniciou um jogo e salvou no caminhão. A R4 carregou, abriu a arena e prosseguiu até a primeira vitória da história. O save de Littleroot abriu nas duas compilações. A base limpa recuperou posição e equipe. Em mais 20 ciclos com o inicial, o teste verificou movimento, ataque e retorno. Em ambos os grupos, a flash de 128 KiB coincidiu antes e depois. A posição e os 600 bytes da equipe coincidiram a cada retorno.
- Vitórias convencionais em encontro selvagem e contra a rival na Rota 103, com controle devolvido ao jogador. O percurso da rival começa de outra carga do save de Littleroot. Não houve injeção de estado nem escrita direta na memória do jogo pelo teste.

Sem medição de pico de CPU da cena integrada. Campanha completa, mapas especiais, comunicação e hardware físico ficaram fora deste teste. O CI público não recebe os arquivos privados.
