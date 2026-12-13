# R0.3 • 13/12/2026

**Migração concluída. R1 aguarda homologação da R0 e autorização explícita.**

## Recuperação

O [repositório independente](https://github.com/ernestolopesvas-prog/emerald-realtime-engine) preserva os três commits originais, as branches de auditoria e as tags da R0 até a R0.2. A main partiu de `b06facb` (audit/r0.2 e projeto-r0.2). Os 11 arquivos coincidiram com a exportação anterior. Nenhuma ROM ou base de terceiros foi publicada.

- Bundle completo aprovado por `git bundle verify` e `git fsck --full`. SHA-256 do bundle `11b89e76de976338ed407cf8a01273f2df14f9165a2643ca497a9a8212838dbb`.
- As seis referências recuperadas e a main coincidiram com o GitHub. Em clone novo de audit/r0.2, a verificação de integridade passou e a sonda no mGBA retornou 3ff, 3ef, 3ff com saída zero.
- Para recuperar esta revisão, clone o repositório e execute `git switch --detach projeto-r0.3`. Consulte [SETUP.md](SETUP.md) para reproduzir o teste.

## Próxima etapa

A [auditoria da R0](docs/r0/README.md) permanece parcial. Falta validar separadamente a compilação original da base pret/pokeemerald em `6794a61d4d2d1efdc5a8002bd0fd05ac2a06f516`, o SHA-1, a inicialização e as regressões de campanha e save. A sonda isolada valida apenas as ferramentas e a leitura de controles.
