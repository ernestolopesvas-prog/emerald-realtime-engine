# R0.2 • 13/12/2026

**Persistência remota pendente. R1 bloqueada.** A R0 foi homologada parcialmente. Leia [configuração e recuperação](SETUP.md) e [arquitetura](docs/r0/arquitetura.md).

## Próxima tarefa

Conectar o GitHub no Codex com acesso de escrita a [ernestolopesvas-prog/emerald-realtime-engine](https://github.com/ernestolopesvas-prog/emerald-realtime-engine). O destino observado é público. Conferir novamente os refs do destino antes de publicar. Usar somente o histórico independente, branches audit/r0, audit/r0.1 e audit/r0.2 e tags projeto-r0, projeto-r0.1 e projeto-r0.2. Preservar eventuais commits remotos e não forçar a atualização.

Após publicar, comparar os seis refs com git ls-remote, clonar audit/r0.2 em pasta nova, executar git fsck --full e conferir os commits e árvores das três revisões. Repetir o teste descrito em SETUP.md a partir desse clone. Registrar o resultado em novo commit sem mover tags. A validação da base do jogo continua pendente e separada desta verificação.

## Evidências da R0.2

- Checkpoint projeto-r0.1 preservado em 90470578f4ff4a1687c85c27de86449a7f2532ed. git fsck --full passou. O histórico independente contém apenas Markdown e fontes do teste em C, Assembly e shell. R0.2 altera somente este arquivo.
- A API pública confirmou o repositório informado. git ls-remote não retornou referências. O clone HTTPS independente terminou com zero commits e zero arquivos versionados. Não havia conteúdo remoto para comparar ou testar.
- O GitHub CLI recebeu HTTP 401. A simulação de push falhou por ausência de credencial utilizável. Permissão de escrita não verificada. O plugin GitHub estava ausente e o ambiente padrão sem repositórios vinculados. Nenhuma publicação realizada.
- Teste complementar aprovado com os arquivos exportados de projeto-r0.1, fora do clone remoto. Em diretório novo, baixei binutils ARM e libmgba do Debian, conferi SHA-256 dos pacotes contra o índice, clonei agbcc na revisão de SETUP.md e recompilei com ambiente limpo. A sonda retornou 3ff, 3ef e 3ff e código zero. Usei ferramentas e bibliotecas de sistema do host, sem reutilizar artefatos de builds anteriores. Isto não valida a recuperação via GitHub.

## Histórico da R0.1

- Aprovados em diretórios novos o build e a instalação de agbcc e os 11 executáveis do alvo tools. A primeira cópia de teste omitiu include/constants/characters.h, necessário ao preproc. Repetição bem-sucedida com include presente. Versões no [relatório histórico](docs/r0/README.md).
- A sonda independente compilou e passou no mGBA três vezes com o compilador reconstruído e uma com o anterior. EWRAM retornou 3ff, 3ef, 3ff em todas. O teste aceita AGBCC externo para sobreviver à mudança de diretório.
- Não executados build integral, comparação SHA-1, boot do jogo, regressões de campanha ou teste físico.

## Proveniência

Base pret/pokeemerald 6794a61d4d2d1efdc5a8002bd0fd05ac2a06f516. R0 original 84b14609652c568ede396d5c716f15147c02af50, tag r0-auditoria-parcial-01. R0.1 de origem na tag r0.1-auditoria-01. As tags independentes projeto-r0 e projeto-r0.1 preservam os arquivos próprios em histórico separado para publicação. Os hashes diferem por causa da ancestralidade. Use git log --oneline --decorate --all para identificá-los.
