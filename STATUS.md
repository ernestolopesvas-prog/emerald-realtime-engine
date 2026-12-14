# P0 • Prova de portabilidade nativa • 14/12/2026

**Recomendação C — investigar antes de decidir.** Branch `experiment/port-p0`, checkpoint `projeto-p0`, a partir de `projeto-r5` (`7b63a40`). [Evidências, reprodução, estimativa e limites](docs/portabilidade/P0.md).

- Linux x64 nativo e PE Windows x64 via Wine concluíram abertura, exploração, diálogos, treino de contato, batalha por turnos, save, reinício e Continue. O treino usa o núcleo da R2 e não grava dano ou PP. As duas versões carregaram os saves nativos uma da outra.
- A base é Expansion 1.17.2. A compatibilidade de campanha com a base original é parcial e saves GBA não são suportados. A P0 não reproduz a recompensa da R5 em tempo real.
- Abertura do PE sob Wine em janela virtual de 960 × 640 com média de 59,44 FPS e pico de 237,1 MiB no processo. Windows físico e o computador do diretor não foram testados.
- A homologação da R5 continua independente. O GBA permanece preservado. Próxima decisão do diretor sobre investigação complementar. P1 e R6 não iniciadas.

# R5 • Primeiro encontro selvagem em tempo real • 14/12/2026

**Pronta para avaliação do diretor.** Branch `experiment/r5`, checkpoint `projeto-r5`, derivada de `projeto-r4` (`56d48fa`) homologada. [Controles, compatibilidade, reprodução e limites](docs/r0/encontro-r5.md).

- Rota 101. Segure Select durante a abertura de um encontro compatível. Direcional move, A ataca e B continua por turnos. A arena da R4 segue disponível no menu Start.
- Emerald Lab e mGBA confirmaram a vitória de Torchic contra Poochyena, três gastos de PP, 23 pontos de experiência uma única vez e retorno à exploração. A base limpa releu os valores no save. Derrota sem experiência, esquiva prolongada, transição para turnos e regressão da R4 aprovadas.
- A rotina de combate usa os sprites, atributos e fluxo de recompensa do Emerald. Apenas cinco golpes compatíveis. Testes integrais e pacote de avaliação privados. O CI público continua cobrindo o verificador, as interfaces ARM e a R2.
- Próxima decisão do diretor após avaliar a R5. R6 não iniciada.

# R4 • Integração real testada • 13/12/2026

**Pronta para avaliação do diretor.** Branch `experiment/r4`, checkpoint `projeto-r4`, a partir da R3 homologada (`32afd2b`). [Reprodução privada, medições e limites](docs/r0/integracao-r4.md).

- A compilação limpa coincidiu byte a byte com a cópia autorizada. O núcleo da R2 roda dentro do Emerald. No menu Start, segure L + R e toque Select. Use o direcional para mover, A para atacar, Select para reiniciar e B para voltar ao menu. Outro B retoma a exploração.
- No mGBA passaram 21 ciclos de arena, a leitura de saves nos dois sentidos e as batalhas convencionais de história, selvagem e treinador. A arena não altera a progressão.
- O GitHub Actions cobre pushes em todas as branches com o workflow e pull requests. Valida o verificador com dados sintéticos, as interfaces ARM e a regressão da R2. O teste integral do jogo é local e privado.
- Próxima decisão do diretor após avaliar a R4. R5 não iniciada.

# R3 • Viabilidade e integração antecipada • 13/12/2026

**Interface validada em isolamento.** A R2 foi homologada pelo diretor. Partida de projeto-r2 (`0a4396e`), branch `experiment/r3`, checkpoint `projeto-r3`. [Decisões, fontes e testes](docs/r3/README.md).

- Sonda ARM aprovada com cabeçalhos de duas revisões de pokeemerald e callbacks simulados. A R2 permanece byte a byte idêntica na recompilação local. Testes públicos do Arena e Lab e reprodução de estado pelo driver externo aprovados.
- [GitHub Actions](https://github.com/ernestolopesvas-prog/emerald-realtime-engine/actions/runs/49163701108) compilou agbcc e passou nas sondas e na regressão da R2 no Debian. O driver do Lab foi testado localmente.
- Nenhum patch aplicado ao jogo. Compilação integral, SHA-1, encontros, retorno ao mapa e regressões da campanha continuam pendentes. A próxima decisão é avaliar a prova antes de autorizar qualquer alteração no motor. R4 não iniciada.

# R2 experimental • Ilha Lume • 13/12/2026

**R2 homologada.** Base projeto-r1 (`32e372c`), branch `experiment/r2`, tag `projeto-r2`. [Download](https://github.com/ernestolopesvas-prog/emerald-realtime-engine/releases/tag/projeto-r2) e [controles e reprodução](SETUP.md#ilha-lume).

- Testes em C aprovados para bloqueio, deslizamento, fases, alcance de 30 px, dano único e empate. Movimento da R1 inalterado.
- mGBA 0.10.5 aprovado em 18.059 quadros monitorados após aquecimento, sem perdas. Pico de 11.800 ciclos no trecho medido, última linha 169. Treino com oito direções, limites, 20 entradas e três repetições de 3.600 passos. No duelo, esquiva sem dano, derrota por inação, vitória com cinco acertos e 1 HP restante, além de 20 reinícios sob pressão. Textos finais corrigidos após inspeção das capturas.
- Até 14 objetos simultâneos, 8.064 bytes de tiles OBJ e 60 bytes de telemetria em EWRAM. Sem alocação dinâmica no alvo. SHA-256 de duelo.gba `6d4bf1627d27baa2a5b12fda633e552cf7931dbbcb662312a199f952f627ed47`.
- Próxima ação sugerida ao diretor criativo — avaliar o tempo da esquiva e o ritmo do rival. Hardware físico e integração com Emerald não testados. Sem projéteis. Registro anterior à R3.

# R1 experimental • Ilha Lume • 13/12/2026

**R1 homologada.** A autorização após a R0.3 permite testar a arena sem concluir a validação do Emerald. Branch `experiment/r1`, checkpoint `projeto-r1`. A main permanece na R0.3.

- A ou Start entra, direcional move, Select recentraliza e B retorna ao menu. [Compilação e teste](SETUP.md#ilha-lume). SHA-256 de lume.gba `771d9d0c446e4bb13a9bd78be123b683f66c63d7b5d30e0d61c8e9bd6d9144b8`.
- mGBA 0.10.5 aprovado. Oito direções verificadas quadro a quadro por 300 passos, incluindo o passo 40, limites, cantos, deslizamento, soltura e opostos. Vinte ciclos de entrada e saída e reinício por Select. Três sequências de 3.600 quadros com posições idênticas. Capturas do menu, centro e diagonal inspecionadas.
- Após 15 quadros de aquecimento, 13.313 quadros monitorados sem perda. Pico medido de 804 ciclos entre as leituras do timer na atualização, excluindo espera e carga inicial. Última linha observada 160. Um sprite 16 × 16, zero tarefas ou alocações dinâmicas, 24 bytes de telemetria em EWRAM. Carga de 76.800 bytes de fundos, 384 de sprite e 544 de paletas. Por quadro, 6 bytes de OAM e seleção de página.
- Hardware físico não testado. No Emerald ficam pendentes compilação e SHA-1 original, variantes ligada e desligada, boot, encontros selvagens e de treinador, retorno ao mapa, campanha, equipe, save e falta de sprites. Sem alterações no jogo.

# R0.3 • 13/12/2026

**Migração concluída. R0.3 homologada.**

## Recuperação

O [repositório independente](https://github.com/ernestolopesvas-prog/emerald-realtime-engine) preserva os três commits originais, as branches de auditoria e as tags da R0 até a R0.2. A main partiu de `b06facb` (audit/r0.2 e projeto-r0.2). Os 11 arquivos coincidiram com a exportação anterior. Nenhuma ROM ou base de terceiros foi publicada.

- Bundle completo aprovado por `git bundle verify` e `git fsck --full`. SHA-256 do bundle `11b89e76de976338ed407cf8a01273f2df14f9165a2643ca497a9a8212838dbb`.
- As seis referências recuperadas e a main coincidiram com o GitHub. Em clone novo de audit/r0.2, a verificação de integridade passou e a sonda no mGBA retornou 3ff, 3ef, 3ff com saída zero.
- Para recuperar esta revisão, clone o repositório e execute `git switch --detach projeto-r0.3`. Consulte [SETUP.md](SETUP.md) para reproduzir o teste.

## Pendências históricas do Emerald

A [auditoria da R0](docs/r0/README.md) permanece parcial. Falta validar separadamente a compilação original da base pret/pokeemerald em `6794a61d4d2d1efdc5a8002bd0fd05ac2a06f516`, o SHA-1, a inicialização e as regressões de campanha e save. A sonda isolada valida apenas as ferramentas e a leitura de controles.
