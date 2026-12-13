# R1 experimental • Ilha Lume • 13/12/2026

**Demonstração independente pronta para homologação.** A autorização após a R0.3 permite testar a arena sem concluir a validação do Emerald. Branch `experiment/r1`, checkpoint `projeto-r1`. A main permanece na R0.3.

- A ou Start entra, direcional move, Select recentraliza e B retorna ao menu. [Compilação e teste](SETUP.md#ilha-lume). SHA-256 de lume.gba `771d9d0c446e4bb13a9bd78be123b683f66c63d7b5d30e0d61c8e9bd6d9144b8`.
- mGBA 0.10.5 aprovado. Oito direções verificadas quadro a quadro por 300 passos, incluindo o passo 40, limites, cantos, deslizamento, soltura e opostos. Vinte ciclos de entrada e saída e reinício por Select. Três sequências de 3.600 quadros com posições idênticas. Capturas do menu, centro e diagonal inspecionadas.
- Após 15 quadros de aquecimento, 13.313 quadros monitorados sem perda. Pico medido de 804 ciclos entre as leituras do timer na atualização, excluindo espera e carga inicial. Última linha observada 160. Um sprite 16 × 16, zero tarefas ou alocações dinâmicas, 24 bytes de telemetria em EWRAM. Carga de 76.800 bytes de fundos, 384 de sprite e 544 de paletas. Por quadro, 6 bytes de OAM e seleção de página.
- Hardware físico não testado. No Emerald ficam pendentes compilação e SHA-1 original, variantes ligada e desligada, boot, encontros selvagens e de treinador, retorno ao mapa, campanha, equipe, save e falta de sprites. Sem alterações no jogo.
- Próxima ação sugerida ao diretor criativo — avaliar a movimentação no mGBA. R2 não iniciada.

# R0.3 • 13/12/2026

**Migração concluída. R0.3 homologada.**

## Recuperação

O [repositório independente](https://github.com/ernestolopesvas-prog/emerald-realtime-engine) preserva os três commits originais, as branches de auditoria e as tags da R0 até a R0.2. A main partiu de `b06facb` (audit/r0.2 e projeto-r0.2). Os 11 arquivos coincidiram com a exportação anterior. Nenhuma ROM ou base de terceiros foi publicada.

- Bundle completo aprovado por `git bundle verify` e `git fsck --full`. SHA-256 do bundle `11b89e76de976338ed407cf8a01273f2df14f9165a2643ca497a9a8212838dbb`.
- As seis referências recuperadas e a main coincidiram com o GitHub. Em clone novo de audit/r0.2, a verificação de integridade passou e a sonda no mGBA retornou 3ff, 3ef, 3ff com saída zero.
- Para recuperar esta revisão, clone o repositório e execute `git switch --detach projeto-r0.3`. Consulte [SETUP.md](SETUP.md) para reproduzir o teste.

## Pendências históricas do Emerald

A [auditoria da R0](docs/r0/README.md) permanece parcial. Falta validar separadamente a compilação original da base pret/pokeemerald em `6794a61d4d2d1efdc5a8002bd0fd05ac2a06f516`, o SHA-1, a inicialização e as regressões de campanha e save. A sonda isolada valida apenas as ferramentas e a leitura de controles.
