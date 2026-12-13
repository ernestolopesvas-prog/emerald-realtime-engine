# Decisões de design

| Decisão do projeto | Motivo e limite |
|---|---|
| Combate de ação com controle direto em duas dimensões | Posição e tempo determinam a esquiva. Aumentar a velocidade dos turnos seria insuficiente. |
| Preservar exploração, campanha, progressão e batalhas convencionais | Permitir comparação e retorno ao fluxo original durante os experimentos. |
| Alvo GBA, módulo isolado e desligável | Evitar alterações no save e dependências do computador no jogo. Testes de host ficam separados. |

A [arquitetura](docs/r0/arquitetura.md) explica as restrições. A [proposta da R1](docs/r0/plano.md) contém alternativas de controle, velocidade e limites que ainda dependem de aprovação. Nenhum parâmetro experimental é definitivo.
