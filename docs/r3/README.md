# R3 • Viabilidade da integração

**Decisão** — manter a base auditada `6794a61` e o núcleo da R2. Usar o Arena como referência e o driver do Lab como ferramenta externa opcional. Não importar nenhum dos dois conjuntos de patches. Uma prova de interface passou em ARM. A viabilidade de um encontro completo continua em aberto.

## O que é reutilizável

| Projeto e revisão | Permissão e limites | Resultado no Debian 13 amd64 |
|---|---|---|
| [Arena e1502f9](https://github.com/GBurgardt/pokemon-emerald-arena/tree/e1502f9f7ed46d969880d73adbf5ab23ef7b2a56) | [MIT com escopo explícito](https://github.com/GBurgardt/pokemon-emerald-arena/blob/e1502f9f7ed46d969880d73adbf5ab23ef7b2a56/LICENSE) para código original da arena, instalador e ferramentas. Exclui contexto upstream, material Pokémon e recursos de terceiros. Ver [créditos](https://github.com/GBurgardt/pokemon-emerald-arena/blob/e1502f9f7ed46d969880d73adbf5ab23ef7b2a56/CREDITS.md). | Node 24.22.3, 17/17 testes públicos do instalador e verificação de arquivos aprovados. O script do jogo fixa caminhos Homebrew e cpp-15. Requer adaptação para Linux. |
| [Lab c2ff64a](https://github.com/GBurgardt/pokemon-emerald-lab/tree/c2ff64abb9230be7d2e2b3c26ce9a0dc7eb4bdef) | [MIT](https://github.com/GBurgardt/pokemon-emerald-lab/blob/c2ff64abb9230be7d2e2b3c26ce9a0dc7eb4bdef/LICENSE) para instruções originais, Python e driver C. [Limites de terceiros](https://github.com/GBurgardt/pokemon-emerald-lab/blob/c2ff64abb9230be7d2e2b3c26ce9a0dc7eb4bdef/skills/pokemon-emerald-lab/THIRD_PARTY.md) incluem mGBA (MPL 2.0) e os patches. | Python 3.12.14, 8/8 contratos aprovados. Doctor ficou pronto após disponibilizar CMake, libpng e SDL2. Driver C validado com a R2. |

Ambas as licenças MIT exigem manter os avisos de copyright e permissão nas cópias ou partes substanciais. Nenhum código dos dois projetos foi incorporado. O [pokeemerald auditado](https://github.com/pret/pokeemerald/tree/6794a61d4d2d1efdc5a8002bd0fd05ac2a06f516) não apresenta licença geral que autorize redistribuir o jogo. A licença das ferramentas não concede direitos sobre o jogo, marcas ou arte. Não há ROM comercial, recursos, saves, estados ou patches de terceiros publicados aqui.

## Onde encaixar o motor

O [patch do Arena](https://github.com/GBurgardt/pokemon-emerald-arena/blob/e1502f9f7ed46d969880d73adbf5ab23ef7b2a56/game/native-engine.patch) intercepta HandleTurnActionSelectionState antes da seleção de ações. O [controlador](https://github.com/GBurgardt/pokemon-emerald-arena/blob/e1502f9f7ed46d969880d73adbf5ab23ef7b2a56/game/overlay/src/realtime_arena.c#L647-L671) verifica elegibilidade, aguarda controladores e fade, guarda callback1 e troca callback2. Também altera scripts, linker, menus e retorno. O Lab cria variantes de teste, controla o emulador por comandos e separa a validação da base das alterações.

Ambos fixam pokeemerald `5eff78649e7170a877b961ef0b3da13b81a16038` e agbcc `da598c1`. Há 53 arquivos diferentes entre as bases do jogo. Em índices Git temporários, o patch nativo do Arena e a sequência lab.patch → arena.patch passaram na base deles. Na nossa, o patch nativo e lab.patch falham no Makefile próximo à linha 340. Nenhum patch foi forçado. A aplicação limpa também não comprova funcionamento.

O ponto seguro a investigar futuramente é a fronteira de seleção de ações, antes de emitir comandos nativos. Manter o caminho convencional para casos não elegíveis e nunca trocar a cena no meio de uma transação. Movimento e temporização podem vir da R2. A integração precisaria delegar dano, PP, equipe, experiência e resultado ao motor original, reservar recursos gráficos pelo motor e provar a restauração de callbacks. Os cinco pontos de vida da demonstração não devem ser gravados no jogo.

## Prova executada e limites

[RtTick](../../integration/bridge.c) recebe uma instância do duelo e lê heldKeys e newKeys em cena dedicada. O chamador inicializa o duelo e controla entrada, saída e apresentação. A compilação padrão não importa símbolos do jogo. Com RT_EMERALD_PROBE, bloqueia batalha ativa e transferência de link. Isso não constitui uma verificação completa de elegibilidade.

A [sonda](../../integration/probe.c) compila os três cabeçalhos de interface reais de cada revisão, verificados por hash. Simula gMain, o indicador de link e o despacho de callback2. Testa bloqueios, diagonal, ataque por borda, saída, reinício, derrota e preservação do callback e estado. Ambos os executáveis ARM/Thumb retornaram 0x3300 no mGBA 0.10.5. Nenhuma implementação de jogo foi ligada. Não há teste de encontro, renderização no jogo, salvamento ou retorno ao mapa.

A recompilação local da R2 manteve o SHA-256 do checkpoint. A suíte passou em 18.059 quadros monitorados. O driver externo do Lab capturou a tela da R2 e reproduziu 50 quadros após restaurar estado, com os 60 bytes finais de telemetria idênticos. Não se comparou a memória inteira.

## Reprodução

Com as dependências da [R2](../../SETUP.md#ilha-lume), curl, Git e AGBCC absoluto na árvore de compilação com ginclude e libgcc.a, executar `sh integration/ci.sh`. O [workflow](../../.github/workflows/arm.yml) usa Debian trixie, acesso de leitura e arquivos temporários. Não instala o Lab nem publica artefatos. Os workflows externos verificam instalador/site ou contratos/empacotamento, sem validar o jogo completo.

Para repetir o teste opcional, definir LAB_RUNNER com o caminho absoluto do driver compilado. Na validação usamos o runner.c inalterado do Lab, mGBA `543a197582c30364584d773a974d7f991892fa43` compartilhado sem frontend SDL, SDL2 no driver, libpng dinâmica e `-D_DEFAULT_SOURCE` com C11 para PATH_MAX. A inicialização completa do Lab exige uma cópia compatível fornecida legalmente e compara a reconstrução antes dos patches. Essa etapa e a validação do SHA-1 integral não foram executadas.
