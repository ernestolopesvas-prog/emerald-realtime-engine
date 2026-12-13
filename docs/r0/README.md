# R0 • auditoria e homologação

**Status em 13/12/2026 — parcial, sem homologação.** Objetivo de identificar a base, preparar ferramentas, avaliar o motor e estabelecer uma referência verificável antes de alterar comportamento.

## Identificação e mudanças

O workspace inicial não continha checkout nem fork pessoal. Clone raso de https://github.com/pret/pokeemerald.git, master limpa em 6794a61d4d2d1efdc5a8002bd0fd05ac2a06f516 de 07/12/2026, GFLib improvements (#2390). Branch local audit/r0. Sem push ou merge. Checkpoint local r0-auditoria-parcial-01. Para inspecionar sem mudar a branch de trabalho use `git show r0-auditoria-parcial-01`. O patch entregue pode ser aplicado com git am em uma branch nova sobre a base indicada.

Adicionados AGENTS.md, [auditoria e proposta](arquitetura.md), [planejamento e critérios](plano.md), este relatório e teste independente em test/. Nenhum arquivo de jogo alterado. R1 não iniciada.

## Ambiente

Debian 13.7 amd64, Git 2.56.1, build-essential 12.12, GCC 14.2.0, GNU Make 4.4.1, binutils-arm-none-eabi 2.44-3+23+b1, libpng 1.6.48, zlib 1.3.1, libmgba 0.10.5+dfsg-1. pret/agbcc em da598c1d918402c42c0c0d7128ba14567f3175e9.

Referências em INSTALL.md, seção Debian/Ubuntu e instalação do agbcc. No lugar de instalação global, pacotes Debian trixie extraídos em /workspace/toolchain após comparação SHA-256 com o índice Packages. Bibliotecas de execução do sistema reutilizadas. No workspace atual carregar `source /workspace/env-r0.sh` no Bash. Esse arquivo local ajusta PATH, CPATH, LIBRARY_PATH, LD_LIBRARY_PATH e PKG_CONFIG_PATH. Em outro host Debian instalar os pré-requisitos do INSTALL.md, zlib1g-dev e libmgba-dev, e usar a revisão de agbcc indicada. As ferramentas instaladas são locais e ficam fora do patch.

## Evidências

| Critério | Resultado | Observação |
|---|---|---|
| Base, arquitetura, riscos e planejamento | Inspeção estática realizada | Sem validação dinâmica do jogo |
| Compilador | Aprovado | ./build.sh e ./install.sh ../pokeemerald em agbcc. Objeto Thumb de teste confirmado por objdump |
| Ferramentas do projeto | Aprovado após correção | make -f make_tools.mk -j4 tools terminou com código 0. Verificados os 11 executáveis de TOOL_NAMES |
| Automação GBA | Aprovada no teste isolado | Três execuções consecutivas com resultados idênticos |
| Compilação original e comparação | Não executadas | Sem ROM produzida ou hash observado. O SHA-1 f3ae088181bf583e55daf962a92bb46f4f1d07b7 vem exclusivamente de rom.sha1 |
| Inicialização do jogo, encontros, save, desempenho e hardware físico | Não executados | O teste abaixo cobre somente a cadeia de ferramentas e entradas em emulador |

Falhas resolvidas durante a preparação. A primeira ligação de gbagfx selecionou libpng estática e falhou em pow. O diretório privado recebeu um link libpng16.so.16 para a biblioteca compartilhada do sistema da mesma versão. O fallback -lpng -lz funcionou e o caminho do pkg-config foi ajustado. O linker ARM recusou emitir binário bruto diretamente. O teste passou a gerar ELF e usar objcopy.

### Reprodução do teste independente

Na raiz do checkout preparado, executar `docs/r0/test/run.sh`. O script cria arquivos temporários, monta a entrada ARM, compila keys.c em Thumb com agbcc, liga e executa a imagem em libmgba sem interface. O programa copia KEYINPUT para EWRAM. O controlador C aguarda cinco quadros por estado e compara dez bits ativos em nível baixo. Divergência, erro de compilação ou limite de tempo excedido resulta em código diferente de zero.

```text
keys=000 EWRAM=3ff
keys=010 EWRAM=3ef
keys=000 EWRAM=3ff
```

A imagem mínima usa a inicialização do emulador sem BIOS externa. Não testa cabeçalho de cartucho físico, vídeo ou callbacks do jogo.

## Pendências para homologar

Receber os fontes do jogo fornecidos pelo responsável, conferir a revisão, registrar a compilação limpa sem alterações funcionais e verificar integridade real. Guardar logs e referência de memória. Validar inicialização antes de usar a imagem como referência. Divergência de versão exige repetir a auditoria das áreas afetadas. Aguardar homologação explícita antes da R1.
