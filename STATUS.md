# R0.1 • 13/12/2026

R0 parcialmente homologada. **R1 bloqueada** até homologação explícita. Sem mudança de comportamento. Leia [configuração e recuperação](SETUP.md) e [arquitetura](docs/r0/arquitetura.md).

## Próxima tarefa

Conectar um repositório privado do diretor e preservar a branch independente audit/r0.1 e suas tags. Confirmar o destino e a autorização de escrita. Receber como anexo ZIP os fontes completos que o diretor tem autorização para fornecer, preferencialmente da revisão abaixo. Conferir a origem e a versão antes de validar a compilação limpa, a integridade e a inicialização. Registrar os resultados antes de pedir homologação.

## Diagnóstico

- A base pública estava presente e seu HEAD remoto foi confirmado por git ls-remote. A documentação oficial prevê make e make compare sem ROM de entrada. Não foi identificada dependência ausente para as etapas exercitadas.
- O limite para a reconstrução integral nesta sessão é a restrição de direitos autorais aplicável ao assistente sem material do jogo enviado pelo usuário. Apenas o pedido em texto foi anexado. Nenhum erro de compilação do jogo foi observado porque essa etapa não foi executada.
- O único remoto do checkout auditado é pret/pokeemerald. O GitHub CLI informou autenticação inválida. Nenhum destino pessoal confirmado, push, PR ou merge.

## Evidências da revisão

- Aprovados em diretórios novos o build e a instalação de agbcc e os 11 executáveis do alvo tools. A primeira cópia de teste omitiu include/constants/characters.h, necessário ao preproc. Repetição bem-sucedida com include presente. Versões no [relatório histórico](docs/r0/README.md).
- A sonda independente compilou e passou no mGBA três vezes com o compilador reconstruído e uma com o anterior. EWRAM retornou 3ff, 3ef, 3ff em todas. O teste aceita AGBCC externo para sobreviver à mudança de diretório.
- Não executados build integral, comparação SHA-1, boot do jogo, regressões de campanha ou teste físico.

## Proveniência

Base pret/pokeemerald 6794a61d4d2d1efdc5a8002bd0fd05ac2a06f516. R0 original 84b14609652c568ede396d5c716f15147c02af50, tag r0-auditoria-parcial-01. R0.1 de origem na tag r0.1-auditoria-01. As tags independentes projeto-r0 e projeto-r0.1 preservam os arquivos próprios em histórico separado para publicação. Os hashes diferem por causa da ancestralidade. Use git log --oneline --decorate --all para identificá-los.
